#include "TcpConnection.h"

#include <fstream>
#include <sstream>
#include <stdio.h>
#include <stdlib.h>
#include "Codec.h"
#include "Log.h"
#include "Room.h"
#include "RsaCrypto.h"

TcpConnection::TcpConnection(EventLoop* evLoop, int fd)
{
	m_evLoop = evLoop;
	m_name = "TcpConnection-" + to_string(fd);
	m_readBuff = new Buffer(10240);
	m_sendBuff = new Buffer(10240);
	//写公钥，准备发送公钥
	prepareSecretKey();

	m_replay= new Communication;
	auto writeFunc = std::bind(&TcpConnection::addWriteTask,this,placeholders::_1);
	auto deleteFunc = std::bind(&TcpConnection::addDeleteTask,this);
	m_replay->setCallBack(writeFunc,deleteFunc);

	//直接检测写事件，触发写回调
	m_channel = new Channel(fd, FDevents::WriteEvent, handleRead, handleWrite, destroy, this);
	m_evLoop->addTask(ElemType::ADD, m_channel);
}

TcpConnection::~TcpConnection()
{
	if (m_readBuff && m_readBuff->readableSize() == 0 && 
		m_sendBuff && m_sendBuff->readableSize() == 0)
	{
		delete m_readBuff;
		delete m_sendBuff;
		m_evLoop->freeChannel(m_channel);
	}
	Debug("close: %s", m_name.c_str());
}

void TcpConnection::prepareSecretKey()
{
	//读取公钥
	Room redis;
	assert(redis.initComunication());
	std::string pubKey = redis.getKey("PublicKey");
	//组织数据
	Message msg;
	msg.rescode = ResponseCode::RsaKeySend;
	//公钥
	msg.data1 = pubKey;
	//签名
	RsaCrypto rsa;
	rsa.parseStringToKey(redis.getKey("PrivateKey"),RsaCrypto::PrivateKey);
	msg.data2 = rsa.sign(pubKey);
	//序列化
	Codec code(&msg);
	std::string data = code.encodeMsg();
	//写数据
	m_sendBuff->appendPackage(data);
}

void TcpConnection::addWriteTask(string data)
{
	m_sendBuff->appendPackage(data);
	//1.修改为写事件的检测
	m_channel->setCurrentEvent(FDevents::WriteEvent);
	//2.从evloop模型里面添加修改任务
	m_evLoop->addTask(ElemType::MODIFY, m_channel);
}

void TcpConnection::addDeleteTask()
{
	m_evLoop->addTask(ElemType::DELETE, m_channel);
	Debug("与客户端的连接断开...");
}

int TcpConnection::handleRead(void* arg)
{
	struct TcpConnection* conn = static_cast<TcpConnection*>(arg);
	//接收数据
	int result = conn->m_readBuff->socketRead(conn->m_channel->getSocket());
	if (result > 0)
	{
		//解析客户端的数据
		conn->m_replay->parseReqData(conn->m_readBuff);
	}
	else if (result <= 0)
	{
		conn->addDeleteTask();
	}
	return 0;
}


int TcpConnection::handleWrite(void* arg)
{
	struct TcpConnection* conn = static_cast<TcpConnection*>(arg);
	int byte = conn->m_sendBuff->sendData(conn->m_channel->getSocket());
	//发送了数据
	if (byte > 0)
	{
		//发完了没有
		if (conn->m_sendBuff->readableSize() == 0)
		{
			//发完了 保持连接
			//1.修改为读事件的检测
			conn->m_channel->setCurrentEvent(FDevents::ReadEvent);
			//2.从evloop模型里面添加修改任务
			conn->m_evLoop->addTask(ElemType::MODIFY, conn->m_channel);
			Debug("发送数据完成......");
		}
	}
	return 0;
}

int TcpConnection::destroy(void* arg)
{
	TcpConnection* conn = static_cast<TcpConnection*>(arg);
	if (conn != nullptr)
	{
		delete conn;
	}
	return 0;
}