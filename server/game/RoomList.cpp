//
// Created by TingYu on 25-8-26.
//

#include "RoomList.h"

#include <mutex>

#include "Log.h"

RoomList * RoomList::getInstance()
{
    static RoomList obj;
    return &obj;
}

void RoomList::addList(std::string roomName, std::string userName, callBack callback)
{
    std::lock_guard<std::mutex> locker(m_mutex);
    if (m_roomLists.find(roomName)!=m_roomLists.end())
    {
        //找到该房间了 --> 添加
        auto &value = m_roomLists[roomName];
        value.insert(std::make_pair(userName,callback));
    }
    else
    {
        userMap value = {{userName,callback}};
        m_roomLists.insert(std::make_pair(roomName,value));
    }
}

userMap RoomList::getPlayers(std::string roomName)
{
    std::lock_guard<std::mutex> locker(m_mutex);
    auto it = m_roomLists.find(roomName);
    if (it == m_roomLists.end())
    {
        //没找到
        return userMap();
    }
    userMap players = it->second;
    return players;
}

userMap RoomList::getOtherPlayers(std::string roomName, std::string userName)
{
    auto players = getPlayers(roomName);
    if (players.size() > 1)
    {
        auto it = players.find(userName);
        if (it != players.end())
        {
            players.erase(it);
            return players;
        }
    }
    return userMap();
}

void RoomList::removePlayer(std::string roomName, std::string userName)
{
    std::lock_guard<std::mutex> locker(m_mutex);
    auto item = m_roomLists.find(roomName);
    if (item!=m_roomLists.end())
    {
        auto players = item->second;
        auto it = players.find(userName);
        if (it!=players.end() && players.size() > 1 )
        {
            //如果大于1人，删除玩家信息
            m_roomLists[roomName].erase(userName);
        }
        else if (it!=players.end() && players.size() == 0 )
        {
            //如果1人，删除房间映射
            m_roomLists.erase(roomName);
        }
    }
}

void RoomList::clearRoom(std::string roomName)
{
    std::lock_guard<std::mutex> locker(m_mutex);
    auto item = m_roomLists.find(roomName);
    if (item!=m_roomLists.end())
    {
        m_roomLists.erase(item);
    }
}



void RoomList::addNum(std::string roomName)
{
    std::lock_guard<std::mutex> locker(m_mutex);
    m_ifThree[roomName]++;
}

bool RoomList::isRoomReady(std::string roomName)
{
    std::lock_guard<std::mutex> locker(m_mutex);
    auto it = m_ifThree.find(roomName);
    if (it!=m_ifThree.end() && it->second == 3)
    {
        m_ifThree.erase(it);
        return true;
    }
    return false;
}

