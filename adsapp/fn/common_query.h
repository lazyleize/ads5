/**
 * FileName: common_query.h
 * Author: Created by qiudelong 2014/01/20
 */
#ifndef _COMMON_QUERY_H_
#define _COMMON_QUERY_H_

#include "ads_head.h"
#include "fn_all.h"
#include "comm_adsm.h"
#include "common_query_err.h"

//#define     DB_FILE  "/home/ads/src/adsapp/fn/db.xml"
//#define REQCMD_FILE     "/home/ads/src/adsapp/fn/ReqCmd.xml"
#define MAX_DB_CONN  100 //最大分库分表数
#define MAX_REQCMD   3000 //最大模板节点数


#define SETTYPE "SET AUTOCOMMIT=0"
#define BEGIN   "BEGIN"
#define COMMIT  "COMMIT"
#define ROLLBACK  "ROLLBACK"

#define MAX_FLD_LENGTH  1024
#define MAX_SQLCMD_LENGTH  10240
#define MAX_REQ_SIZE  1024
#define MAX_LINE_SIZE  100

//模板信息
typedef struct _STReqCmd
{
        int  reqid;    //请求编号，通过该编号从配置中找到对应的SQL语句模板。
        int  flag;
        int  db_no;
        int  db_type;
        char db_field[128]; //分库分表的字段
        char sReqSQL[MAX_LINE_SIZE][MAX_FLD_LENGTH];//    sql    
}STReqCmd;

/*
//模板链表结构
typedef struct _ST_REQ_CMD_LIST
{
STReqCmd reqCmdInfo;
struct _ST_REQ_CMD_LIST *next;
}ReqCmdNode;
*/

/*-----------------------------------------------------------------------
 * Function Name: add_reqcmd_node
 *          Desc: 新增一个模板链表节点空间
 *       Input: 无 
 *      Output: 无
 *      Return: 成功返回节点指针 失败返回NULL
 *-----------------------------------------------------------------------*/

STReqCmd* add_reqcmd_node();

/*-----------------------------------------------------------------------
 * Function Name: free_reqcmd_nodelist
 *          Desc: 释放所有模板信息链表节点
 *       Input: 无
 *      Output: 无
 *      Return: 无
 *-----------------------------------------------------------------------*/

void free_reqcmd_nodelist();

typedef struct _ST_PUB_ANS_ {
        char sResult[8];        /* 返回值 */
        char szErrInfo[128];    /* 结果信息，iResult=0时，置为OK */
} ST_PUB_ANS;

typedef struct {   //交易日志
        int reqid;   //请求编号，通过该编号从配置中找到对应的SQL语句模板。    
        int flag;    // 1 单笔查询 2 批量查询3汇总查询
        int offset;  //为偏移量
        int limit;   //为单次查询条数

        char    fields[MAX_FLD_LENGTH+1];            //
        char    sql_cmd[MAX_SQLCMD_LENGTH+1];
} ST_QUERYINFO;

typedef struct _FieldInfo
{
        char field_name[128];    //请求编号，通过该编号从配置中找到对应的SQL语句模板。
        char field_value[MAX_FLD_LENGTH];//    sql

}FieldInfo;

//分库分表信息结构体
typedef struct _STDBInfo
{
        int  db_no;
        char ip[128];
        char user[128]; //分库分表的字段
        char password[128];//    sql    
        int  port;
        char charset[128];//数据库字符集
        MYSQL* sqlConn;//SQL句柄
}STDBInfo;

//xml opt

/*-----------------------------------------------------------------------
 * Function Name: get_dbinfo_list
 *          Desc: 从xml获取数据库信息记入数据库信息结构体数组
 *       Input: 无
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_dbinfo_list();

/*-----------------------------------------------------------------------
 * Function Name: get_req_cmd_list
 *          Desc: 从xml中获取模板信息并记入链表
 *       Input: 无 
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_req_cmd_list();

/*-----------------------------------------------------------------------
 * Function Name: get_reqcmd_node
 *          Desc: 从连表中查找对应的模板信息节点并返回模板信息结构体
 *       Input: reqid 模板id
 *      Output: 无
 *      Return: 成功返回模板信息结构体指针 失败返回NULL
 *-----------------------------------------------------------------------*/

STReqCmd* get_reqcmd_node(int reqid );

//db opt
/*-----------------------------------------------------------------------
 * Function Name: list_connet_db
 *          Desc: 发起所有的数据库链接 并记入全局数据库信息结构体数组
 *       Input: 无 
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int list_connet_db();

/*-----------------------------------------------------------------------
 * Function Name: list_close_alldb
 *          Desc: 释放所有数据库链接
 *       Input: 无
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int list_close_alldb();

/*-----------------------------------------------------------------------
 * Function Name: sigle_reconnet_db
 *          Desc: 重新链接单个数据库链接
 *       Input: dbinfo 数据库信息结构体指针
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int sigle_reconnet_db(STDBInfo *dbinfo);

/*-----------------------------------------------------------------------
 * Function Name: close_one_db
 *          Desc: 释放某个数据库链接
 *       Input: sqlConn 数据库链接句柄
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int close_one_db(MYSQL* sqlConn);

/*-----------------------------------------------------------------------
 * Function Name: ping_db
 *          Desc: 对数据库链接句柄发起ping检查是否通
 *       Input: sqlConn 数据库链接句柄
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int ping_db(MYSQL* sqlConn);

/*-----------------------------------------------------------------------
 * Function Name: my_query_select
 *          Desc: 执行输入的SQL串 
 *       Input: mysql 数据库链接句柄 query SQL串 length SQL串长度
 *      Output: 无(实事上,SQL返回结果已存在)
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int my_query_select(STDBInfo *STDBInfo, const char *query, unsigned int length);

/*-----------------------------------------------------------------------
 * Function Name: escape_string
 *          Desc: 字符串SQL 转义
 *       Input: szStr 源串 len串长度 size容串大小 
 *      Output: szStr  转义后的字符串
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
void escape_string(char *szStr, int len, int size);

/*-----------------------------------------------------------------------
 * Function Name: get_dbconn
 *          Desc: 查换对应数据库信息结构体
 *       Input: db_no 值于间 0-99
 *      Output: 无
 *      Return: 成功返回节点指针 失败返回NULL
 *-----------------------------------------------------------------------*/
STDBInfo* get_dbconn(int db_no);

//----- others
/*-----------------------------------------------------------------------
 * Function Name: xml_escape
 *          Desc: xml字符串特殊字符转义
 *       Input: src 源串 
 *      Output: src  转义后串
 *      Return: 转义后串
 *-----------------------------------------------------------------------*/
char* xml_escape(char* src);

/*-----------------------------------------------------------------------
 * Function Name: my_escape
 *          Desc: 把源串中的目标串代换成子串
 *       Input: src 源串 org目标串 sub子串 
 *      Output: src  替换后的字符串
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int  my_escape(char* src,const char* org,const char* sub);

/*-----------------------------------------------------------------------
 * Function Name: get_now_time
 *          Desc: 获取%04d-%02d-%02d %02d:%02d:%02d格式的当前时间
 *       Input: str 接收字符串指针
 *      Output: str 时间字符串
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_now_time(char *str);

/*-----------------------------------------------------------------------
 * Function Name: check_date_time
 *          Desc: 检查字符串是否为YYYY-MM-DD式的日期类型且数值正确
 *       Input: src 
 *      Output: 无
 *      Return: 返回0表是，其它表否
 *-----------------------------------------------------------------------*/
int check_date_time(const char * pstrDateTime);

//平台有一样的
//int Sdb2(const char *s);

//int Stb2(const char *s);

/*-----------------------------------------------------------------------
 * Function Name: md5_Sdb1
 *            Desc: 根据关键字段值生成分库分表库键值
 *         Input: szStr 分库分表关键字段值 
 *        Output: 无
 *        Return: md5分库分表库键值
 *-----------------------------------------------------------------------*/
int md5_Sdb1(char* szStr);

/*-----------------------------------------------------------------------
 * Function Name: md5_Stb1
 *          Desc: 根据关键字段值生成分库分表表键值
 *       Input: szStr 分库分表关键字段值 
 *      Output: 无
 *      Return: md5分库分表表键值
 *-----------------------------------------------------------------------*/

int md5_Stb1(char* szStr);

/*-----------------------------------------------------------------------
 * Function Name: cq_get_value
 *            Desc: 获取字段值和名字
 *         Input: fldset入参字段集 db_field关键字段名 stReqCmd模板信息
 *        Output: name字段名串 value字段值串
 *        Return: 返回0成功，其它失败返回值
 < 0 //出错了
 = 0  //找到了对应的变量
 = 1 //没有找到对应的变量
 *-----------------------------------------------------------------------*/
int cq_get_value(char* name, char* value, FieldInfo* fldset,
                 char* db_field, STReqCmd* stReqCmd);

/*-----------------------------------------------------------------------
 * Function Name: get_fld
 *          Desc: 把入参字段列表加到fldset 并把关键字段存到db_field 并检查关键字段是否存在
 *       Input: stQyeryInfo入参集  
 *      Output: db_field关键字段 fldset入参字段集 stAns返回结果集
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_fld(ST_QUERYINFO *stQyeryInfo, char* db_field,
                FieldInfo* fldset, ST_PUB_ANS* stAns);

/*-----------------------------------------------------------------------
 * Function Name: replace_fld
 *            Desc: 把入参集中的对应字段值替换到模板中
 *         Input: source替换前的串 stReqCmd查询模板信息 db_field关键字段 fldset入参字段集
 *        Output: source替换后的串
 *        Return: 返回值
 < 0 //出错了
 = 0  //变量没有被替换
 = 1 //变量被替换
 *-----------------------------------------------------------------------*/
int replace_fld(char* source,  FieldInfo* fldset, char* db_field, STReqCmd* stReqCmd);


/*-----------------------------------------------------------------------
 * Function Name: get_sql_cmd
 *          Desc: 替换模板变量生成最后的SQL 保存在stQyeryInfo的sql_cmd中
 *       Input: stReqCmd 模板信息结构体
 *      Output: stQyeryInfo入参集 stAns 返回结果集
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int  get_sql_cmd(ST_QUERYINFO *stQyeryInfo, STReqCmd* stReqCmd, ST_PUB_ANS* stAns);

//service
/*-----------------------------------------------------------------------
 * Function Name: do_query
 *          Desc: common query 查询主函数 查询并返回查询结果XML
 *       Input: 无 
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int do_query();

/*-----------------------------------------------------------------------
 * Function Name: get_stat_rec
 *          Desc: 统计查询执行函数
 *       Input: stQyeryInfo入参信息结构体指针 pDbNode数据库信息结构体
 *      Output: sRecInfo返回结果串 total记录总条数
 ret_num 返回记录数 stAns返回结果集
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_stat_rec(ST_QUERYINFO stQyeryInfo, char* sRecInfo,  int *total,
                 int  *ret_num, STDBInfo *pDbNode,  ST_PUB_ANS* stAns);

/*-----------------------------------------------------------------------
 * Function Name: get_multi_rec
 *          Desc: 多笔查询执行函数
 *       Input: stQyeryInfo入参信息结构体指针 pDbNode数据库信息结构体
 *      Output: sRecInfo返回结果串 total记录总条数
 ret_num 返回记录数 stAns返回结果集
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_multi_rec(ST_QUERYINFO stQyeryInfo, char* sRecInfo,  int *total,
                  int  *ret_num, STDBInfo *pDbNode,  ST_PUB_ANS* stAns);

/*-----------------------------------------------------------------------
 * Function Name: get_total
 *          Desc: 查询总笔数
 *       Input: stQyeryInfo入参信息结构体指针 pDbNode数据库信息结构体
 *      Output: total记录总条数 stAns返回结果集
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_total(ST_QUERYINFO stQyeryInfo,  int *total, STDBInfo *pDbNode,  ST_PUB_ANS* stAns);

/*-----------------------------------------------------------------------
 * Function Name: get_single_rec
 *          Desc: 单笔执行函数
 *         Input: stQyeryInfo入参信息结构体指针 pDbNode数据库信息结构体
 *        Output: sRecInfo返回结果串 total记录总条数
 *                  ret_num 返回记录数 stAns返回结果集
 *        Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_single_rec(ST_QUERYINFO stQyeryInfo, char *sRecInfo, int *total,
                   int  *ret_num, STDBInfo *pDbNode,  ST_PUB_ANS* stAns);

/*-----------------------------------------------------------------------
 * Function Name: get_query_info
 *          Desc: 从xml中获取入参信息(字段)
 *       Input: 无
 *      Output: stQyeryInfo 入参接收结构体 stAns返回结果信结构体
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_query_info(ST_QUERYINFO *stQyeryInfo, ST_PUB_ANS* stAns);

/*-----------------------------------------------------------------------
 * Function Name: cq_sql_fetch_resultxml
 *          Desc: 取数据库查询结果数据，并写入xml路径中。
 *                执行此函数前，先调用my_query_select(sqlconn, sql, strlen(sql))。
 *                支持多笔查询，如传入/root/db 则分别写入/root/db1~dbn中
 *                最大查询数不能超过MaxRetRow定义值(在db.xml里配置)
 *         Input: path 传入的xml路径
 *        Return: 成功返回查询返回记录数 >= 0，-1失败
 *-----------------------------------------------------------------------*/
int cq_sql_fetch_resultxml(char *path, MYSQL* sqlConn);

/*-----------------------------------------------------------------------
 * Function Name: common_query_init
 *          Desc: 读取common_query.cfg初始化common_query环境
 *         Input: 
 *        Return: 成功返回 0，失败返回其它
 *-----------------------------------------------------------------------*/
int common_query_init();

/*-----------------------------------------------------------------------
 * Function Name: common_query_free
 *          Desc: 释放common_query环境资源
 *         Input: 
 *        Return: 成功返回 0，失败返回其它
 *-----------------------------------------------------------------------*/
int common_query_free();

#endif

