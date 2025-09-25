//
// Created by TingYu on 25-8-25.
//

#ifndef ROOM_H
#define ROOM_H

#include <string>
#include <sw/redis++/redis++.h>

/*
 *  set:  房间存储 [ key（signalRoom,doubleRoom,tripleRoom） value(string房间名) ]
 *
 *  hashs:  玩家存储 key("Players") [ value1( filed(玩家名),value(玩家房间名) ) ...]
 *
 *  zset:   玩家分组，存储玩家和房间的映射
 *          key(房间名) [ value1( score(玩家分数),member(玩家名) )-value3最多三个 ]
 *
 *  hashs:  RSA存储 key(RSA) value(公钥，私钥)
 *
 */

class Room {
public:
    Room() = default;
    ~Room();

    //初始化redis
    bool initComunication();
    //清空数据 flushdb
    void clear();
    //保存密钥对     hset
    void saveRsaKey(const std::string field,std::string value);
    //取出密钥  hget
    std::string getKey(std::string filed);

    //加入房间
    std::string joinRoom(std::string userName);
    //加入指定房间
    bool joinRoom(std::string userName, std::string roomName);
    //随机生成房间名
    std::string generateRoomName();
    //取出房间里面的玩家数量
    int getPlayerCount(std::string roomName);
    //得到玩家上次的房间
    std::string getOldRoom(std::string userName);
    //得到玩家上次房间分数
    int getOldScore(std::string userName,std::string roomName);
    //更新分数
    void updateUserScorer(std::string roomName,std::string userName,int score);

    //组织开始游戏的次序信息
    std::string playerOrder(std::string roomName);

    //处理玩家离开房间
    void leaveRoom(std::string roomName,std::string userName);

    bool searchRoom(std::string roomName);

private:
    sw::redis::Redis* m_redis;
    std::string signalRoom;
    std::string doubleRoom;
    std::string triplelRoom;
    std::string invalidRoom;
};

#endif //ROOM_H
