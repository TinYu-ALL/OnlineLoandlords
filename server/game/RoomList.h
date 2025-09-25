//
// Created by TingYu on 25-8-26.
//

#ifndef ROOMLIST_H
#define ROOMLIST_H

#include <string>
#include <map>
#include <functional>
#include <mutex>
#include <unordered_set>

using callBack = std::function<void(std::string)>;
using userMap = std::map<std::string, callBack>;

//用于不同玩家之间的通信
//单例懒汉  保存玩家、信息、fd
class RoomList {
public:
    RoomList(const RoomList&) = delete;
    RoomList& operator=(const RoomList&) = delete;

    static RoomList* getInstance();
    //添加用户
    void addList(std::string roomName, std::string userName, callBack callback);
    //获取玩家信息
    userMap getPlayers(std::string roomName);
    //得到房间内的其他玩家
    userMap getOtherPlayers(std::string roomName, std::string userName);

    //删除玩家旧的映射
    void removePlayer(std::string roomName, std::string userName);

    //清空房间里面的玩家
    void clearRoom(std::string roomName);

    //计数
    void addNum(std::string roomName);
    //判断是否满了
    bool isRoomReady(std::string roomName);

private:
    RoomList() = default;
    ~RoomList() = default;
    // map< 房间名 ,map< 用户名 ， 通信 > > 通信这里是可调用对象
    std::map<std::string, userMap> m_roomLists;
    std::mutex m_mutex;
    //处理第二次自动加入房间三人都点才开始
    std::map<std::string, int> m_ifThree;
};



#endif //ROOMLIST_H
