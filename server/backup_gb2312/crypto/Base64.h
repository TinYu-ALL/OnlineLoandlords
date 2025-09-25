//
// Created by TingYu on 25-8-23.
//

#ifndef BASE64_H
#define BASE64_H



#include <string>
using namespace std;

class Base64
{
public:
    explicit Base64() = default;

    //编码
    string encode(string data);
    string encode(const char* data, int len);
    //解码
    string decode(string data);
    string decode(const char* data, int len);
    
};



#endif //BASE64_H
