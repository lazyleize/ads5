/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2011.2012.
 *--------------------------------------------------------------------
 *
 * File Name: xserror.c
 *      Desc: 提示/LOG处理
 *      Auth: 
 *      Modi: JiaYeHui
 *      Date: 20121018
 *
 *====================================================================*/
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <errno.h>

#include "adsstruct.h"
#include "db_stru.h"
#include "rsparameter.h"
#include "ipcdefine.h"
#include "errmsg.h"

extern int g_modu_type;
extern RSPARAMETER * x_param;
extern Exchange g_hostio;

struct X_LOG xlog;
static int logq=-1;

/*------------------------------------------------
 * Function Name: err_msg_ex
 *          Desc: 信息输出主入口
 *------------------------------------------------*/
int err_msg_ex(char *fmt, ...)
{
    va_list    ap;

    va_start(ap, fmt);
    err_doit_ex(fmt, ap);
    va_end(ap);

    return 0;
}

/*------------------------------------------------
 * Function Name: err_msg
 *          Desc: 信息输出主入口
 *------------------------------------------------*/
int err_msg(char *fmt, ...)
{
    va_list    ap;

    va_start(ap, fmt);
    err_doit(fmt, ap);
    va_end(ap);

    return 0;
}

/*------------------------------------------------
 * Function Name: err_doit
 *          Desc: 信息输出主处理
 *------------------------------------------------*/
int err_doit(char * fmt, va_list ap) 
{
    int    len;
    char    datetime[20];

    memset(&xlog,0,sizeof(xlog));

    memset(datetime, 0, sizeof(datetime));
    get_nowtime(datetime);
    sprintf(xlog.msg,"%s %d ",(datetime+11),getpid());
    len = strlen(xlog.msg);
    vsnprintf(xlog.msg + len, ERR_MAX_LEN - len, fmt, ap);

    xlog.modu=g_modu_type;
    xlog.debug='N';
    sprintf(xlog.name,"log.err");
    sprintf(xlog.cmd,"xerr_doit");
    xlog.len=strlen(xlog.msg);
    xlog.mtype = getpid(); /*---20111029---jiayehui----add----*/
    xwritelog(&xlog);
    return 0;
}

/*------------------------------------------------
 * Function Name: IsDebug
 *          Desc: 判断参数文件中输入项参数是否为开(1/YES)
 *------------------------------------------------*/
int IsDebug(char *id)
{
    int i;

    for(i=0;i<x_param->DEBUG_count;i++)
    {
        if(memcmp(id,x_param->DEBUG[i].ID,strlen(id)) == 0)
        {
            if((memcmp(x_param->DEBUG[i].VALUE,"1",1) == 0)
                ||(memcmp(x_param->DEBUG[i].VALUE,"YES",3)==0)
                ||(memcmp(x_param->DEBUG[i].VALUE,"yes",3)==0)
                ||(memcmp(x_param->DEBUG[i].VALUE,"Yes",3)==0))
                return 1;
            else
                return 0;
        }
    }
    return 0;
}

/*------------------------------------------------
 * Function Name: route_msg
 *          Desc: 与err_msg一样?
 *------------------------------------------------*/
int route_msg(char *fmt, ...)
{
    va_list    ap;

    switch (g_modu_type) {
    case MODU_ADSMEM :
        if(IsDebug("DEBUG_ADSMEM") == 0)    return 0;
        break;
    case MODU_COMQUERY :
        if(IsDebug("DEBUG_COMQUERY") == 0)  return 0;
        break; 
    case MODU_ADSMSVR :
        if(IsDebug("DEBUG_ADSMSVR") == 0)   return 0;
        break;
    case MODU_AUTHSVR :
        if(IsDebug("DEBUG_AUTHSVR") == 0)   return 0;
        break;
    case MODU_IDENTSVR:
        if(IsDebug("DEBUG_MODU_IDENTSVR") == 0)   return 0;
        break;
    case MODU_MIDSVR:
        if(IsDebug("DEBUG_MIDSVR") == 0)   return 0;
        break;
    }

    va_start(ap, fmt);
    err_doit(fmt, ap);
    va_end(ap);

    return 0;
}

/*------------------------------------------------
 * Function Name: route_msg_ex
 *          Desc: 与err_msg一样?
 *------------------------------------------------*/
int route_msg_ex(char *fmt, ...)
{
    va_list    ap;

    /*
    if(g_tcb.debug != 'Y')
        return 0;
    */
    va_start(ap, fmt);
    err_doit_ex(fmt, ap);
    va_end(ap);

    return 0;
}
/*------------------------------------------------
 * Function Name: err_doit_ex
 *          Desc: 信息输出主处理
 *------------------------------------------------*/
int err_doit_ex(char * fmt, va_list ap) 
{
    int    len;
    char   datetime[20];

    memset(&xlog,0,sizeof(xlog));

    memset(datetime, 0, sizeof(datetime));
    get_nowtime(datetime);
    sprintf(xlog.msg,"%s %d ",(datetime+11),getpid());
    len = strlen(xlog.msg);
    vsnprintf(xlog.msg + len, ERR_MAX_LEN - len, fmt, ap);

    xlog.modu=g_modu_type;
    xlog.debug='Y';
    sprintf(xlog.cmd,"xerr_doit");
    xlog.len=strlen(xlog.msg);
    sprintf(xlog.name,"%s%s",g_hostio.device,g_hostio.tx_code);

    xlog.mtype = getpid(); /*---20111029---jiayehui----add----*/
    xwritelog(&xlog);
    return 0;
}    

/*-----------------------------------------------------------------
 * Function Name: write_backup_log
 *        Desc: 当消息队列满时，写入备用日志文件
 *----------------------------------------------------------------*/
static int write_backup_log(struct X_LOG *tlog)
{
    FILE *fp = NULL;
    char date[10];
    char logdir[256];
    char filename[512];
    char *p_env;
    char datetime[20];
    int ret = -1;

    /* 获取日志目录 */
    if((p_env=(char *)getenv("WORKDIR"))==NULL)
    {
        return -1;
    }
    
    get_date(date);
    if(snprintf(logdir, sizeof(logdir), "%s/log/%s", p_env, date) >= (int)sizeof(logdir))
    {
        /* 路径过长 */
        return -1;
    }
    
    /* 确保目录存在，先创建父目录 */
    {
        char parent_dir[256];
        char *p;
        
        /* 创建父目录 $WORKDIR/log */
        if(snprintf(parent_dir, sizeof(parent_dir), "%s/log", p_env) >= (int)sizeof(parent_dir))
        {
            return -1;
        }
        
        if(access(parent_dir, W_OK|R_OK) < 0)
        {
            if(mkdir(parent_dir, 0755) != 0 && errno != EEXIST)
            {
                return -1;
            }
        }
        
        /* 创建日期目录 */
        if(access(logdir, W_OK|R_OK) < 0)
        {
            if(mkdir(logdir, 0755) != 0 && errno != EEXIST)
            {
                return -1;
            }
        }
    }
    
    /* 写入备用日志文件 */
    if(snprintf(filename, sizeof(filename), "%s/log.err.backup", logdir) >= (int)sizeof(filename))
    {
        /* 路径过长 */
        return -1;
    }
    
    if((fp = fopen(filename, "a+")) == NULL)
    {
        return -1;
    }
    
    get_nowtime(datetime);
    if(fprintf(fp, "[%s] MSGQ_FULL: %s\n", datetime, tlog->msg) < 0)
    {
        /* 写入失败 */
        goto cleanup;
    }
    
    if(fflush(fp) != 0)
    {
        /* 刷新失败 */
        goto cleanup;
    }
    
    ret = 0;

cleanup:
    if(fp != NULL)
    {
        fclose(fp);
    }
    
    return ret;
}

/*-----------------------------------------------------------------
 * Function Name: xwrite
 *        Desc: 向logservice输出，队列满时写入备用文件
 *----------------------------------------------------------------*/
int xwritelog(struct X_LOG * tlog)
{
    int rc;
    
    if(logq == -1)
    {
        if((logq=msgget((MSGKEY + LOGQ),IPC_CREAT|0666))<0)
        {
            fprintf(stderr,"[%s:%d] Init the LOG-MSGQ error!\n", __FILE__,__LINE__);
            return (-1);
        }
    }

    /*---20120524---JiaYeHui---upd---*/
    /*xsndmsg(logq,tlog,sizeof(struct X_LOG));*/
    rc = xsndmsg(logq,tlog,sizeof(struct X_LOG) - sizeof(tlog->msg) + tlog->len);
    
    /* 如果队列满，写入备用文件，不阻塞业务 */
    if(rc < 0)
    {
        int saved_errno = errno;
        if(saved_errno == EAGAIN)
        {
            /* 队列满，写入备用文件，不阻塞业务 */
            write_backup_log(tlog);
            /* 返回0表示已处理，不阻塞业务 */
            return 0;
        }
        /* 其他错误返回原错误码 */
        errno = saved_errno;
    }
    
    return rc;
}

/*-----------------------------------------------------------------
 * Function Name: TraceDump
 *          Desc: 十六进制跟踪输出处理
 *-----------------------------------------------------------------*/
int TraceDump(char * pBuf,   /*报文内容*/
        short sBufLen,       /*报文长度*/
        char * sHead,        /*提示内容*/
        char * sHead2,       /*提示内容*/
        char * sFileName,    /*调用源代码文件名*/
        int modline,         /*调用行位置*/
        char dDebug,         /*该设备的跟踪标志*/
        char * dName,        /*该设备的[类型+行号+设备号]*/
        char cHx)            /*是否十六进制输出 1是 其它否*/
{
    char    datetime[20];

    if(sBufLen < 0)
        return 0;
    if((IsDebug("DEBUG_TRACE") != 1) && ((dDebug != '1') || (dDebug != 'Y')))
        return 0;

    if(memcmp(pBuf+17,"080007000000",10) == 0)
        return 0;

    memset(&xlog,0,sizeof(xlog));

    if(cHx == '1') /*十六进制*/
    {
        sprintf(xlog.cmd,"xtrace %s",dName);
    }
    else   /*正常输出*/
    {
        sprintf(xlog.cmd,"ctrace %s",dName);
    }
    xlog.modu=g_modu_type;
    xlog.debug=dDebug;

    /*------------------------------
     *构造第一提示
     *------------------------------*/
    memset(datetime,0,sizeof(datetime));
    get_nowtime(datetime);
    switch(g_modu_type)
    {
    case MODU_COMQUERY :
        sprintf(xlog.name,"%s\nModule:   COMQUERY[%s:%d] [PID=%d] %s",
            datetime,sFileName,modline,getpid(),sHead);
        break;
    case MODU_ADSMSVR :
        sprintf(xlog.name,"%s\nModule:   ADSMSVR[%s:%d] [PID=%d] %s",
            datetime,sFileName,modline,getpid(),sHead);
        break;
    case MODU_ADSMEM :
        sprintf(xlog.name,"%s\nModule:   ADSMEM[%s:%d] [PID=%d] %s",
            datetime,sFileName,modline,getpid(),sHead);
        break;
    case MODU_AUTHSVR :
        sprintf(xlog.name,"%s\nModule:   AUTHSVR[%s:%d] [PID=%d] %s",
            datetime,sFileName,modline,getpid(),sHead);
        break;
    case MODU_IDENTSVR:
        sprintf(xlog.name,"%s\nModule:   IDENTSVR[%s:%d] [PID=%d] %s",
            datetime,sFileName,modline,getpid(),sHead);
        break;
    case MODU_MIDSVR:
        sprintf(xlog.name,"%s\nModule:   MIDSVR[%s:%d] [PID=%d] %s",
            datetime,sFileName,modline,getpid(),sHead);
        break;
    default:
        break;
    }

    strncpy(xlog.msg,sHead2,80);
    if(sBufLen > (TRACE_MAX_LEN-80))
    {
        sBufLen=TRACE_MAX_LEN-80;
    }
    memcpy(xlog.msg+80,pBuf,sBufLen);
    xlog.len=sBufLen+80;

    xlog.mtype = getpid(); /*---20111029---jiayehui----add----*/
    xwritelog(&xlog);
}

/*------------------------------------------------
 * Function Name: stat_msg
 *          Desc: 统计信息输出主处理
 *------------------------------------------------*/
int stat_msg(char * tx,int tx_len,char * t1,char * t2,char * t3,char * t4)
{
    if(memcmp(tx,"0800070000",10) == 0)
        return 0;

    memset(&xlog,0,sizeof(xlog));

    sprintf(xlog.cmd,"stat_msg");
    strncpy(xlog.msg,tx,tx_len);
    sprintf(xlog.msg+strlen(xlog.msg)," %s %s %s %s",t1,t2,t3,t4);
    xlog.len=strlen(xlog.msg);

    xlog.mtype = getpid(); /*---20111029---jiayehui----add----*/
    xwritelog(&xlog);
    return 0;
}

/*------------------------------------------------
 * Function Name: stat_msg_oth
 *          Desc: 统计信息输出主处理
 *------------------------------------------------*/
int stat_msg_oth(char * dname,char * tx,int tx_len,int seq,char * t1,char * t2,char * t3,char * t4,char * t5,char * t6)
{
    memset(&xlog,0,sizeof(xlog));

    sprintf(xlog.cmd,"stat_%s",dname);
    strncpy(xlog.msg,tx,tx_len);
    sprintf(xlog.msg+strlen(xlog.msg)," SEQ[%d] T1[%s] OTH1[%s] OTH2[%s] HX1[%s] HX2[%s] T2[%s]",seq,t1,t2,t3,t4,t5,t6);
    xlog.len=strlen(xlog.msg);

    xlog.mtype = getpid(); 
    xwritelog(&xlog);
    return 0;
}

/*------------------------------------------------
 * Function Name: stat_msg_oth_char
 *          Desc: 统计信息输出主处理
 *------------------------------------------------*/
int stat_msg_oth_char(char * dname,char * tx,int tx_len,char *seq,char * t1,char * t2,char * t3,char * t4,char * t5,char * t6)
{
    memset(&xlog,0,sizeof(xlog));

    sprintf(xlog.cmd,"stat_%s",dname);
    strncpy(xlog.msg,tx,tx_len);
    sprintf(xlog.msg+strlen(xlog.msg)," SEQ[%s] T1[%s] OTH1[%s] OTH2[%s] HX1[%s] HX2[%s] T2[%s]",seq,t1,t2,t3,t4,t5,t6);
    xlog.len=strlen(xlog.msg);

    xlog.mtype = getpid(); 
    xwritelog(&xlog);
    return 0;
}
