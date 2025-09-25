#pragma once
#include "EventLoop.h"
#include "Buffer.h"
#include "Communication.h"

//有两种发送数据的方式,定义了就是第一种
//1.写完再发	2.***写一部分发一部分***
//#define MSG_SEND_AUTO

class TcpConnection
{
public:
	TcpConnection(EventLoop* evLoop, int fd);
	~TcpConnection();

	//准备发送非对称加密的公钥
	void prepareSecretKey();

	//发送数据
	void addWriteTask(string data);
	//释放fd关闭连接
	void addDeleteTask();

	static int handleWrite(void* arg);
	static int handleRead(void* arg);
	static int destroy(void* arg);
private:
	EventLoop* m_evLoop;
	Buffer* m_readBuff;
	Buffer* m_sendBuff;
	Channel* m_channel;
	string m_name;
	Communication* m_replay;
};
