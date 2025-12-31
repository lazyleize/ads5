/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2011,2012.
 *--------------------------------------------------------------------
 *
 * File Name: fn_pub.c
 *      Desc: 提供公共函数
 *      Auth: JiaYeHui
 *    Date: 2013-07-22
 *====================================================================*/
#include "ads_head.h"
#include "fn_all.h"

char    g_adsno_server_ip[17];
int     g_adsno_server_port;
int     g_adsno_server_timeout;

char    g_ads_sms_ip[17];
int     g_ads_sms_port;
int     g_ads_sms_timeout;

char    g_ads_mem_ip[17];
int     g_ads_mem_port;
int     g_ads_mem_timeout;

int     g_kms_soket;

/*-----------------------------------------------
 * Function Name: empty
 *        Desc: 第0号函数
 *          空处理
 *-----------------------------------------------*/
short empty()
{
    /*err_msg("[%s:%d] goto empty =====请查看fn_struct.c配置是否正确==== ", __FILE__,__LINE__);*/
    //err_msg("[%s:%d] goto empty ====== ", __FILE__,__LINE__);
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: IsRighRpCode
 *          Desc: 判断结果是否成功
 *-----------------------------------------------------------------------*/
int IsRightRpCode(char result)
{
    if(result=='Y'||result=='y')
        return 1;
    else
        return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: ads_get_seq_sem 此流水号不用了，用于共享内存取的
 *          Desc: 生成流水号
 *-----------------------------------------------------------------------*/
int ads_get_seq_sem( int id, int step )
{
    int shmid;
    int semid;
    X_MEM * shmptr;
    int i;
    int new_seq;

    shmid=shmget((SHMKEY + DB_SHM),0,0666);
    if(shmid < 0)
    {
        err_msg("[%s:%d] Can't get the DB_SHM[%d].", __FILE__,__LINE__,errno);
        return -1;
    }
    if((shmptr=(X_MEM *) shmat(shmid,(void *)0,0)) == NULL)
    {
        err_msg("[%s:%d] Can't attach the DB_SHM[%d].", __FILE__,__LINE__,errno);
        return -2;
    }

    i=shmptr->t_seq;
    if(id > i)
    {
        err_msg("[%s:%d] Can't get the SEQ_NO[%d].", __FILE__,__LINE__,id);
        shmdt(shmptr);
        return -3;
    }

    semid=semget((SEMKEY + SEQ_SEM),0,0);
    if(semid < 0)
    {
        err_msg("[%s:%d] Can't get the SEQ_SEM[%d].", __FILE__,__LINE__,errno);
        shmdt(shmptr);
        return -4;
    }

    if(ads_P(semid) != 0)
    {
        ads_V(semid);
        shmdt(shmptr);
        err_msg("[%s:%d] DCL SEM error",__FILE__,__LINE__);
        return (-5);
    }

    new_seq= shmptr->x_adsp_seq[id].seq_no + step;
    if(new_seq > shmptr->x_adsp_seq[id].seq_max)
    {
        new_seq = shmptr->x_adsp_seq[id].seq_min;
    }
    shmptr->x_adsp_seq[id].seq_no = new_seq;

    ads_V(semid);
    shmdt(shmptr);

    if(new_seq%200 == 0)
    {
        g_adsp_seq.id = id;
        g_adsp_seq.seq_no = new_seq + 200;
        //update_rec("T_ADSP_SEQ",&g_adsp_seq);
    }

    return(new_seq);
}

/*-----------------------------------------------------------------------
 * Function Name: adssql_fetch_resultxml
 *          Desc: 取数据库查询结果数据，并写入xml路径中。
 *                执行此函数前，先调用adssql_query(sql, strlen(sql))。
 *                只能用于单笔查询写入XML,查出多笔结果返回错误
 *         Input: path 传入的xml路径
 *        Return: -1失败  成功返回笔数
 *-----------------------------------------------------------------------*/
int adssql_fetch_resultxml(char *path)
{
    int iNumberFields;
    int sql_num;
    int i;
    unsigned long *lengths;
    char xmlpath[256];

    MYSQL_RES* pRes;
    MYSQL_ROW sql_row;
    MYSQL_FIELD * pField;

    if( path[0] != '/' )
    {
        err_msg("[%s:%d] [%s] ", __FILE__,__LINE__,"输入path参数不对");
        return(-1);
    }

    pRes = mysql_store_result(g_sqlhandle);
    if (pRes == NULL)
    {
        err_msg("[%s:%d] %s",__FILE__,__LINE__,"查询结果没数据");
        return(-1);
    }
    sql_num = mysql_num_rows(pRes);

    if (sql_num == 0)
    {
        mysql_free_result(pRes);
        err_msg("[%s:%d] 取查询结果行数为[%d]",__FILE__,__LINE__,sql_num);
        return(sql_num);
    }
    if (sql_num != 1)
    {
        mysql_free_result(pRes);
        err_msg("[%s:%d] 取查询结果行数非1[%d]",__FILE__,__LINE__,sql_num);
        return(-1);
    }

    lengths = mysql_fetch_lengths(pRes);
    iNumberFields = mysql_num_fields(pRes);
    sql_row = mysql_fetch_row(pRes);
    
    pField = mysql_fetch_fields(pRes);
    
    for (i = 0; i < iNumberFields; i++)
    {
        memset(xmlpath,0x00,sizeof(xmlpath));
        snprintf(xmlpath,sizeof(xmlpath),"%s/%s",path,pField[i].name);
        if(adsxml_SetElement(g_xmlhandle,xmlpath,adssql_valistr(sql_row[i])) == -1)
        {
            mysql_free_result(pRes);
            err_msg("[%s:%d] 设置xml数据失败[%s][%s]",__FILE__,__LINE__,xmlpath,adssql_valistr(sql_row[i]));
            return(-1);
        }
    }
    
    mysql_free_result(pRes);
    
    return(sql_num);
}

/*-----------------------------------------------------------------------
 * Function Name: adssql_fetch_resultxml_mul
 *          Desc: 取数据库查询结果数据，并写入xml路径中。
 *                执行此函数前，先调用adssql_query(sql, strlen(sql))。
 *                支持多笔查询，如传入/root/db 则分别写入/root/db1~dbn中
 *                最大查询数不能超过MAX_MUL_ROWS定义值
 *         Input: path 传入的xml路径
 *        Return: 返回0成功，-1失败
 *-----------------------------------------------------------------------*/
int adssql_fetch_resultxml_mul(char *path)
{
    int iNumberFields;
    int sql_num;
    int i,j;
    unsigned long *lengths;
    char xmlpath[512];
    char retpath[512];
    char tmpbuf[20];
	int  ilen = 0;

    MYSQL_RES* pRes;
    MYSQL_ROW sql_row;
    MYSQL_FIELD * pField;

    if( path[0] != '/' )
    {
        err_msg("[%s:%d] [%s] ", __FILE__,__LINE__,"输入path参数不对");
        return(-1);
    }

    pRes = mysql_store_result(g_sqlhandle);
    if (pRes == NULL)
    {
        err_msg("[%s:%d] %s",__FILE__,__LINE__,"查询结果没数据");
        return(-1);
    }
    sql_num = mysql_num_rows(pRes);

    if (sql_num == 0)
    {
        mysql_free_result(pRes);
        err_msg("[%s:%d] 取查询结果行数为[%d]",__FILE__,__LINE__,sql_num);
        return(sql_num);
    }
    if (sql_num > MAX_MUL_ROWS)
    {
        mysql_free_result(pRes);
        err_msg("[%s:%d] 取查询结果行数[%d]大于最大数[%d]",__FILE__,__LINE__,sql_num,MAX_MUL_ROWS);
        return(-1);
    }

    sprintf(tmpbuf,"%d",sql_num);
	memset(retpath,'\0',sizeof(retpath));
	snprintf(xmlpath,sizeof(xmlpath),"%s",strstr(path,"/record"));
	ilen = strlen(path) - strlen(xmlpath);
	memcpy(retpath,path,ilen);
    snprintf(xmlpath,sizeof(xmlpath),"%s/ret_num",retpath);
    adsxml_SetElement(g_xmlhandle,xmlpath,tmpbuf);

    lengths = mysql_fetch_lengths(pRes);
    iNumberFields = mysql_num_fields(pRes);
    pField = mysql_fetch_fields(pRes);

    j=0;
    while(sql_row = mysql_fetch_row(pRes))
    {
        ++j;
        for (i = 0; i < iNumberFields; i++)
        {
            memset(xmlpath,0x00,sizeof(xmlpath));

            snprintf(xmlpath,sizeof(xmlpath),"%s|%d/%s",path,j,pField[i].name);
            if(adsxml_SetElement(g_xmlhandle,xmlpath,adssql_valistr(sql_row[i])) == -1)
            {
                mysql_free_result(pRes);
                err_msg("[%s:%d] 设置xml数据失败[%s][%s]",__FILE__,__LINE__,xmlpath,adssql_valistr(sql_row[i]));
                return(-1);
            }
        }
    }

    mysql_free_result(pRes);

    return(sql_num);
}

/*-----------------------------------------------------------------------
 * Function Name: adssql_fetch_resultxml_delF
 *          Desc: 取数据库查询结果数据，并写入xml路径中。
 *                执行此函数前，先调用adssql_query(sql, strlen(sql))。
 *                只能用于单笔查询写入XML,查出多笔结果返回错误
 *         Input: path 传入的xml路径
 *        Return: -1失败  成功返回笔数
 *            注: 此函数与adssql_fetch_resultxml相同用法，只是返回时去掉字段首F
 *-----------------------------------------------------------------------*/
int adssql_fetch_resultxml_delF(char *path)
{
    int iNumberFields;
    int sql_num;
    int i;
    unsigned long *lengths;
    char xmlpath[256];
    char fieldname[64];
    int  ilen;

    MYSQL_RES* pRes;
    MYSQL_ROW sql_row;
    MYSQL_FIELD * pField;

    if( path[0] != '/' )
    {
        err_msg("[%s:%d] [%s] ", __FILE__,__LINE__,"输入path参数不对");
        return(-1);
    }

    pRes = mysql_store_result(g_sqlhandle);
    if (pRes == NULL)
    {
        err_msg("[%s:%d] %s",__FILE__,__LINE__,"查询结果没数据");
        return(-1);
    }
    sql_num = mysql_num_rows(pRes);

    if (sql_num == 0)
    {
        mysql_free_result(pRes);
        err_msg("[%s:%d] 取查询结果行数为[%d]",__FILE__,__LINE__,sql_num);
        return(sql_num);
    }
    if (sql_num != 1)
    {
        mysql_free_result(pRes);
        err_msg("[%s:%d] 取查询结果行数非1[%d]",__FILE__,__LINE__,sql_num);
        return(-1);
    }

    lengths = mysql_fetch_lengths(pRes);
    iNumberFields = mysql_num_fields(pRes);
    sql_row = mysql_fetch_row(pRes);
    
    pField = mysql_fetch_fields(pRes);
    
    for (i = 0; i < iNumberFields; i++)
    {
        memset(xmlpath,0x00,sizeof(xmlpath));
        /*snprintf(xmlpath,sizeof(xmlpath),"%s/%s",path,pField[i].name);*/
        /*去掉字段名首F*/
        memset(fieldname,0x00,sizeof(fieldname));
        ilen=strlen(pField[i].name);
        if(ilen > 63)
        {
            mysql_free_result(pRes);
            err_msg("[%s:%d] 字段名[%s]长度大于64,超限",__FILE__,__LINE__,pField[i].name);
            return(-1);
        }
        if(pField[i].name[0]='F')
        {
            memcpy(fieldname,(pField[i].name)+1,ilen-1);
        }
        snprintf(xmlpath,sizeof(xmlpath),"%s/%s",path,fieldname);
        if(adsxml_SetElement(g_xmlhandle,xmlpath,adssql_valistr(sql_row[i])) == -1)
        {
            mysql_free_result(pRes);
            err_msg("[%s:%d] 设置xml数据失败[%s][%s]",__FILE__,__LINE__,xmlpath,adssql_valistr(sql_row[i]));
            return(-1);
        }
    }
    
    mysql_free_result(pRes);
    
    return(sql_num);
}

/*-----------------------------------------------------------------------
 * Function Name: adssql_fetch_resultxml_mul_delF
 *          Desc: 取数据库查询结果数据，并写入xml路径中。
 *                执行此函数前，先调用adssql_query(sql, strlen(sql))。
 *                支持多笔查询，如传入/root/db 则分别写入/root/db1~dbn中
 *                最大查询数不能超过MAX_MUL_ROWS定义值
 *         Input: path 传入的xml路径
 *        Return: 返回0成功，-1失败
 *            注: 此函数与adssql_fetch_resultxml_mul相同用法，只是返回时去掉字段首F
 *-----------------------------------------------------------------------*/
int adssql_fetch_resultxml_mul_delF(char *path)
{
    int iNumberFields;
    int sql_num;
    int i,j;
    unsigned long *lengths;
    char xmlpath[512];
    char tmpbuf[20];
    char fieldname[64];
    int  ilen = 0;
    char retpath[512];

    MYSQL_RES* pRes;
    MYSQL_ROW sql_row;
    MYSQL_FIELD * pField;

    if( path[0] != '/' )
    {
        err_msg("[%s:%d] [%s] ", __FILE__,__LINE__,"输入path参数不对");
        return(-1);
    }

    pRes = mysql_store_result(g_sqlhandle);
    if (pRes == NULL)
    {
        err_msg("[%s:%d] %s",__FILE__,__LINE__,"查询结果没数据");
        return(-1);
    }
    sql_num = mysql_num_rows(pRes);

    if (sql_num == 0)
    {
        mysql_free_result(pRes);
        err_msg("[%s:%d] 取查询结果行数为[%d]",__FILE__,__LINE__,sql_num);
        return(sql_num);
    }
    if (sql_num > MAX_MUL_ROWS)
    {
        mysql_free_result(pRes);
        err_msg("[%s:%d] 取查询结果行数[%d]大于最大数[%d]",__FILE__,__LINE__,sql_num,MAX_MUL_ROWS);
        return(-1);
    }

    sprintf(tmpbuf,"%d",sql_num);
	memset(retpath,'\0',sizeof(retpath));
    //snprintf(xmlpath,sizeof(xmlpath),"%s/ret_num",path);
    snprintf(xmlpath,sizeof(xmlpath),"%s",strstr(path,"/record"));
    ilen = strlen(path) - strlen(xmlpath);
	memcpy(retpath,path,ilen);
    snprintf(xmlpath,sizeof(xmlpath),"%s/ret_num",retpath);
    adsxml_SetElement(g_xmlhandle,xmlpath,tmpbuf);

    lengths = mysql_fetch_lengths(pRes);
    iNumberFields = mysql_num_fields(pRes);
    pField = mysql_fetch_fields(pRes);

    j=0;
    while(sql_row = mysql_fetch_row(pRes))
    {
        ++j;
        for (i = 0; i < iNumberFields; i++)
        {
            memset(xmlpath,0x00,sizeof(xmlpath));

            /*snprintf(xmlpath,sizeof(xmlpath),"%s|%d/%s",path,j,pField[i].name);*/
            /*去掉字段名首F*/
            memset(fieldname,0x00,sizeof(fieldname));
            ilen=strlen(pField[i].name);
            if(ilen > 63)
            {
                mysql_free_result(pRes);
                err_msg("[%s:%d] 字段名[%s]长度大于64,超限",__FILE__,__LINE__,pField[i].name);
                return(-1);
            }
            if(pField[i].name[0]='F')
            {
                memcpy(fieldname,(pField[i].name)+1,ilen-1);
            }
            snprintf(xmlpath,sizeof(xmlpath),"%s|%d/%s",path,j,fieldname);

            if(adsxml_SetElement(g_xmlhandle,xmlpath,adssql_valistr(sql_row[i])) == -1)
            {
                mysql_free_result(pRes);
                err_msg("[%s:%d] 设置xml数据失败[%s][%s]",__FILE__,__LINE__,xmlpath,adssql_valistr(sql_row[i]));
                return(-1);
            }
        }
    }

    mysql_free_result(pRes);

    return(sql_num);
}

/*-----------------------------------------------------------------------
 * Function Name: ads_socket_get_lsh
 *          Desc: 生成流水号
 *       Input: ip,port,timeout, id流水号ID[1~100]，step流水号间隔[1~10000]
 *      Output: lsh,返回8位流水号，前补0
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int ads_socket_get_lsh(char *ip,int port,int timeout,const int id,const int step,char *lsh)
{
    int   sd;
    char  sendbuf[30];
    char  recvbuf[30];
    int   ilen;

    /* 连接adsno_server */
    if(ads_xconnect(ip,port,&sd) < 0)
    {
        err_msg("[%s:%d] Can't connect to[%s:%d]",__FILE__,__LINE__,ip,port);
        return -1;
    }

    sprintf(sendbuf,"%04d%06d",id,step);
    /* 发送adsno_server */
    if(send(sd,sendbuf,10,0) < 10)
    {
        err_msg("[%s:%d] Send to ADSNO_SERVER error[%d]!",__FILE__,__LINE__,errno);
        close(sd);
        return -1;
    }

    /* 接收adsno_server 4位错误码 + 8位流水号*/
    memset(recvbuf,0,sizeof(recvbuf));
    ilen=ads_xreadnum(sd, recvbuf, 12, timeout);
    if(ilen < 12)
    {
        err_msg("[%s:%d] Receive from ADSNO_SERVER error[%d]!",__FILE__,__LINE__,errno);
        return -1;
    }
    close(sd);

    /* 解析流水号 */
    if(memcmp(recvbuf,"0000",4))
    {
        err_msg("[%s:%d] 流水号取值失败[%s]!",__FILE__,__LINE__,recvbuf);
        return -1;
    }

    memcpy(lsh,recvbuf+4,8);
    lsh[8]='\0';
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: ads_get_seq
 *          Desc: 生成流水号
 *-----------------------------------------------------------------------*/
int ads_get_seq(int id,int seq)
{
   char lsh[32];

   //生成流水号
   ads_socket_get_lsh(g_adsno_server_ip,g_adsno_server_port,g_adsno_server_timeout,id,seq,lsh);

   return atoi(lsh);
}


/*-----------------------------------------------------------------------
 * Function Name: ads_send_sms_socket
 *          Desc: 发送短信
 *         Input: ip,port,timeout, ID[0~19],手机号,手机验证码
 *        Return: 返回0成功，其它失败
 *          Auth: JiaYeHui
 *          Date: 2015-04-08
 *-----------------------------------------------------------------------*/
int ads_send_sms_socket(char *ip,int port,int timeout,const int id,const char *mobile,const char *verify_code)
{
    int   sd;
    char  sendbuf[30];
    char  recvbuf[30];
    int   ilen;

    /* 连接ads_sms */
    if(ads_xconnect(ip,port,&sd) < 0)
    {
        err_msg("[%s:%d] Can't connect to[%s:%d]",__FILE__,__LINE__,ip,port);
        return -1;
    }

    sprintf(sendbuf,"%02d%-20s%s",id,mobile,verify_code);
    /* 发送ads_sms */
    if(send(sd,sendbuf,28,0) < 10)
    {
        err_msg("[%s:%d] Send to ADS_SMS error[%d]!",__FILE__,__LINE__,errno);
        close(sd);
        return -1;
    }

    /* 接收ads_sms 4位错误码 */
    memset(recvbuf,0,sizeof(recvbuf));
    ilen=ads_xreadnum(sd, recvbuf, 4, timeout);
    if(ilen < 4)
    {
        err_msg("[%s:%d] Receive from ADS_SMS error[%d]!",__FILE__,__LINE__,errno);
        return -1;
    }
    close(sd);

    /* 解析结果 */
    if(memcmp(recvbuf,"0000",4))
    {
        err_msg("[%s:%d] 发送短信失败[%s]!",__FILE__,__LINE__,recvbuf);
        return -1;
    }

    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: ads_send_sms
 *          Desc: 发送短信
 *          Auth: liaobin
 *          Date: 2016-10-31
 *-----------------------------------------------------------------------*/
int ads_send_sms_msg(int id,char *mobile,char *sms_msg)
{
   int ret;

   //发送短信
   ret=ads_send_sms_msg_socket(g_ads_sms_ip,g_ads_sms_port,g_ads_sms_timeout,id,mobile,sms_msg);

   return ret;
}


/*-----------------------------------------------------------------------
 * Function Name: ads_send_sms_msg_socket
 *          Desc: 发送短信
 *         Input: ip,port,timeout, ID[0~19],手机号,手机验证码
 *        Return: 返回0成功，其它失败
 *          Auth: lioabin
 *          Date: 2016-10-31
 *-----------------------------------------------------------------------*/
int ads_send_sms_msg_socket(char *ip,int port,int timeout,const int id,const char *mobile,const char *sms_msg)
{
    int   sd;
    char  sendbuf[128];
    char  recvbuf[30];
    int   ilen;
    int   iSendlen;

    /* 连接ads_sms */
    if(ads_xconnect(ip,port,&sd) < 0)
    {
        err_msg("[%s:%d] Can't connect to[%s:%d]",__FILE__,__LINE__,ip,port);
        return -1;
    }

    iSendlen = sprintf(sendbuf,"%02d%-20s%s",id,mobile,sms_msg);
    /* 发送ads_sms */
    if(send(sd,sendbuf,iSendlen,0) < 10)
    {
        err_msg("[%s:%d] Send to ADS_SMS error[%d]!",__FILE__,__LINE__,errno);
        close(sd);
        return -1;
    }

    /* 接收ads_sms 4位错误码 */
    memset(recvbuf,0,sizeof(recvbuf));
    ilen=ads_xreadnum(sd, recvbuf, 4, timeout);
    if(ilen < 4)
    {
        err_msg("[%s:%d] Receive from ADS_SMS error[%d]!",__FILE__,__LINE__,errno);
        return -1;
    }
    close(sd);

    /* 解析结果 */
    if(memcmp(recvbuf,"0000",4))
    {
        err_msg("[%s:%d] 发送短信失败[%s]!",__FILE__,__LINE__,recvbuf);
        return -1;
    }

    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: ads_send_sms
 *          Desc: 发送短信
 *          Auth: JiaYeHui
 *          Date: 2015-04-08
 *-----------------------------------------------------------------------*/
int ads_send_sms(int id,char *mobile,char *verify_code)
{
   int ret;

   //发送短信
   ret=ads_send_sms_socket(g_ads_sms_ip,g_ads_sms_port,g_ads_sms_timeout,id,mobile,verify_code);

   ret=0; //test 用于测试

   return ret;
}


/************************************************************************
*  Subroutine: ads_des_idstr_see(option, id, source, sourcelen, dest)   *
*  Input:                                                               *
*    unsigned char *option : 选项("D":解密; "E":加密)                   *
*    unsigned char *id     : 支持(0-39)个选项加解密 0登录密码 1交易密码 *
*    unsigned char *source : 输入串                                     *
*    unsigned char *sourcelen : 输入串长度，字符不超过512,16进制<=1024  *
*    unsigned char *dest   : 输出串 大于输入串长度  ((sourcelen/8)+1)*8 *
*  Return:                                                              *
*    返回dest字符串长度  返回-1是错误                                   *    
*  Description:                                                         *
*    DES算法 内设40组密钥 对字符串加密解密                              *
*    (1)加密的时候，输入的是字符串明文，                                *
*           输出的是16进制的明文,输出长度=(((sourcelen/8)+1)*8)*2 ?    *
*    (2)解密的时候，输入的是16进制明文，                                *
*           输出的是字符串明文,输出长度约=sourcelen/2                   *
*    DES算法 内设40组密钥 对字符串加密解密                              *
*   Auth: JiaYeHui                                                      *
*   Date: 2015-04-09                                                    *
************************************************************************/
int ads_des_idstr_see(char *option,int id,char *instr,int instrlen,char *outstr)
{
    int ilen;
    char tmpstr[1025];

    memset(tmpstr,0x00,sizeof(tmpstr));
    if ((*option) == 'E')
    {
        if(instrlen > 512) 
            return -1;
        ilen=ads_des_idstr("E",id,instr,instrlen,outstr);
        ads_asctohex(outstr, ilen, tmpstr, sizeof(tmpstr));

        strcpy(outstr,tmpstr);
        ilen= strlen(outstr);
    }
    else
    {
        ilen=instrlen/2;
        if(ilen > 512) 
            return -1;

        ads_hextoasc(instr,tmpstr);
        ilen=ads_des_idstr("D",id,tmpstr,ilen,outstr);
    }
    return ilen;
}

/*****************************************************************************/
/* FUNC:   void ads_get_current_time (char *sCurrentTime);                   */
/* INPUT:  <none>                                                            */
/* OUTPUT: sCurrentTime   -- the string of current time                      */
/* RETURN: <none>                                                            */
/* DESC:   Get the system time with the format (YYYYMMDDhhmmss).             */
/*****************************************************************************/
void ads_get_current_time(char *sCurrentTime)
{  
   time_t current;
   struct tm *tmCurrentTime;
   
   tzset();
   time(&current);
   tmCurrentTime = localtime(&current);
   sprintf(sCurrentTime, "%4d%02d%02d%02d%02d%02d", 
           tmCurrentTime->tm_year + 1900, tmCurrentTime->tm_mon + 1, 
           tmCurrentTime->tm_mday, tmCurrentTime->tm_hour,
           tmCurrentTime->tm_min, tmCurrentTime->tm_sec);
}

/*****************************************************************************/
/* FUNC:   void ads_get_locate_time (char *sLocateTime);                    */
/* INPUT:  <none>                                                            */
/* OUTPUT: sLocateTime   -- the string of locate time                      */
/* RETURN: <none>                                                            */
/* DESC:   Get the system time with the format (YYYY-MM-DD hh:mm:ss).        */
/*****************************************************************************/
void ads_get_locate_time(char *sLocateTime)
{  
   time_t current;
   struct tm *tmCurrentTime;
   
   tzset();
   time(&current);
   tmCurrentTime = localtime(&current);
   sprintf(sLocateTime, "%4d-%02d-%02d %02d:%02d:%02d", 
           tmCurrentTime->tm_year + 1900, tmCurrentTime->tm_mon + 1, 
           tmCurrentTime->tm_mday, tmCurrentTime->tm_hour,
           tmCurrentTime->tm_min, tmCurrentTime->tm_sec);
}


int ads_fen_to_yan(char *sFen,char *dYuan)
{
    char result[20+1];
    int iLen = strlen(sFen);

    if(iLen > 20)
    {
       return -1;
    }

    memset(result,0x00,sizeof(result));
    if(iLen == 1)
    {
        sprintf(dYuan,"0.0%s",sFen);
    }
    if(iLen == 2)
    {
        sprintf(dYuan,"0.%s",sFen);
    }
    if(iLen > 2)
    {
        memcpy(result,sFen,iLen-2);
        sprintf(dYuan,"%s.%s",result,(sFen+iLen-2));
    }
    return 0;
}
