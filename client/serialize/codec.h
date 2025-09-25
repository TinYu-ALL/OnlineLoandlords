#ifndef CODEC_H
#define CODEC_H

#include <QByteArray>
#include <QSharedPointer>
#include "information.pb.h"

//结构体与protobuf里面的数据是一致的
//序列化 ==> 基于这个结构体
//反序列化 ==> 将序列化的数据解析存储到这个结构体里面
struct Message
{
    QByteArray userName;
    QByteArray roomName;
    QByteArray data1;
    QByteArray data2;
    QByteArray data3;
    RequestCode reqcode;
    ResponseCode rescode;
};

class codec
{
public:
    //序列化
    codec(Message* msg);
    //返序列化
    codec(QByteArray array);
    //数据编码
    QByteArray encodeMsg();
    //数据解码
    QSharedPointer<Message> decodeMsg();
    //重新加载数据
    void reLoad(QByteArray array);
    void reLoad(Message* msg);
private:
    QByteArray m_array;
    Information m_obj; //用于数据的序列化与反序列化
};

#endif // CODEC_H
