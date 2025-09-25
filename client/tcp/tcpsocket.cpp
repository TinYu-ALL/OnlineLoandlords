#include "tcpsocket.h"
#include <QDebug>

TcpSocket::TcpSocket(QObject *parent)
{
#ifdef Q_OS_WIN
    WSAData data;
    WSAStartup(MAKEWORD(2,2),&data);
#endif
}

TcpSocket::TcpSocket(QByteArray ip, unsigned short port, QObject *parent) : TcpSocket()
{
    connectToHost(ip,port);
}

TcpSocket::~TcpSocket()
{
#ifdef Q_OS_WIN
    WSACleanup();
#endif
}

bool TcpSocket::connectToHost(QByteArray ip, unsigned short port)
{
    assert(port>0&&port<=65535);
    m_socket = socket(AF_INET,SOCK_STREAM,0);
    assert(m_socket);

    struct sockaddr_in addr;
    memset(&addr,0,sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip.data());

    int ret = ::connect(m_socket,reinterpret_cast<struct sockaddr*>(&addr),sizeof(addr));
    bool flag = ret == 0 ? true : false;
    return flag;
}

QByteArray TcpSocket::recvMsg(int timeout)
{
    bool flag = readTimeOut(timeout);
    QByteArray array;
    if(flag)
    {
        //接收数据 = 数据头 + 数据
        int headLen = 0;
        int ret = readn((char*)&headLen,sizeof(int));
        if(ret == 0)
        {
            return QByteArray();
        }
        // qDebug()<<"大端数据："<<headLen;
        headLen = ntohl(headLen);
        // qDebug()<<"小端数据："<<headLen;

        //申请一块内存
        char *buf = new char[headLen];
        assert(buf);

        //接收数据
        ret = readn(buf,headLen);
        if(ret == headLen )
        {
            //数据正常
            array = QByteArray(buf,headLen);
        }
        else
        {
            array = QByteArray();
        }
        delete[]buf;
    }
    return array;
}

bool TcpSocket::sendMsg(QByteArray data, int timeout)
{
    bool flag = writeTimeOut(timeout);
    if(flag)
    {
        //发送数据 = 数据头 + 数据
        int headLen = htonl(data.size());

        //申请一块内存
        int length = sizeof(int) + data.size();
        char *buf = new char[length];
        assert(buf);
        memcpy(buf,&headLen,sizeof(int));
        memcpy(buf+sizeof(int),data.data(),data.size());

        //发送数据
        int ret = writen(buf,length);
        flag = ret == length ? true :false;
        delete[]buf;
    }
    return flag;
}

void TcpSocket::disConnect()
{
    if(m_socket)
    {
#ifdef Q_OS_WIN
        closesocket(m_socket);
#endif
#ifdef Q_OS_LINUX
        close(m_socket);
#endif
    }
}

bool TcpSocket::readTimeOut(int timeout)
{
    if(timeout==-1)
    {
        return true; //阻塞读数据
    }
#ifdef Q_OS_WIN
    int nfds = 0;
#endif
#ifdef Q_OS_LINUX
    int nfds = m_socket + 1;
#endif
    fd_set rdset;
    FD_ZERO(&rdset);
    FD_SET(m_socket,&rdset);
    struct timeval tvl;
    tvl.tv_sec = timeout;
    tvl.tv_usec = 0;
    int ret = ::select(nfds,&rdset,NULL,NULL,&tvl);
    bool flag = ret >0 ? true : false;
    return flag;
}

bool TcpSocket::writeTimeOut(int timeout)
{
    if(timeout==-1)
    {
        return true; //阻塞写数据
    }
#ifdef Q_OS_WIN
    int nfds = 0;
#endif
#ifdef Q_OS_LINUX
    int nfds = m_socket + 1;
#endif
    fd_set wtset;
    FD_ZERO(&wtset);
    FD_SET(m_socket,&wtset);
    struct timeval tvl;
    tvl.tv_sec = timeout;
    tvl.tv_usec = 0;
    int ret = ::select(nfds,NULL,&wtset,NULL,&tvl);
    bool flag = ret >0 ? true : false;
    return flag;
}

int TcpSocket::readn(char *buf, int count)
{
    int last = count;   //剩余的字节数
    int size = 0;       //读取的字节数
    char* ptr = buf;
    while(last >0)
    {
        if((size = recv(m_socket,ptr,last,0))<0)
        {
            perror("recv");
            return -1;
        }
        else if(size == 0)
        {
            //服务器断开连接
            break;
        }
        ptr += size;
        last -= size;
    }
    return count -last;
}

int TcpSocket::writen(const char *buf, int count)
{
    int last = count;   //剩余的字节数
    int size = 0;       //写入的字节数
    const char* ptr = buf;
    while(last >0)
    {
        if((size = send(m_socket,ptr,last,0))<0)
        {
            perror("send");
            return -1;
        }
        else if(size == 0)
        {
            continue;
        }
        ptr += size;
        last -= size;
    }
    return count -last;
}
