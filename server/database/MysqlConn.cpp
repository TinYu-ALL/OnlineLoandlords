#include "MysqlConn.h"

#include "Log.h"

MysqlConn::MysqlConn()
{
	m_conn = mysql_init(NULL);
	mysql_set_character_set(m_conn, "utf8");
}

MysqlConn::~MysqlConn()
{
	if (m_conn != NULL)
	{
		mysql_close(m_conn);
	}
	freeResult();
}

bool MysqlConn::connect(string user, string pwds, string db, string ip, unsigned short port)
{
	MYSQL* ptr = mysql_real_connect(m_conn, ip.c_str(), user.c_str(), pwds.c_str(), db.c_str(), port, nullptr, 0);
	return ptr != nullptr;
}

bool MysqlConn::update(string sql)
{
	if (mysql_query(m_conn, sql.c_str()))
	{
		return false;
	}
	return true;
}

bool MysqlConn::query(string sql)
{
	//清空上次的结果集内存
	freeResult();
	if (mysql_query(m_conn, sql.c_str()))
	{
		return false;
	}
	m_result = mysql_store_result(m_conn);
	return true;
}

bool MysqlConn::next()
{
	if (m_result != NULL)
	{
		m_row = mysql_fetch_row(m_result);
		if (m_row!=NULL)
		{
			return true;
		}
	}
	return false;
}

string MysqlConn::value(int index)
{
	int colCount =  mysql_num_fields(m_result); 
	if (index >= colCount || index < 0)
	{
		return string();
	}
	char* val = m_row[index];
	Debug("查询出的数据：%s",val);
	//获取index字段数据的字节长度，确保 char*--> string 不会出现问题
	unsigned long length = mysql_fetch_lengths(m_result)[index];
	return string(val,length);
}

void MysqlConn::transaction()
{
	// auto_mode 1自动 0手动
	mysql_autocommit(m_conn,0);
}

void MysqlConn::commit()
{
	mysql_commit(m_conn);
	mysql_autocommit(m_conn,1);
}

void MysqlConn::rollback()
{
	mysql_rollback(m_conn);
	mysql_autocommit(m_conn,1);
}

void MysqlConn::freeResult()
{
	if (m_result)
	{
		mysql_free_result(m_result);
		m_result = NULL;
	}
}
