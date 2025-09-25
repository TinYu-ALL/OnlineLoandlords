//
// Created by TingYu on 25-8-25.
//

#include "JsonParse.h"

#include <cassert>
#include <fstream>

JsonParse::JsonParse(const std::string fileName)
{
    std::ifstream s(fileName);
    assert(s.is_open());
    // Json::Reader rd;
    // rd.parse(s,m_root);
    // assert(m_root.isObject());

    Json::CharReaderBuilder builder;
    std::string errs;
    if (!Json::parseFromStream(builder, s, &m_root, &errs)) {
        throw std::runtime_error("Failed to parse json: " + errs);
    }
}

std::shared_ptr<DBinfo> JsonParse::getDatabaseInfo(JsonParse::DBType type)
{
    std::string  dbname = type == DBType::Mysql ? "mysql" : "redis";
    DBinfo * info = new DBinfo;
    Json::Value node = m_root[dbname];
    info->port = node["port"].asInt();
    info->ip = node[std::string ("ip")].asString();

    // info->port = node.get("port","0").asInt();
    // info->ip = node.get("ip","0").asString();
    if (type == DBType::Mysql)
    {
        // info->user = node.get("user","").asString();
        // info->password = node.get("password","").asString();
        // info->dbname = node.get("dbname","").asString();

        info->user = node["user"].asString();
        info->password = node["password"].asString();
        info->dbname = node["dbname"].asString();
    }
    return std::shared_ptr<DBinfo>(info);
}
