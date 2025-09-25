#include "TcpServer.h"
#include <arpa/inet.h>
#include "TcpConnection.h"
#include "Log.h"

TcpServer::TcpServer(unsigned short port, int threadNum)
{
	m_port = port;
	m_mainLoop = new EventLoop();
	m_threadNum = threadNum;
	m_threadPool = new ThreadPool(m_mainLoop, threadNum);
	setListen();
}

TcpServer::~TcpServer()
{
	delete m_mainLoop;
	delete m_threadPool;
}

void TcpServer::setListen()
{
	//1.?????????
	m_lfd = socket(AF_INET, SOCK_STREAM, 0);
	if (m_lfd == -1)
	{
		perror("socket");
		return;
	}
	//2.?????????
	int opt = 1;
	int ret = setsockopt(m_lfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
	if (ret == -1)
	{
		perror("setsocketopt");
		return;
	}
	//3.??port??IP
	struct sockaddr_in addr;
	addr.sin_addr.s_addr = INADDR_ANY;
	addr.sin_family = AF_INET;
	addr.sin_port = htons(m_port);
	ret = bind(m_lfd, (struct sockaddr*)&addr, sizeof addr);
	if (ret == -1)
	{
		perror("bind");
		return ;
	}
	//4.????????
	ret = listen(m_lfd, 128);
	if (ret == -1)
	{
		perror("listen");
		return;
	}
}

void TcpServer::run()
{
	//1.????????
	m_threadPool->run();
	//2.??????????????????????????????,?¡Â??????§Õ???
	//????channel???
	Channel* channel = new Channel(m_lfd,
		FDevents::ReadEvent, acceptConnection, nullptr, nullptr, this);
	m_mainLoop->addTask(ElemType::ADD, channel);
	//3.???????????
	Debug("startServer...");
	m_mainLoop->run();
}

int TcpServer::acceptConnection(void* arg)
{
	Debug("newConnection...");
	//1.?????????????
	TcpServer* server = static_cast<TcpServer*>(arg);
	int cfd = accept(server->m_lfd, NULL, NULL);
	// 2.???????????????????????????
	//????????§Ö???????????????
	EventLoop* evLoop = server->m_threadPool->takeEvLoop();
	new TcpConnection(evLoop, cfd);
	return 0;
}