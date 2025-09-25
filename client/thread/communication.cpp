#include "communication.h"
#include "cards.h"
#include "datamanager.h"
#include "rsacrypto.h"
#include "taskqueue.h"
#include <QThread>
#include <QDebug>
#include <QDateTime>
#include <QCryptographicHash>
#include <QDataStream>

Communication::Communication(Message& msg, QObject *parent)
    : QObject{parent}, m_msg(msg)
{
    setAutoDelete(true);
}

Communication::~Communication()
{
    if(m_aes)
    {
        delete m_aes;
    }
}

void Communication::sendMessage(Message* msg, bool isCrypto)
{
    //序列化数据
    codec code(msg);
    QByteArray data = code.encodeMsg();
    //加密数据
    if(isCrypto)
    {
        data = m_aes->encrypt(data);
    }
    m_socket->sendMsg(data);
}

void Communication::parseRecvMessage()
{
    //接收数据
    QByteArray data = m_socket->recvMsg(2);
    if(data.isEmpty()) return;

    //反序列化
    codec code(data);
    QSharedPointer<Message> ptr = code.decodeMsg();
    qDebug() << ptr->rescode << ", " << ptr->data1 << ", " << ptr->data2;
    switch(ptr->rescode)
    {
    case ResponseCode::LoginOk:
        emit loginOk();
        qDebug()<<"登录成功";
        break;
    case ResponseCode::RegisterOk:
        emit registOk();
        qDebug()<<"注册成功";
        break;
    case ResponseCode::RsaKeySend:
        handleRsaKeySend(ptr.get());
        break;
    case ResponseCode::AesVerityOk:
        m_aes = new AesCrypto(AesCrypto::AES_CTR_256,m_aesKey,this);
        sendMessage(&m_msg);
        qDebug()<<"AES密钥分发成功";
        break;
    case ResponseCode::Failed:
        emit failMsg(ptr->data1);
        break;
    case ResponseCode::JoinRoomOk:
        DataManager::getData()->setRoomName(ptr->roomName);
        emit playerCount(ptr->data1.toInt());
        break;
    case ResponseCode::DealCards:
        parseCards(ptr->data1,ptr->data2);
        break;
    case ResponseCode::StartGame:
        emit startGame(ptr->data1);
        break;
    case ResponseCode::OtherGrabLord:
    {
        Task t;
        t.bet = ptr->data1.toInt();
        TaskQueue::getInstance()->addTask(t);
        break;
    }
    case ResponseCode::OtherPlayHand:
    {
        Task t;
        QDataStream stream(ptr->data2);
        for(int i = 0;i<ptr->data1.toInt();++i)
        {
            Card card;
            stream >> card;
            t.cards.add(card);
        }
        TaskQueue::getInstance()->addTask(t);
        break;
    }
    case ResponseCode::SearchRoomOk:
    {
        bool flag = ptr->data1 == "true" ? true : false;
        emit roomExit(flag);
        break;
    }
    case ResponseCode::OtherLeaveRoom:
    {
        int count = ptr->data1.toInt();
        emit someBodyLeaveRoom(count);
        break;
    }
    default:
        break;
    }

}

void Communication::handleRsaKeySend(Message* msg)
{
    //校验
    RsaCrypto rsa;
    rsa.parseStringToKey(msg->data1,RsaCrypto::PublicKey);
    bool flag = rsa.verity(msg->data2,msg->data1);
    if(flag)
    {
        //生成AES密钥
        m_aesKey = generateAesKey(KeyLen::L32);
        //用公钥对密钥加密
        Message msg;
        msg.reqcode = RequestCode::AesKeySend;
        msg.data1 = rsa.pubEncrypto(m_aesKey);
        //16进制哈希
        msg.data2 = QCryptographicHash::hash(m_aesKey,QCryptographicHash::Sha256).toHex();
        sendMessage(&msg, false);
    }
}

QByteArray Communication::generateAesKey(KeyLen len)
{
    QByteArray time = QDateTime::currentDateTime().toString("yyyy.MM.dd-hh:mm:ss.zzz").toUtf8();
    //要大于KeyLen（最大32=256）
    QCryptographicHash hash(QCryptographicHash::Sha3_384);
    hash.addData(time);
    //取len长度的数据
    time = hash.result().left(len);
    return time;
}

void Communication::parseCards(QByteArray data1,QByteArray data2)
{
    auto func = std::bind([=](QByteArray data){
        Cards cards;
        //xxx-xxx#xxx-xxx#xxx-xxx
        auto cs = data.left(data.size()-1).split('#');
        for(const auto& it : cs)
        {
            auto part = it.split('-');
            Card card(static_cast<Card::CardPoint>(part.last().toInt()),
                      static_cast<Card::CardSuit>(part.first().toInt()));
            cards.add(card);
        }
        return cards;
    },std::placeholders::_1);
    Cards cards = func(data1);
    Cards lastCards = func(data2);
    //存储到单例
    DataManager::getData()->setCards(cards,lastCards);
}

void Communication::run()
{
    //与服务器建立连接
    m_socket = new TcpSocket;
    DataManager* data = DataManager::getData();
    bool flag = m_socket->connectToHost(data->getIp(),data->getPort().toInt());
    qDebug()<<"=============== ThreadID:"<<QThread::currentThread()<<"connect: "<< flag;
    if(!flag)
    {
        //连接失败
        emit connectFailed();
        delete m_socket;
        return;
    }
    while(!m_stop)
    {
        //处理服务器回复的数据
        parseRecvMessage();
    }
    m_socket->disConnect();
    delete m_socket;
}
