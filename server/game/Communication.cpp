//
// Created by TingYu on 25-8-24.
//

#include "Communication.h"

#include <cassert>
#include <netinet/in.h>

#include "JsonParse.h"
#include "Log.h"
#include "RsaCrypto.h"

void Communication::setCallBack(writeFunc func1, deleteFunc func2)
{
    m_sendMsg = func1;
    m_disconnection = func2;
}

void Communication::parseReqData(Buffer *buf)
{
    //数据头
    std::string str = buf->getData(sizeof(int));
    int len = *(int*)str.data();    //大端
    len = ntohl(len);
    //数据
    std::string data = buf->getData(len);
    //解密    客户端发送aes时不需要解密
    if (m_aes!=nullptr)
    {
        data = m_aes->decrypt(data);
    }
    //反序列化
    Codec code(data);
    shared_ptr<Message> ptr = code.decodeMsg();
    Message msg;
    writeFunc func = m_sendMsg;
    switch (ptr->reqcode)
    {
        case RequestCode::AesKeySend:
            handleAesKey(ptr.get(),msg);
            break;
        case RequestCode::Register:
            handleRegist(ptr.get(),msg);
            break;
        case RequestCode::UserLogin:
            handleLogin(ptr.get(),msg);
            break;
        case RequestCode::AutoRoom:
        case RequestCode::ManualRoom:
            handleJoinRoom(ptr.get(),msg);
            func = std::bind(&Communication::prepareStartGame,this,msg.roomName,std::placeholders::_1);
            break;
        case RequestCode::SearchRoom:
            handleSearchRoom(ptr.get(),msg);
            break;
        case RequestCode::GrabLord:
            msg.data1 = ptr->data1;
            msg.rescode = ResponseCode::OtherGrabLord;
            func = std::bind(&Communication::noticyOtherPlayers,this,ptr->roomName,ptr->userName,std::placeholders::_1);
            break;
        case RequestCode::PlayAHand:
            msg.data1 = ptr->data1;
            msg.data2 = ptr->data2;
            msg.rescode = ResponseCode::OtherPlayHand;
            func = std::bind(&Communication::noticyOtherPlayers,this,ptr->roomName,ptr->userName,std::placeholders::_1);
            break;
        case RequestCode::GameOver:
            handleGameOver(ptr.get(),msg);
            func = nullptr;
            break;
        case RequestCode::Continue:
            restartGame(ptr.get());
            func = nullptr;
            break;
        case RequestCode::LeaveRoom:
            handleLeaveRoom(ptr.get(),msg);
            func = nullptr;
            break;
        case RequestCode::GoodBye:
            handleGoodBye(ptr.get());
            func = nullptr;
            break;
        default:
            break;
    }
    if(func != nullptr)
    {
        code.reLoad(&msg);
        std::string resMsg = code.encodeMsg();
        Debug("回复给客户端的数据: %s, status: %d", resMsg.data(), msg.rescode);
        func(resMsg);
    }
}

Communication::Communication()
{
    m_mysql = new MysqlConn();
    //Linux上面的mysql
    JsonParse json;
    std::shared_ptr<DBinfo>ptr = json.getDatabaseInfo(JsonParse::Mysql);
    bool flag = m_mysql->connect(ptr->user,ptr->password,ptr->dbname,ptr->ip,ptr->port);
    assert(flag);
    m_redis = new Room;
    assert(m_redis->initComunication());

}

Communication::~Communication()
{
    if (m_redis)
    {
        delete m_redis;
    }
    if (m_aes)
    {
        delete m_aes;
    }
    if (m_mysql)
    {
        delete m_mysql;
    }

}

void Communication::handleRegist(Message *reqMsg, Message &resMsg)
{
    //查询数据库
    char sql[1024];
    sprintf(sql,"SELECT * FROM `user` WHERE NAME = '%s';",reqMsg->userName.data());
    bool flag = m_mysql->query(sql);
    Debug("flag = %d, sql = %s",flag,sql);
    if (flag && !m_mysql->next())
    {
        //执行成功没有数据 可以注册-->写入数据库
        m_mysql->transaction();
        sprintf(sql,"INSERT INTO `user` (name, passwd, phone ,date) VALUE('%s','%s','%s',NOW());",
            reqMsg->userName.data(),reqMsg->data1.data(),reqMsg->data2.data());
        bool flag1 = m_mysql->update(sql);
        Debug("flag1 = %d, sql = %s",flag1,sql);

        sprintf(sql,"INSERT INTO `information` (name, score, status) VALUE('%s',0,0);",
            reqMsg->userName.data());
        bool flag2 = m_mysql->update(sql);
        Debug("flag2 = %d, sql = %s",flag2,sql);
        if (flag1 && flag2)
        {
            m_mysql->commit();
            resMsg.rescode = ResponseCode::RegisterOk;
        }
        else
        {
            m_mysql->rollback();
            resMsg.rescode = ResponseCode::Failed;
            resMsg.data1 = "数据库插入失败";
        }
    }
    else
    {
        resMsg.rescode = ResponseCode::Failed;
        resMsg.data1 = "用户名已经存在，无法注册...";
    }
}

void Communication::handleLogin(Message *reqMsg, Message &resMsg)
{
    //查询数据库
    Debug("进入登录");
    char sql[1024];
    sprintf(sql,"SELECT * FROM `user` WHERE NAME = '%s' AND passwd = '%s' AND (SELECT count(*) FROM `information` WHERE NAME = '%s' AND status = 0);",
        reqMsg->userName.data(),reqMsg->data1.data(),reqMsg->userName.data());
    bool flag = m_mysql->query(sql);
    if (flag && m_mysql->next())
    {
        m_mysql->transaction();
        sprintf(sql,"update `information` set status = 1 where name = '%s';",
            reqMsg->userName.data());
        bool flag1 = m_mysql->update(sql);
        if (flag1)
        {
            m_mysql->commit();
            resMsg.rescode = ResponseCode::LoginOk;
            return;
        }
        m_mysql->rollback();
    }
    resMsg.rescode = ResponseCode::Failed;
    resMsg.data1 = "用户名或密码错误，或者当前用户已经登录了";
}

void Communication::handleAesKey(Message *reqMsg, Message& resMsg)
{
    //私钥解密
    RsaCrypto rsa;
    rsa.parseStringToKey(m_redis->getKey("PrivateKey"),RsaCrypto::PrivateKey);
    std::string aesKey = rsa.priDecrypto(reqMsg->data1);
    //校验
    Hash h(HashType::Sha256);
    h.addData(aesKey);
    string data = h.result();
    //准备数据
    resMsg.rescode = ResponseCode::AesVerityOk;
    if (reqMsg->data2!=data)
    {
        //校验失败
        Debug("AES校验失败");
        resMsg.rescode = ResponseCode::Failed;
        resMsg.data1 = "AES密钥校验失败！！！";
    }
    else
    {
        m_aes = new AesCrypto(AesCrypto::AES_CTR_256,aesKey);
        Debug("AES校验成功");
    }
}

void Communication::handleJoinRoom(Message *reqMsg, Message &resMsg)
{
    //玩家上次的房间（登录后有没有加入房间 no->null）
    std::string oldRoom = m_redis->getOldRoom(reqMsg->userName);
    //就把旧房间的分数提取出来
    int score = m_redis->getOldScore(reqMsg->userName,oldRoom);
    if (oldRoom!=std::string())
    {
        m_redis->leaveRoom(oldRoom,reqMsg->userName);
        RoomList::getInstance()->removePlayer(oldRoom,reqMsg->userName);
    }
    bool flag = true;
    std::string room;
    if (reqMsg->reqcode == RequestCode::AutoRoom)
    {
        //直接加入房间
        room = m_redis->joinRoom(reqMsg->userName);
    }
    else
    {
        //加入指定名字的房间
        room = reqMsg->roomName;
        flag = m_redis->joinRoom(reqMsg->userName,room);
    }
    //如果加入成功
    if (flag)
    {
        //得到分数
        //没有分数说明是第一次加入房间 --> 从mysql读取分数
        if (score == 0)
        {
            std::string sql = "select score from information where name = '" + reqMsg->userName + "'";
            assert(m_mysql->query(sql));
            m_mysql->next();
            //因为每次查询结果集都会清空结果集再查
            score = std::stoi(m_mysql->value(0));
        }
        //更新当前房间分数
        m_redis->updateUserScorer(room,reqMsg->userName,score);
        int a = m_redis->getOldScore(reqMsg->userName,room);
        Debug("更新后分数:%d",a);
        //存储数据到单例
        RoomList* roomList = RoomList::getInstance();
        roomList->addList(room,reqMsg->userName,m_sendMsg);

        //回复数据
        resMsg.rescode = ResponseCode::JoinRoomOk;
        resMsg.data1 = std::to_string(m_redis->getPlayerCount(room));
        resMsg.roomName = room;
    }
    else
    {
        resMsg.rescode = ResponseCode::Failed;
        resMsg.data1 = "加入失败：当前房间已满";
    }
}

void Communication::handleSearchRoom(Message *reqMsg, Message &resMsg)
{
    bool flag = m_redis->searchRoom(reqMsg->roomName);
    resMsg.rescode = ResponseCode::SearchRoomOk;
    resMsg.data1 = flag ? "true" : "false";
    Debug("searchRoom:%s",resMsg.data1.data());
}

void Communication::handleGameOver(Message *reqMsg, Message &resMsg)
{
    //就更新数据
    int score = std::stoi(reqMsg->data1);
    //redis
    m_redis->updateUserScorer(reqMsg->roomName,reqMsg->userName,score);
    //mysql
    char sql[1024];
    sprintf(sql,"update information set score = %d where name = '%s'",score,reqMsg->userName.data());
    m_mysql->update(sql);
}

void Communication::handleLeaveRoom(Message *reqMsg, Message &msg)
{
    msg.rescode = ResponseCode::OtherLeaveRoom;
    m_redis->leaveRoom(reqMsg->roomName,reqMsg->userName);
    RoomList::getInstance()->removePlayer(reqMsg->roomName,reqMsg->userName);
    auto players = RoomList::getInstance()->getPlayers(reqMsg->roomName);
    msg.data1 = std::to_string(players.size());
    for (auto it : players)
    {
        Codec code(&msg);
        it.second(code.encodeMsg());
    }
}

void Communication::handleGoodBye(Message *reqMsg)
{
    //修改玩家的登录状态
    char sql[1024] = {0};
    sprintf(sql,"update information set status = 0 where name = '%s'",reqMsg->userName.data());
    m_mysql->update(sql);
    //和客户端断开链接
    m_disconnection();
}

void Communication::prepareStartGame(std::string roomName, std::string data)
{
    RoomList* list = RoomList::getInstance();
    userMap players = list->getPlayers(roomName);
    //发送房间人数和房间名字给房间内的所有玩家
    for (auto it : players)
    {
        //向房间成员发送信息
        Debug("开始回复数据-------------");
        it.second(data);
    }

    list->addNum(roomName);
    bool flag = list->isRoomReady(roomName);
    if (flag)
    {
        //房间满了，处理游戏发牌
        startGame(players,roomName);
    }
}

void Communication::dealCards(userMap players)
{
    Message msg;
    initCards();
    //洗牌 每次取一张牌
    for (int i = 0;i<51;++i)
    {
        auto card = takeOneCard();
        std::string all = std::to_string(card.first) + "-" + std::to_string(card.second) + "#";
        msg.data1 += all;
    }
    //剩余的三张牌
    for (const auto card : m_cards)
    {
        std::string all = std::to_string(card.first) + "-" + std::to_string(card.second) + "#";
        msg.data2 += all;
    }
    msg.rescode = ResponseCode::DealCards;
    Codec code(&msg);
    //发送给房间里面的人
    for (const auto play:players)
    {
        play.second(code.encodeMsg());
    }
}

void Communication::initCards()
{
    m_cards.clear();
    //花色
    for (int i=1;i<=4;++i)
    {
        //点数
        for (int j=1;j<=13;++j)
        {
            m_cards.insert(make_pair(i,j));
        }
    }
    m_cards.insert(make_pair(0,14));
    m_cards.insert(make_pair(0,15));
}

std::pair<int, int> Communication::takeOneCard()
{
    // 随机数种子来源（硬件随机数，如果系统支持）
    std::random_device div;
    // 随机数引擎（梅森旋转算法），用 div() 作为种子初始化
    std::mt19937 gen(div());
    // 均匀分布，生成 [] 范围的整数
    std::uniform_int_distribution<int> dis(0,m_cards.size()-1);
    //生成随机数
    int num = dis(gen);

    //取出对应位置的卡牌
    auto it = m_cards.begin();
    for (int i=0;i<num;++i,++it);
    m_cards.erase(it);
    return *it;
}

void Communication::noticyOtherPlayers(std::string roomName, std::string userName, std::string data)
{
    //取出其他两个玩家
    auto players = RoomList::getInstance()->getOtherPlayers(roomName, userName);
    assert(!players.empty());
    for (const auto& it : players)
    {
        it.second(data);
    }
}

void Communication::restartGame(Message * msg)
{
    //取出玩家
    auto players = RoomList::getInstance()->getPlayers(msg->roomName);
    //判断玩家数量
    if (players.size() == 3)
    {
        //清空房间内的玩家
        RoomList::getInstance()->clearRoom(msg->roomName);
    }
    //将玩家添加到单例对象中
    RoomList::getInstance()->addList(msg->roomName,msg->userName,m_sendMsg);

    players = RoomList::getInstance()->getPlayers(msg->roomName);
    if (players.size() == 3)
    {
        //开始游戏
        startGame(players,msg->roomName);
    }
}

void Communication::startGame(userMap players,std::string roomName)
{
    //发送一套洗完的牌
    dealCards(players);
    //通知玩家可以开始游戏了
    Message msg;
    msg.rescode = ResponseCode::StartGame;
    //data1 : 用户名:次序:分数  次序按分数降序
    msg.data1 = m_redis->playerOrder(roomName);
    Codec code(&msg);
    for (const auto it : players)
    {
        it.second(code.encodeMsg());
    }
}


