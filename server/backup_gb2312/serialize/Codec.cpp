//
// Created by TingYu on 25-8-23.
//

#include "Codec.h"
#include <iostream>

codec::codec(Message *msg)
{
    reLoad(msg);
}

codec::codec(std::string array)
{
    reLoad(array);
}

std::string codec::encodeMsg()
{
    m_obj.SerializeToString(&m_array);
    return m_array;
}

std::shared_ptr <Message> codec::decodeMsg()
{
    m_obj.ParseFromString(m_array);
    Message* msg = new Message;
    msg->userName = m_obj.username();
    msg->data1 = m_obj.data1();
    msg->data2 = m_obj.data2();
    msg->data3 = m_obj.data3();
    msg->reqcode = m_obj.request();
    msg->rescode = m_obj.response();

    std::shared_ptr <Message> ptr(msg,[this](Message* pt){
        delete pt;
        std::cout <<"Message被析构了...";
    });
    return ptr;
}

void codec::reLoad(std::string array)
{
    m_array = array;
}

void codec::reLoad(Message* msg)
{
    m_obj.set_username(msg->userName);
    m_obj.set_data1(msg->data1);
    m_obj.set_data2(msg->data2);
    m_obj.set_data3(msg->data3);
    m_obj.set_request(msg->reqcode);
    m_obj.set_response(msg->rescode);
}
