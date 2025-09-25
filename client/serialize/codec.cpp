#include "codec.h"

codec::codec(Message *msg)
{
    reLoad(msg);
}

codec::codec(QByteArray array)
{
    reLoad(array);
}

QByteArray codec::encodeMsg()
{
    std::string out;
    m_obj.SerializeToString(&out);
    return QByteArray::fromStdString(out);
}

QSharedPointer<Message> codec::decodeMsg()
{
    std::string data = m_array.toStdString();
    m_obj.ParseFromString(data);
    Message* msg = new Message;
    msg->userName = QByteArray::fromStdString(m_obj.username());
    msg->roomName = QByteArray::fromStdString(m_obj.roomname());
    msg->data1 = QByteArray::fromStdString(m_obj.data1());
    msg->data2 = QByteArray::fromStdString(m_obj.data2());
    msg->data3 = QByteArray::fromStdString(m_obj.data3());
    msg->reqcode = m_obj.request();
    msg->rescode = m_obj.response();

    QSharedPointer<Message> ptr(msg,[this](Message* pt){
        delete pt;
    });
    return ptr;
}

void codec::reLoad(QByteArray array)
{
    m_array = array;
}

void codec::reLoad(Message* msg)
{
    m_obj.set_username(msg->userName.toStdString());
    m_obj.set_roomname(msg->roomName.toStdString());
    m_obj.set_data1(msg->data1.toStdString());
    m_obj.set_data2(msg->data2.toStdString());
    m_obj.set_data3(msg->data3.toStdString());
    m_obj.set_request(msg->reqcode);
    m_obj.set_response(msg->rescode);
}
