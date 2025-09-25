#pragma once
#include <chrono>
#include <iostream>
#include <mysql.h>
using namespace std;

class MysqlConn
{
public:
	//初始化数据块连接
	MysqlConn();
	//释放数据块资源
	~MysqlConn();
	//连接数据块
	bool connect(string user, string pwds, string db, string ip, unsigned short port = 3306);
	//更新数据库 insert delete update
	bool update(string sql);
	//查询数据库
	bool query(string sql);
	//遍历查询得到的结果集
	bool next();
	//得到结果集中的字段值
	string value(int index);

	// //刷新连接的起始的空闲时间点
	// void refreshAliveTime();
	// //返回存活时间
	// long long getAliveTime() const;

	//事务操作
	void transaction();
	//事务提交
	void commit();
	//事务回滚
	void rollback();
private:
	void freeResult();
	MYSQL* m_conn = NULL;			//连接mysql的实例
	MYSQL_RES* m_result = NULL;		//存储查询到的结果集
	MYSQL_ROW m_row = NULL;			//存储遍历到的结果集（二级指针 char**）
	// std::chrono::steady_clock::time_point m_aliveTime;	//记录进入空闲状态后的存活时间
};