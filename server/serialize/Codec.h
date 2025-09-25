//
// Created by TingYu on 25-8-23.
//

#ifndef CODEC_H
#define CODEC_H

#include <string>
#include <memory>
#include "Information.pb.h"

//结构体与protobuf里面的数据是一致的
//序列化 ==> 基于这个结构体
//反序列化 ==> 将序列化的数据解析存储到这个结构体里面
struct Message
{
    std::string userName;
    std::string roomName;
    std::string data1;
    std::string data2;
    std::string data3;
    RequestCode reqcode;
    ResponseCode rescode;
};

class Codec
{
public:
    //序列化
    Codec(Message* msg);
    //返序列化
    Codec(std::string array);
    //数据编码
    std::string encodeMsg();
    //数据解码
    std::shared_ptr<Message> decodeMsg();
    //重新加载数据
    void reLoad(std::string array);
    void reLoad(Message* msg);
private:
    std::string m_array;
    Information m_obj; //用于数据的序列化与反序列化
};



#endif //CODEC_H
