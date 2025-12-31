/**
 * FileName: dbini.h
 * Author: Created by JiaYeHui 2013-07-18
 */
#ifndef _DBINI_H_
#define _DBINI_H_

#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include "dataconst.h"
#include "rsparameter.h"

#include "tcp/sysunix.h"
#include "tcp/adsdef.h"
#include "tcp/adsresp.h"
#include "tcp/adstcp.h"
#include "mysql/mysql.h"
#include "mysql/errmsg.h"
#include <mysql/mysqld_error.h>

#define    NSTR    ""
#define MAX_ECAP_LENGTH 40960
#define adsbool int
#define adsfalse 0
#define adstrue 1

#define MAX_MUL_ROWS 30

/**
 * 本类对MySQL的接口进行了简单封装，主要包括如下功能:
 *     1、内部保存了连接信息
 *     2、数据库自动重连功能
 *     3、非SELECT语句后获取结果集抛出异常
 *     4、获取SQL影响行数出错时抛出异常
 */

extern char g_sqlhost[128];      // 登录主机IP
extern char g_sqluser[128];      // 登录ID
extern char g_sqlpasswd[128];    // 登录密码
extern MYSQL* g_sqlhandle;       // SQL操作句柄
extern int  g_sqlintrans;        // 当前SQL是否处于事务中
extern unsigned int g_sqlovertime; // 连接超时时长
extern unsigned int g_sqlport;     // 数据库端口p

/**
 * 数据库连接
 */
int  open_database(const char* host, const char* user, const char* passwd, int iOverTime, int iPort);
void close_database();
int  Ping();


/**
 * 执行Query
 */
int adssql_query(const char *query, unsigned int length);
unsigned long adssql_affected_rows();
MYSQL_RES* adssql_fetch_result();
MYSQL_RES* adssql_use_result();

/**
 * 事务处理语句
 */
int begin_trans();
int commit_trans();
int rollback_trans();

int Sdb1(int s);
int Stb1(int s);
int Sdb2(const char *s);
int Stb2(const char *s);

void adssql_escape_string(const char *buff,char *szTmp);
char * adssql_valistr(char *str);


/*-----------------------------------------------------------------------
 * Function Name: get_hash_num
 *          Desc: 根据传入字符串,进行MD5计算,并取后3位值。
 *         Input: 
 *            szStr: 传入字符串
 *        Return: 返回小于1000的整数。
 *-----------------------------------------------------------------------*/
int get_hash_num(char *szStr);


/*-----------------------------------------------------------------------
 * Function Name: get_digit_dbtable_name
 *          Desc: 根据传入数字进行分库分表 如12345，则结果： db_45.table_3
 *         Input: 
 *               sDbName: 数据库名
 *            sTableName: 表名
 *                  sKey: 传入的数字
 *         Output: 
 *               sDbinfo: 返回分库分表结果 如：db_45.table_3
 *        Return: 返回0成功，-1失败
 *-----------------------------------------------------------------------*/
int get_digit_dbtable_name(char*  sDbName, char*  sTableName, char*  sKey,char *sDbinfo);

/*-----------------------------------------------------------------------
 * Function Name: get_hash_dbtable_name
 *          Desc: 根据传入字符串进行分库分表 如AAAA，则结果： db_BB.table_A
 *         Input: 
 *               sDbName: 数据库名
 *            sTableName: 表名
 *                  sKey: 传入的字符串
 *         Output: 
 *               sDbinfo: 返回分库分表结果 如：db_BB.table_A
 *        Return: 返回0成功，-1失败
 *-----------------------------------------------------------------------*/
int get_hash_dbtable_name(char*  sDbName, char*  sTableName, char*  sKey,char *sDbinfo);

#endif

