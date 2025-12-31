#include "dbini.h"

#define adsbool int
#define adsfalse 0
#define adstrue 1

/**
 * 全局变量声明
 */
char g_sqlhost[128];      // 登录主机IP
char g_sqluser[128];      // 登录ID
char g_sqlpasswd[128];    // 登录密码
MYSQL* g_sqlhandle;       // SQL操作句柄
int g_sqlintrans;         // 当前SQL是否处于事务中 0不处于 1处于
unsigned int g_sqlovertime; // 连接超时时长
unsigned int g_sqlport;     // 数据库端口
char g_charset[128];      //客户端字符集

int  adssql_connect();

/**
 * Description: 构造函数
 * Input:         host         数据库主机IP地址
 *                   user         数据库用户ID
 *                   passwd     数据库用户密码
 *                   iOverTime 连接超时时长
 */
int  open_database(const char* host, const char* user, const char* passwd, int iOverTime, int iPort)
{
    g_sqlhandle = NULL;
    g_sqlintrans = 0;

    strncpy(g_sqlhost,host,sizeof(g_sqlhost)-1);
    strncpy(g_sqluser,user,sizeof(g_sqluser)-1);
    strncpy(g_sqlpasswd,passwd,sizeof(g_sqlpasswd)-1);
    strncpy(g_charset,"utf8",sizeof(g_charset)-1);
    g_sqlovertime=iOverTime;
    g_sqlport=iPort;

    CHECK(adssql_connect());
    
    return 0;
}
/**
 * Description: 连接数据库
 * Return:       出错抛出异常
 */
int adssql_connect()
{
    // 初始化连接句柄
    if (g_sqlhandle == NULL)
    {
        g_sqlhandle = (MYSQL *) malloc(sizeof(MYSQL));
        g_sqlintrans = 0;
    }

    // 初始化
    mysql_init(g_sqlhandle);

    // 初始化失败
    if (g_sqlhandle == NULL)
    {
        //adserreg( E_DB_INITIAL, __FILE__, __LINE__, "Failed to allocate mysql handle in mysql_init" );
        err_msg("[%s:%d] [%s][%s]",_FL_,E_DB_INITIAL,"mysql_init初始化句柄失败");
        return -1;
    }

    // 设置超时选项
    mysql_options(g_sqlhandle, MYSQL_OPT_CONNECT_TIMEOUT, (char *) &g_sqlovertime); // 超时时长

    // 建立连接
    if (!mysql_real_connect(g_sqlhandle, g_sqlhost, g_sqluser,g_sqlpasswd, NULL, g_sqlport, NULL, 0))
    {
        close_database();
        err_msg("[%s:%d] [%s][%s] [%s] [%s][%s][%s][%d]",_FL_,E_DB_CONNECT,
                 "mysql_real_connect连接数据库失败",mysql_error(g_sqlhandle),
                 g_sqlhost, g_sqluser,g_sqlpasswd, g_sqlport);
        return -1;
    }

    // 设置字符集为 utf8
    if (mysql_set_character_set(g_sqlhandle, g_charset) != 0)
    {
        close_database();
        err_msg("[%s:%d] [%s][%s] [%s] [%s][%s][%s][%d]",_FL_,E_DB_CONNECT,
            "设置字符集为 [%s] 失败",mysql_error(g_sqlhandle),
            g_sqlhost, g_sqluser,g_sqlpasswd, g_sqlport,g_charset);
        return -1;
    }

    return 0;
}

/**
 * Description: 关闭数据库
 */
void close_database()
{
    if (g_sqlhandle)
    {
        mysql_close(g_sqlhandle);
        free(g_sqlhandle);
        g_sqlhandle = NULL;
        g_sqlintrans = 0;
    }
}

/**
 * Description: 检测数据库状态
 * Input:         mysql     SQL操作句柄
 */
int Ping()
{
    if(mysql_ping(g_sqlhandle) == 0)
       return 1;
    else
       return 0;
}

/**
 * Description: 执行SELECT类型的SQL语句
 * Input:         query     SQL语句
 *                   length     SQL语句的长度
 * Return:       失败抛出异常
 */
int adssql_query(const char *query, unsigned int length)
{
    struct timeval start, end;
    int iCount = 0, iRet = 0;
    adsbool bSuc = adsfalse;

    // 若处于断连状态，则进行重连
    if (!g_sqlhandle)
    {
        printf("reconnect db...");
        err_msg("[%s:%d] [%s]",_FL_,"重新连接数据库");
        CHECK(adssql_connect());
    }

    // 获取调用起始时间
    gettimeofday(&start, NULL);
    do
    {
        // 执行查询
        iRet = mysql_real_query(g_sqlhandle, query, length);
        if (0 != iRet)
        {
            iCount++;

            err_msg("[%s:%d] sql[%s] mysql_real_query:wrong[%s]",_FL_,query,mysql_error(g_sqlhandle));

            // 判断是否为数据库断连或者特定的错误
            switch (mysql_errno(g_sqlhandle))
            {
            case CR_SERVER_LOST:
            case CR_SERVER_GONE_ERROR:
                close_database();
                if (iCount < 2)
                {
                    err_msg("[%s:%d] 重连数据库",_FL_);
                    CHECK(adssql_connect());
                }
                else
                {
                    //throw CException(ERR_DB_LOST, strError.c_str(), __FILE__, __LINE__);
                    err_msg("[%s:%d] 连接数据库2次失败",_FL_);
                    return -1;
                }

                break;
            case ER_DUP_KEY:
            case ER_DUP_ENTRY:
            case ER_DUP_UNIQUE:
                // 关键字或者索引等冲突
                //throw CException(ERR_DB_UNKNOW, strError.c_str(), __FILE__, __LINE__);
                err_msg("[%s:%d] 关键字冲突  错误码[%d] 错误原因[%s]",_FL_,mysql_errno(g_sqlhandle),mysql_error(g_sqlhandle));
                return -1;
                break;
            default:
                //throw CException(ERR_DB_UNKNOW, strError.c_str(), __FILE__, __LINE__);
                err_msg("[%s:%d] 其它错误  错误码[%d] 错误原因[%s]",_FL_,mysql_errno(g_sqlhandle),mysql_error(g_sqlhandle));
                return -1;
                break;
            }

        }
        else
        {
            bSuc = adstrue;
        }

    } while ((bSuc==0) && (iCount < 2));

    // 获取调用结束时间
    gettimeofday(&end, NULL);
    
    // 记录日志
    err_msg("[%s:%d] sql[%s|3306|%dms|%d][%s]", _FL_, g_sqlhost, \
             (end.tv_sec - start.tv_sec) * 1000 + (end.tv_usec - start.tv_usec) / 1000, iRet, query);

    return 0;
}

/**
 * Description: 执行事务开始语句
 * Return:       失败抛出异常
 */
int begin_trans() 
{
    CHECK(adssql_query("BEGIN", sizeof("BEGIN")));

    g_sqlintrans = 1;
    return 0;
}

/**
 * Description: 执行事务提交
 * Return:       失败抛出异常
 */
int commit_trans()
{
    CHECK(adssql_query("COMMIT", sizeof("COMMIT")));

    g_sqlintrans = 0;
    return 0;
}

/**
 * Description: 执行事务回滚
 * Return:      失败抛出异常
 */
int rollback_trans()
{
    CHECK(adssql_query("ROLLBACK", sizeof("ROLLBACK")));

    g_sqlintrans = 0;
    return 0;
}

int Sdb1(int s)
{
    if (s < 1000)
        return -1;

    char buf[8], sz[16];
    bzero(buf, 8);
    bzero(sz, 16);

    sprintf(sz, "%d", s);
    memcpy(buf, sz + strlen(sz) - 2, 2);
    return atoi(buf);
}

int Sdb2(const char *s)
{
    if (s == NULL)
        return -1;

    char buf[8];
    bzero(buf, 8);
    //sprintf(buf, "%s", s[strlen(s)-2]);
    memcpy(buf, s + strlen(s) - 2, 2);
    return atoi(buf);
}

int Stb2(const char *s)
{
    if (s == NULL)
        return -1;

    char buf[8];
    bzero(buf, 8);
    memcpy(buf, s + strlen(s) - 3, 1);
    return atoi(buf);
}

int Stb1(int s)
{
    if (s < 1000)
        return -1;

    char buf[8], sz[16];
    bzero(buf, 8);
    bzero(sz, 16);

    sprintf(sz, "%d", s);
    memcpy(buf, sz + strlen(sz) - 3, 1);
    return atoi(buf);
}

/**
 * Description: 获取SQL影响的行数
 * Return:      失败抛出异常
 */
unsigned long adssql_affected_rows()
{
    my_ulonglong rownum = mysql_affected_rows(g_sqlhandle);
    if (rownum == (my_ulonglong) -1)
    {
        err_msg("[%s:%d] [%s][%s]",_FL_,E_DB_AFFECT_ROW,mysql_error(g_sqlhandle));
        return -1;
    }

    return rownum;
}

/**
 * Description: 取结果集
 * Return:      失败抛出异常
 */
MYSQL_RES* adssql_fetch_result()
{
    MYSQL_RES* pRes = mysql_store_result(g_sqlhandle);
    if (pRes == NULL)
    {
        err_msg("[%s:%d] [%s][%s]",_FL_,E_DB_NULL_RESULT,"Fetch result for non-select statement");
        return NULL;
    }

    return pRes;
}

/**
 * Description: 取结果集
 * Return:      失败抛出异常
 */
MYSQL_RES* adssql_use_result() 
{
    MYSQL_RES* pRes = mysql_use_result(g_sqlhandle);
    if (pRes == NULL)
    {
        err_msg("[%s:%d] [%s][%s]",_FL_,E_DB_NULL_RESULT,"Fetch result for non-select statement");
        return NULL;
    }

    return pRes;
}

void adssql_escape_string(const char *buff,char *szTmp)
{
    memset(szTmp, 0, sizeof(szTmp));
    mysql_escape_string(szTmp, buff, strlen(buff));
}

// 结果集为0，返回1，其他情况返回0
/*
int adssql_fetch_resultMap(SqlResultSet & objMap)
{
    // 清空以前map
    objMap.clear();

    //char szFiledValue[MAX_FILED_LENGTH] = {0};
    int iNumberFields;

    unsigned long *lengths;
    MYSQL_ROW row;
    MYSQL_FIELD * pField;

    MYSQL_RES* pRes = mysql_store_result(g_sqlhandle);
    if (pRes == NULL)
    {
        throw CException(ERR_DB_NULL_RESULT,
                "Fetch result for non-select statement");
    }
    try
    {
        int iRetNum = mysql_num_rows(pRes);

        if (iRetNum == 0)
        {
            mysql_free_result(pRes);
            return ERR_DB_SQL_NOVALUE;
        }
        if (iRetNum != 1)
        {
            stringstream ssErrMsg;
            ssErrMsg << "mysql_num_rows is: " << iRetNum;
            throw CException(ERR_DB_MULTI_ROW, ssErrMsg.str());
        }

        lengths = mysql_fetch_lengths(pRes);
        iNumberFields = mysql_num_fields(pRes);
        row = mysql_fetch_row(pRes);
        pField = mysql_fetch_fields(pRes);

        //DEBUG_LOG("iNumberFields : %d", iNumberFields);

        for (int i = 0; i < iNumberFields; i++)
        {
            //gPtrAppLog->debug("[adssql_fetch_resultMap]i: %d,field: %s,   value: %s ", i, pField[i].name, adssql_valistr(row[i]));
            objMap[pField[i].name] = adssql_valistr(row[i]);
        }
    } catch (...)
    {
        mysql_free_result(pRes);
        throw;
    }

    mysql_free_result(pRes);

    return 0;
}
*/

char * adssql_valistr(char *str)
{
    if (str == NULL)
        return NSTR;
    else
        return str;
}

/*-----------------------------------------------------------------------
 * Function Name: get_hash_num
 *          Desc: 根据传入字符串,进行MD5计算,并取后3位值。
 *         Input: 
 *            szStr: 传入字符串
 *        Return: 返回小于1000的整数。
 *-----------------------------------------------------------------------*/
int get_hash_num(char *szStr)
{
    char szRes[8] ;
    int iHashTmp = 0;
    unsigned char resultstr[32]; 

    ads_md5string(szStr, strlen(szStr), resultstr);
    sprintf(szRes, "%02x02x", resultstr[15],resultstr[16]);
    szRes[4] = '\0';

    iHashTmp = szRes[1] % 10 * 100 + szRes[2] % 10 * 10 + szRes[3] % 10;
    err_msg("[%s:%d]the hash int is %d",__FILE__,__LINE__,iHashTmp);
    return iHashTmp;
}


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
int get_digit_dbtable_name(char*  sDbName, char*  sTableName, char*  sKey,char *sDbinfo)
{
    char szName[256];
    char sTmpKey[256];
    int  iTmpKey;
    int  ilen;

    if (!sKey || !sDbName || !sTableName || !ads_isnum(sKey))
    {
        err_msg("[%s:%d]err input! pls check them!",__FILE__,__LINE__);
        return (-1);
    }
    
    /*在不为空且为纯数字的情况下，可以直接转为int*/
    ilen=strlen(sKey);
    if(ilen > 3)
    {
        memcpy(sTmpKey,sKey+ilen-3,3); 
        sTmpKey[4]=0x00;
        iTmpKey = atoi(sTmpKey); 
    }
    else
    {
        iTmpKey = atoi(sKey); 
    }
    memset(szName,0x00,sizeof(szName));
    snprintf(szName, 256, "%s_%02d.%s_%d" , sDbName,
             iTmpKey % 100, sTableName, iTmpKey / 100);
    strcpy(sDbinfo,szName);
    err_msg("[%s:%d]DBINFO:%s",__FILE__,__LINE__,sDbinfo);

    return 0;
}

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
int get_hash_dbtable_name(char*  sDbName, char*  sTableName, char*  sKey,char *sDbinfo)
{
    char sTmpKey[256];
    int iTmpKey;
    char szName[256];

    if (!sKey || !sDbName || !sTableName || !ads_isnumchar(sKey))
    {
        err_msg("[%s:%d]err input! pls check them!",__FILE__,__LINE__);
        return (-1);
    }
    memset(sTmpKey,0x00,sizeof(sTmpKey));
    strcpy(sTmpKey,sKey);
    ads_toupper(sTmpKey);
    iTmpKey = get_hash_num(sTmpKey) ;
    snprintf(szName, 256, "%s_%02d.%s_%d",
             sDbName, iTmpKey % 100, sTableName, iTmpKey / 100);

    strcpy(sDbinfo,szName);
    err_msg("[%s:%d]DBINFO:%s",__FILE__,__LINE__,sDbinfo);

    return 0;
}

