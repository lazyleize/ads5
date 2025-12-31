/**
 * FileName: common_query_pub.h
 * Author: Created by qiudelong 2014/01/20
 */
#ifndef _COMMON_QUERY_PUB_H_
#define _COMMON_QUERY_PUB_H_

#include "common_query.h"

static  int DBSQL_NUM = 0;
const int S_SETTYPE = sizeof(SETTYPE);
const int S_BEGIN = sizeof(BEGIN);
const int S_COMMIT = sizeof(COMMIT);
const int S_ROLLBACK = sizeof(ROLLBACK);

int    MaxTotalRow = 0;//最大检索行数
int    MaxRetRow = 0; //最大返回行数

//模板链表头节点
//ReqCmdNode *HeadReqCmdNode = NULL;

STReqCmd* ReqCmdList[MAX_REQCMD];


//库表节点信息列表
STDBInfo DBList[MAX_DB_CONN];
//int   DBCount = 0;
unsigned int iDbConnectTimeOut = 3;

//全局返回结果信息集
ST_PUB_ANS retsult_info;


//======================extern ==============
/*

extern static  int DBSQL_NUM;
extern const int S_SETTYPE;
extern const int S_BEGIN;
extern const int S_COMMIT;
extern const int S_ROLLBACK;

extern int    MaxTotalRow;//最大检索行数
extern int    MaxRetRow; //最大返回行数

//extern ReqCmdNode *HeadReqCmdNode;
extern STReqCmd* ReqCmdList[MAX_REQCMD];


//库表节点信息列表
extern STDBInfo DBList[MAX_DB_CONN];
//extern int   DBCount;
extern unsigned int iDbConnectTimeOut;

extern ST_PUB_ANS retsult_info;


*/

#endif


