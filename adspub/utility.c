/*====================================================================
 * (C) Copyright 2015.2016.
 *--------------------------------------------------------------------
 *
 * File Name: utility.c
 *      Desc: 常用/公用功能模块
 *      Auth: 
 *      Modi: 雷泽
 *          1,修改注释
 *          2,修改提示/跟踪输出
 *
 *====================================================================*/
#include <stdio.h>
#include <stdarg.h>
#include <sys/types.h>
#include <sys/times.h>
#include <sys/timeb.h>
#include <time.h>
#include <ctype.h>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <signal.h>
#include <sys/errno.h>
#include <string.h>
#include <stdlib.h>
#include <sys/param.h>

#define XFILE    "UTILITY"
static  void  ( *func ) ();
void  catch_util(void);

/*------------------------------------------------------------------------
 *Function Name: isndigit
 *       Desc: 判断字符串是否为数字串
 *-----------------------------------------------------------------------*/
int isndigit(char *buf,int n)
{
    int i;

    if(n==0) return 0;

    for(i=0;i<n;i++)
        if(!isdigit(buf[i]))
            return 0;
    return 1;
}

/*------------------------------------------------------------------------
 *Function Name: isnxdigit
 *       Desc: 判断字符串是否为十六进制数字串
 *-----------------------------------------------------------------------*/
int isnxdigit(char *buf, int n)
{
    int i;
    for(i=0;i<n;i++)
        if(!isxdigit(buf[i]))
            return 0;

    return 1;
}

/*------------------------------------------------------------------------
 *Function Name: atod
 *       Desc: 把字符串按指定长度转成长整数
 *-----------------------------------------------------------------------*/
long atod(char *buff,int n)
{
    char tempbuf[15];
    memset(tempbuf,0,sizeof(tempbuf));
    memcpy(tempbuf,buff,n);
    return atol(tempbuf);
}

/*---------------------------------------------------------------------
 *Function Name : int turnitoa( long i,char *pStr,int iLen)
 *       Desc : 长整型转化为字符串,左补0
 *       Return:实际转换的长度
 *---------------------------------------------------------------------*/
int turnitoa(long i,char *pStr,int iLen)
{
    char buf[15];
    int len,j,off = 0;

    if (pStr == NULL) return 0;

    memset(pStr,'0',iLen);
    memset(buf,0,15);
    sprintf(buf, "%d", i);
    len=strlen(buf);
    off = iLen - len;
    if (off < 0) off = 0;

    j=len;
    if (iLen<len) j=iLen;

    memcpy(pStr+off,buf,j);
    if (len > iLen) return (len);
    return iLen;
}

/*---------------------------------------------------------------------
 *Function Name : int turnatoi
 *       Desc : 字符串转化为长整型
 *       Return:转换后的数值
 *---------------------------------------------------------------------*/
long turnatoi(char * pStr,int iLen)
{
    char rgBuf[20];
    int   i;

    if(pStr == NULL) return 0L;

    memset(rgBuf,0,20);
    for(i=0;i < iLen; i++)
    {
        if(!(isdigit(pStr[i])))
            pStr = pStr + 1;
    }
    strncpy(rgBuf,pStr,iLen);
    return(atol(rgBuf));
}

/*------------------------------------------------------------------------
 *Function Name: flushstdout
 *       Desc: 清空流
 *-----------------------------------------------------------------------*/
flushstdout()
{
    fflush(stdout);
    fflush(stderr);
}

/*------------------------------------------------------------------------
 *Function Name: flushstdout
 *       Desc: 去掉字符串串首空格
 *-----------------------------------------------------------------------*/
ltrim(char *str, int n)
{
    int i, j;
    char *p;

    p = str;
    i = 0;
    j = n;

    while(i < n && p[i] == ' ')    i++;

    if ( i > 0) {
        j = 0;
        for(j = 0;i < n;i++, j++)    str[j]=str[i];
        str[j] = 0;
    }

    return j;
}

/*------------------------------------------------------------------------
 *Function Name: flushstdout
 *       Desc: 去掉字符串串尾空格
 *-----------------------------------------------------------------------*/
rtrim(char *str, int n)
{
    int i;

    i = n;
    while(i > 0 && str[i - 1] == ' ')    i--;
    str[i] = 0;

    return i;
}

/*------------------------------------------------------------------------
 *Function Name: PrintStr
 *       Desc: 按CHAR四位一组输出
 *-----------------------------------------------------------------------*/
PrintStr(char *prom, char *buff, int len)
{
    int i;

    fflush(stderr);
    printf("%-s: ", prom);
    for (i=0; i<len; i+=4) 
    {
        printf("%c%c%c%c", 
            (unsigned char)buff[i],
            (unsigned char)buff[i+1],
            (unsigned char)buff[i+2],
            (unsigned char)buff[i+3]);
        if (i < len - 4)
            printf("-");
    }
    printf("\n");
    fflush(stdout);
}

/*------------------------------------------------------------------------
 *Function Name: PrintHex
 *       Desc: 按HexByte十六进制输出
 *-----------------------------------------------------------------------*/
PrintHex(char *prom, char *buff, int len)
{
    int i;

    fflush(stderr);
    printf("%-s: ", prom);
    for (i=0; i<len; i+=2) 
    {
        printf("%02X%02X", (unsigned char)buff[i],(unsigned char)buff[i+1]);
        if (i < len - 2)
            printf("-");
    }
    printf("\n");
    fflush(stdout);
}

/*------------------------------------------------------------------------
 *Function Name: PrintUnPackHex
 *       Desc: 按HexByte十六进制输出(扩展)
 *-----------------------------------------------------------------------*/
PrintUnPackHex(char *prom, char *buff, int len)
{
    int i;

    fflush(stderr);
    printf("%-s: ", prom);
    for (i=0; i<len; i+=2) 
    {
        printf("%1X%1X%1X%1X", 
            ((unsigned char)buff[i] >> 4) & 0X0F,
            (unsigned char)buff[i] & 0X0F,
            ((unsigned char)buff[i+1] >> 4) & 0X0F,
            (unsigned char)buff[i+1] & 0X0F);
        if (i < len - 2)
            printf("-");
    }
    printf("\n");
    fflush(stdout);
}
            
/*------------------------------------------------------------------------
 *Function Name: get_nowtime
 *       Desc: 取得当前的时间：用于记日志
 *-----------------------------------------------------------------------*/
void get_nowtime(char *buf)
{
    struct tm tm_val;
    time_t systime;

    systime=time(NULL);
    memset((char*)&tm_val,0,sizeof(tm_val));
    memcpy((char*)&tm_val,(char *)localtime(&systime),sizeof(tm_val));
    sprintf(buf,"%04d-%02d-%02d %02d:%02d:%02d",\
                 tm_val.tm_year+1900,tm_val.tm_mon+1,tm_val.tm_mday,\
                 tm_val.tm_hour,tm_val.tm_min,tm_val.tm_sec);
}

/*------------------------------------------------------------------------
 *Function Name: get_date
 *       Desc: 取得当前日期(FMT:YYYYMMDD)
 *-----------------------------------------------------------------------*/
void get_date(char *buf)
{
    struct tm tm_val;
    time_t systime;

    systime=time(NULL);
    memset((char*)&tm_val,0,sizeof(tm_val));
    memcpy((char*)&tm_val,(char *)localtime(&systime),sizeof(tm_val));
    sprintf(buf,"%04d%02d%02d",tm_val.tm_year+1900,tm_val.tm_mon+1,tm_val.tm_mday);
}

/*------------------------------------------------------------------------
 *Function Name: get_date_2
 *       Desc: 取得当前日期(FMT:YYYY/MM/DD)
 *-----------------------------------------------------------------------*/
void get_date_2(char *buf)
{
    struct tm tm_val;
    time_t systime;

    systime=time(NULL);
    memset((char*)&tm_val,0,sizeof(tm_val));
    memcpy((char*)&tm_val,(char *)localtime(&systime),sizeof(tm_val));
    sprintf(buf,"%04d/%02d/%02d",tm_val.tm_year+1900,tm_val.tm_mon+1,tm_val.tm_mday);
}

/*------------------------------------------------------------------------
 *Function Name: add2numstr
 *       Desc: 两个数字串相加(删除前后空格)
 *         返回长度
 *         buff: 相加后的结果(字符串)
 *-----------------------------------------------------------------------*/
add2numstr(char *ch1, char *ch2, char *buff)
{
    int    len1, len2;
    int    i, j, k;
    char   flag = 0;
    int    n;
    char   *p1, *p2;
    char   plen1, plen2;

    len1 =strlen(ch1);
    len2 =strlen(ch2);

    len1 = ltrim(ch1, len1);
    len2 = ltrim(ch2, len2);

    len1 = rtrim(ch1, len1);
    len2 = rtrim(ch2, len2);

    if (len1 >= len2) 
    {
        p1 = ch1;
        p2 = ch2;
        plen1 = len1;
        plen2 = len2;
    } 
    else 
    {
        p1 = ch2;
        p2 = ch1;
        plen1 = len2;
        plen2 = len1;
    }

    for (i = plen1 - 1, j = plen2 - 1; i >= 0 && j >= 0; i--, j--) 
    {
        if (!isdigit(p1[i]) || !isdigit(p2[j]))
            return -1;
        n = (p1[i] - '0') + (p2[j] - '0') + flag;
        buff[i] = n % 10 + '0';
        flag = n / 10;
    }
    for (k = i; k >= 0; k--) 
    {
        n = (p1[k] - '0') + flag;
        buff[k] = n % 10 + '0';
        flag = 0;
    }
            
    return strlen(buff);
}

/*-------------------------------------------------------------------------
 * Function Name: xsndmsg
 *        Desc: 向MSGQ写，使用非阻塞模式，队列满时不阻塞
 *-------------------------------------------------------------------------*/
int xsndmsg(int msgqid,void * pbuffer,int msize)
{
    int  rc;

    if(msize <= (int)sizeof(long))
    {
        errno = EINVAL;
        return -1;
    }

    msize -= sizeof(long);  
    
    /* 使用 IPC_NOWAIT 标志，非阻塞写入 */
    rc = msgsnd(msgqid, pbuffer, msize, IPC_NOWAIT);
    
    /* 返回结果：成功返回0，失败返回-1并设置errno */
    return rc;
}

/*-------------------------------------------------------------------
 * Function name: catch_util
 *        Desc: 空函数
 *-------------------------------------------------------------------*/
void catch_util()
{
}

/*-------------------------------------------------------------------
 * Function name: is3des
 *        Desc: 检查KEY的类型是否3DES
 *-------------------------------------------------------------------*/
int is3des(char * key)
{
    if((key[16] == ' ') || (key[16] == 0))
        return 0;

    if( (key[16] == '0')&&(key[17] == '0')&&(key[18] == '0')&&
        (key[19] == '0')&&(key[20] == '0')&&(key[21] == '0')&&
        (key[22] == '0')&&(key[23] == '0')&&(key[24] == '0')&&
        (key[25] == '0')&&(key[26] == '0')&&(key[27] == '0'))
        return 0;
    if( (key[16] == '0') || (key[16] == '1') || 
        (key[16] == '2') || (key[16] == '3') || 
        (key[16] == '4') || (key[16] == '5') || 
        (key[16] == '6') || (key[16] == '7') || 
        (key[16] == '8') || (key[16] == '9') || 
        (key[16] == 'A') || (key[16] == 'B') || 
        (key[16] == 'C') || (key[16] == 'D') || 
        (key[16] == 'E') || (key[16] == 'F'))
        return 1;

    return 0;
}

/*-------------------------------------------------------------------
 * Function name: iskey
 *        Desc: 检查KEY是否有效
 *-------------------------------------------------------------------*/
int iskey(char * key)
{
    int i;

    if(key[0] == ' ')
        return 0;

    for(i=0;i<16;i++)
    {
        if( ((key[i] >= '0') && (key[i] <= '9')) ||
            ((key[i] >= 'a') && (key[i] <= 'f')) ||
            ((key[i] >= 'A') && (key[i] <= 'F')))
            ;
        else
            return 0;
    }

    return 1;
}

