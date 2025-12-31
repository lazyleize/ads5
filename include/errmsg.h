#ifndef _errmsg_h
#define _errmsg_h

#define  ERR_MAX_LEN     1000
#define  LOG_FILE_SIZE   12000000
#define  TRACE_MAX_LEN   10240

struct X_LOG
{
        long mtype;
        char cmd[64];
        int  modu;
        char debug;
        char name[128];
        int  len;
        char msg[TRACE_MAX_LEN+1];   /*---20110928--jiayh--10240----2048--------*/
};

/*------------------------------------------------
 * Function Name: err_msg
 *          Desc: 信息输出主入口
 *------------------------------------------------*/
int err_msg(char *fmt, ...);

/*------------------------------------------------
 * Function Name: IsDebug
 *          Desc: 判断参数文件中输入项参数是否为开(1/YES)
 *------------------------------------------------*/
int IsDebug(char *id);

/*------------------------------------------------
 * Function Name: route_msg
 *          Desc: 与err_msg一样
 *------------------------------------------------*/
int route_msg(char *fmt, ...);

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
        char cHx);           /*是否十六进制输出 1是 其它否*/

/*------------------------------------------------
 * Function Name: stat_msg
 *          Desc: 统计信息输出主处理
 *------------------------------------------------*/
int stat_msg(char * tx,int tx_len,char * t1,char * t2,char * t3,char * t4);

/*------------------------------------------------
 * Function Name: stat_msg_oth
 *          Desc: 统计信息输出主处理
 *------------------------------------------------*/
int stat_msg_oth(char * dname,char * tx,int tx_len,int seq,char * t1,char * t2,char * t3,char * t4,char * t5,char * t6);

/*------------------------------------------------
 * Function Name: stat_msg_oth_char
 *          Desc: 统计信息输出主处理
 *------------------------------------------------*/
int stat_msg_oth_char(char * dname,char * tx,int tx_len,char * seq,char * t1,char * t2,char * t3,char * t4,char * t5,char * t6);

/*-------------------------------------------------------------------------
 * Function Name: xsndmsg
 *        Desc: 向MSGQ写，超时则先清空之再写
 *-------------------------------------------------------------------------*/
int xsndmsg(int msgqid,void * pbuffer,int msize);
#endif
