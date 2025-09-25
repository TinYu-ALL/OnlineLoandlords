//
// Created by TingYu on 25-8-24.
//

#ifndef COMMUNICATION_H
#define COMMUNICATION_H

#include <functional>
#include "AesCrypto.h"
#include "Codec.h"
#include "Buffer.h"
#include "MysqlConn.h"
#include "Room.h"
#include "RoomList.h"

class Communication {
public:

    //包装器
    using writeFunc = function<void(string)>;
    using deleteFunc = function<void()>;
    void setCallBack(writeFunc func1, deleteFunc func2);

    //处理客户端的数据
    void parseReqData(Buffer* buf);

    Communication();
    ~Communication();
    //处理客户端注册
    void handleRegist(Message* reqMsg, Message& resMsg);
    //处理客户端登录
    void handleLogin(Message* reqMsg, Message& resMsg);
    //处理AES密钥
    void handleAesKey(Message* reqMsg, Message& resMsg);
    //处理加入房间
    void handleJoinRoom(Message* reqMsg, Message& resMsg);
    //处理搜索房间
    void handleSearchRoom(Message* reqMsg, Message& resMsg);
    //处理游戏结束
    void handleGameOver(Message* reqMsg, Message& resMsg);
    //处理离开房间
    void handleLeaveRoom(Message* reqMsg, Message& resMsg);
    //处理退出登录
    void handleGoodBye(Message* reqMsg);

    //为开始游戏做准备  发送信息给房间里面的其他人
    void prepareStartGame(std::string roomName, std::string data);
    //处理游戏发牌
    void dealCards(userMap players);
    //初始化牌组
    void initCards();
    //随机拿出一张牌
    std::pair<int,int> takeOneCard();
    //通知其他玩家
    void noticyOtherPlayers(std::string roomName, std::string userName, std::string data);
    //重新开始游戏
    void restartGame(Message * msg);
    //开始游戏
    void startGame(userMap players,std::string roomName);
    // 维护每个房间里，哪些玩家点了 Continue（用于autoroom那些的restartgame）
    static std::unordered_map<std::string, std::unordered_set<std::string>> readyPlayers;

private:
    writeFunc m_sendMsg;
    deleteFunc m_disconnection;
    AesCrypto* m_aes = nullptr;
    MysqlConn* m_mysql = nullptr;
    Room* m_redis = nullptr;
    std::multimap<int,int> m_cards;
};



#endif //COMMUNICATION_H
