//
// Created by TingYu on 25-8-25.
//

#ifndef JSONPARSE_H
#define JSONPARSE_H
#include <memory>
#include <string>
#include <json/json.h>

struct DBinfo
{
    std::string ip;
    unsigned short port;
    std::string user;
    std::string password;
    std::string dbname;
};

class JsonParse {
public:
    enum DBType{Mysql,Redis};
    JsonParse(const std::string fileName = "/home/tinyu/projects/Online-LandLord/server/config/config.json");

    //解析json获取对应数据库的数据
    std::shared_ptr<DBinfo> getDatabaseInfo(JsonParse::DBType type);

private:
    Json::Value m_root;
};



#endif //JSONPARSE_H
