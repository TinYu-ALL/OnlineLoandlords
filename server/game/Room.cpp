//
// Created by TingYu on 25-8-25.
//

#include "Room.h"

#include <iostream>

#include "JsonParse.h"
#include "Log.h"

Room::~Room()
{
    if (m_redis)
    {
        delete m_redis;
    }
}

bool Room::initComunication()
{
    //读配置信息
    JsonParse parse;
    std::shared_ptr<DBinfo> ptr = parse.getDatabaseInfo(JsonParse::Redis);
    //tcp://127.0.0.1:6379
    std::string info = "tcp://" + ptr->ip + ":" + std::to_string(ptr->port);
    m_redis = new sw::redis::Redis(info);
     //测试连接
     if (m_redis->ping() == "PONG")
     {
         Debug("连接 redis 服务器成功...");
         return true;
     }
    return false;
}

void Room::clear()
{
    m_redis->flushdb();
}

void Room::saveRsaKey(const std::string field, std::string value)
{
    m_redis->hset("RSA",field,value);
}

std::string Room::getKey(std::string filed)
{
    auto val = m_redis->hget("RSA",filed);
    if (val.has_value())
    {
        return val.value();
    }
    return std::string();
}

std::string Room::joinRoom(std::string userName)
{
    //找房间
    std::optional<std::string> room;
    do
    {
        if (m_redis->scard(doubleRoom) > 0)
        {
            room = m_redis->srandmember(doubleRoom);
            break;
        }
        if (m_redis->scard(signalRoom) > 0)
        {
            room = m_redis->srandmember(signalRoom);
            break;
        }
        //随机生成房间名
        room = generateRoomName();
    }while (0);
    //得到了房间名 --> 加入指定房间
    joinRoom(userName,room.value());
    return room.value();
}

bool Room::joinRoom(std::string userName, std::string roomName)
{
    //是不是满了 zset房间信息最多三条
    if (m_redis->zcard(roomName) >= 3)
    {
        return false;
    }
    //判断是不是有这个房间
    if (!m_redis->exists(roomName))
    {
        m_redis->sadd(signalRoom,roomName);
    }
    //更改房间信息移动房间
    else if (m_redis->sismember(signalRoom,roomName))
    {
        m_redis->smove(signalRoom,doubleRoom,roomName);
    }
    else if (m_redis->sismember(doubleRoom,roomName))
    {
        m_redis->smove(doubleRoom,triplelRoom,roomName);
    }
    else
    {
        assert(false);  //异常情况，直接退出
    }

    //加入房间
    m_redis->hset("Players",userName,roomName);
    m_redis->zadd(roomName,userName,0);
    return true;
}

std::string Room::generateRoomName()
{
    // 随机数种子来源（硬件随机数，如果系统支持）
    std::random_device div;
    // 随机数引擎（梅森旋转算法），用 div() 作为种子初始化
    std::mt19937 gen(div());
    // 均匀分布，生成 [10000, 99999] 范围的整数
    std::uniform_int_distribution<int> dis(10000,99999);
    //生成随机数
    int num = dis(gen);
    return std::to_string(num);
}

int Room::getPlayerCount(std::string roomName)
{
    int count = m_redis->zcard(roomName);
    return count;
}

std::string Room::getOldRoom(std::string userName)
{
    auto roomName = m_redis->hget("Players",userName);
    if (roomName.has_value())
    {
        return roomName.value();
    }
    return std::string();
}

int Room::getOldScore(std::string userName, std::string roomName)
{
    if (roomName.empty())
    {
        return 0;  // 避免去 Redis 查空 key
    }
    auto score = m_redis->zscore(roomName,userName);
    if (score.has_value())
    {
        return score.value();
    }
    return 0;
}

void Room::updateUserScorer(std::string roomName, std::string userName,int score)
{
    m_redis->zadd(roomName,userName,score);
}

std::string Room::playerOrder(std::string roomName)
{
    //data1 : 用户名-次序-分数 ；次序按分数降序
    std::string data;
    int index = 0;
    std::vector<std::pair<std::string ,double>> output;
    m_redis->zrevrange(roomName,0,-1,std::back_inserter(output));
    for (const auto it : output)
    {
        data += it.first + ":" + std::to_string(++index) + ":" + std::to_string(static_cast<int>(it.second)) + "#";
    }
    return data;
}

void Room::leaveRoom(std::string roomName, std::string userName)
{
    //只移动一次
    if (m_redis->sismember(triplelRoom,roomName))
    {
        m_redis->smove(triplelRoom,invalidRoom,roomName);
    }
    //从房间信息中删除玩家
    m_redis->zrem(roomName,userName);
    int count = m_redis->zcard(roomName);
    //如果房间没人了，就删掉
    if (count == 0)
    {
        m_redis->del(roomName);
        m_redis->srem(invalidRoom,roomName);
    }
}

bool Room::searchRoom(std::string roomName)
{
    //找二人间
    bool flag = m_redis->sismember(doubleRoom,roomName);
    //找单人间
    if (!flag)
    {
        flag = m_redis->sismember(signalRoom,roomName);
    }
    return flag;
}
