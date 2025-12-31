#ifndef __ADSTCP_H
#define __ADSTCP_H

#include "sysunix.h"
#include "adsdef.h"
#include "adsresp.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ADSLOG */
int  adserreg( int , char *, int, ... );
int  adserregs( int, char *, int, ... );
int  adserrlog( char *, char *, int, char *, ... );

/* ADSBASE */
/*------------------------------------------------------------------------
 *Function Name: ads_isnum
 *       Desc: 判断字符串是否为数字 0-9
 *-----------------------------------------------------------------------*/
int ads_isnum( char *_str );

/*------------------------------------------------------------------------
 *Function Name: ads_ischar
 *       Desc: 判断字符串是否为字母 a-z A-Z
 *-----------------------------------------------------------------------*/
int ads_ischar( char *_str );

/*------------------------------------------------------------------------
 *Function Name: ads_isnumchar
 *       Desc: 判断字符串是否为数字或字母 a-z A-Z 0-9
 *-----------------------------------------------------------------------*/
int ads_isnumchar( char *_str );

/*------------------------------------------------------------------------
 *Function Name: ads_align_8
 *       Desc: 将数字调整为8的整数倍 1->8 13->16 23->24
 *-----------------------------------------------------------------------*/
size_t ads_align_8( size_t num );

/*------------------------------------------------------------------------
 *Function Name: ads_ltrim
 *       Desc: 将str的左边空格,\r,\n,\t去掉
 *-----------------------------------------------------------------------*/
char *ads_ltrim( char *str );

/*------------------------------------------------------------------------
 *Function Name: ads_rtrim
 *       Desc: 将str的右边空格,\r,\n,\t去掉
 *-----------------------------------------------------------------------*/
char *ads_rtrim( char *str );

/*------------------------------------------------------------------------
 *Function Name: ads_trimall
 *       Desc: 将str的空格去掉,包含中间的
 *-----------------------------------------------------------------------*/
char *ads_trimall( char *str );

/*------------------------------------------------------------------------
 *Function Name: ads_ldelzero
 *       Desc: 删除字符串的头'0'字符 
 *-----------------------------------------------------------------------*/
char *ads_ldelzero( char *str );

/*------------------------------------------------------------------------
 *Function Name: ads_rdelcomment
 *       Desc: 删除字符串的头'0'字符 
 *-----------------------------------------------------------------------*/
char *ads_rdelcomment( char *str );

/*------------------------------------------------------------------------
 *Function Name: ads_hextoasc
 *       Desc: 将源字符串中以16进制表示的字符转换为实际字符 
 *-----------------------------------------------------------------------*/
int ads_hextoasc( char * strx, unsigned char * xstr );

/**********************************************************************
 *  函数: ads_asctohex
 *  功能: 将ASCII字串转换为二字节的HEX字串
 *  参数1: 待转换的ASCII数据指针
 *  参数2: 数据长度
 *  参数3: 接收转换后的十六进制数据缓冲区指针
 *  参数4: 缓冲区大小
 *  返回值: 成功,返回转换字符个数;失败返回0
 **********************************************************************/
int ads_asctohex(char *szAsc, int num, char *szHexBuf, int size);

/*------------------------------------------------------------------------
 *Function Name: ads_strchr
 *       Desc: 过滤被转义的分隔符， 如\|、\\\|，不作为分隔符，|、\\|作为分隔符 
 *-----------------------------------------------------------------------*/
char *ads_strchr( char *_str, char _ch );

/*------------------------------------------------------------------------
 *Function Name: ads_char_num
 *       Desc: 返回字符串中包含指定字符的个数
 *-----------------------------------------------------------------------*/
int ads_char_num( char *str, char ch );


/*------------------------------------------------------------------------
 *Function Name: ads_char_num
 *       Desc: 按照分隔符将字符串分成若干个字符串组成的字符串数组
 *             按照分隔符的位置分割字符串str并动态分配空间保存分割成的字符串，
 *             组成二维数组，字符串数通过spnum返回
 *-----------------------------------------------------------------------*/
char ** ads_strsplit( char *str, char deli, int *spnum );

/*------------------------------------------------------------------------
 *Function Name: ads_getdivstr
 *       Desc: 按分隔符取串中的项
 *       Input: 原串 分隔符 当前位置
 *       Return: 
 *          NULL - 没有项数
 *          指针 - 指向项目内容区, 调用者在使用完后释放它 free(p);
 *-----------------------------------------------------------------------*/
char *ads_getdivstr( char * str, char * delimit, int * pos );


/*------------------------------------------------------------------------
 *Function Name: ads_basename
 *       Desc: 取路径名中的基本文件名
 *-----------------------------------------------------------------------*/
char *ads_basename( char *path );

/*------------------------------------------------------------------------
 *Function Name: ads_basename
 *       Desc: 取带路径文件名中的路径名
 *-----------------------------------------------------------------------*/
char *ads_dirname( char *path );

/*------------------------------------------------------------------------
 *Function Name: ads_isdir
 *       Desc: 检查文件是否路径名
 *-----------------------------------------------------------------------*/
int ads_isdir( char * _pathname );

/*------------------------------------------------------------------------
 *Function Name: ads_mkdir
 *       Desc: 创建指定的路径名，中间路径如果不存在，创建所有中间路径
 *-----------------------------------------------------------------------*/
int ads_mkdir( char *path );

/*------------------------------------------------------------------------
 *Function Name: ads_toupper
 *       Desc: 将字符转换成大写
 *-----------------------------------------------------------------------*/
void ads_toupper( char *s );

/*------------------------------------------------------------------------
 *Function Name: ads_tolower
 *       Desc: 将字符转换成小写
 *-----------------------------------------------------------------------*/
void ads_tolower( char *s );

/*------------------------------------------------------------------------
 *Function Name: ads_hasspace
 *       Desc: 判断字符串是否有空格
 *-----------------------------------------------------------------------*/
int ads_hasspace( char *_str );

/*------------------------------------------------------------------------
 *Function Name: ads_getfilesize
 *       Desc: 取文件大小
 *-----------------------------------------------------------------------*/
long ads_getfilesize( char *filename );

/*------------------------------------------------------------------------
 *Function Name: ads_get_ctime
 *       Desc: 取得以毫秒为单位的时间 
 *-----------------------------------------------------------------------*/
double ads_get_ctime();

/*------------------------------------------------------------------------
 *Function Name: ads_get_date_time
 *       Desc: 按格式取系统日期时间
 *      Input: "%y%m%d%h%n%s%u" 自由组合，也可在中间加入其它非控制字符"
 *-----------------------------------------------------------------------*/
void ads_get_date_time( char * fmt, char * dt_buf );

/*------------------------------------------------------------------------
 *Function Name: ads_get_year
 *       Desc: 取日期串yyyymmdd中的年 取前4位并转换为int
 *-----------------------------------------------------------------------*/
int ads_get_year( char * date_str );
               
/*------------------------------------------------------------------------
 *Function Name: ads_get_year
 *       Desc: 取日期串yyyymmdd中的月 取5,6位并转换为int
 *-----------------------------------------------------------------------*/
int ads_get_month( char * date_str );

/*------------------------------------------------------------------------
 *Function Name: ads_get_year
 *       Desc: 取日期串yyyymmdd中的月 取7,8位并转换为int
 *-----------------------------------------------------------------------*/
int ads_get_day( char * date_str );

/*------------------------------------------------------------------------
 *Function Name: ads_get_mon_end
 *       Desc: 输入年月 取月末的日数 
 *-----------------------------------------------------------------------*/
int ads_get_mon_end( int year, int mon );

/*------------------------------------------------------------------------
 *Function Name: ads_div_mon
 *       Desc: 根据起始日、间隔月数、方向计算结束日，如果是月末返回月末日
 *      Input: 日期串(YYYYMMDD)
 *     Return: 结束日串(YYYYMMDD)
 *-----------------------------------------------------------------------*/
void ads_div_mon( char * start_date, int nmon, char * date_buf );

/*------------------------------------------------------------------------
 *Function Name: ads_div_day
 *       Desc: 根据起始日、间隔天数、方向计算结束日
 *      Input: 日期串(YYYYMMDD)
 *     Return: 结束日串(YYYYMMDD)
 *-----------------------------------------------------------------------*/
void ads_div_day( char * start_date, int nday, char * date_buf );

/*------------------------------------------------------------------------
 *Function Name: ads_div_year
 *       Desc: 根据起始日、间隔年数、方向计算结束日，如果是月末返回月末日
 *      Input: 日期串(YYYYMMDD)
 *     Return: 结束日串(YYYYMMDD)
 *-----------------------------------------------------------------------*/
void ads_div_year( char * start_date, int nyear, char * date_buf );

/*------------------------------------------------------------------------
 *Function Name: ads_get_time
 *       Desc: 取日期时间函数
 *-----------------------------------------------------------------------*/
void ads_get_time( tTimeStru *tstru );

/*------------------------------------------------------------------------
 *Function Name: ads_getdate
 *       Desc: 取系统日期yyyymmdd
 *-----------------------------------------------------------------------*/
char * ads_getdate( char *_time_str );

/*------------------------------------------------------------------------
 *Function Name: ads_div_mon
 *       Desc: 取系统时间hhnnss
 *-----------------------------------------------------------------------*/
char * ads_gettime( char *_time_str );

/*------------------------------------------------------------------------
 *Function Name: ads_isleap
 *       Desc: 判断是否为闰年
 *       Return: TRUE/FALSE
 *-----------------------------------------------------------------------*/
int ads_isleap( int _year );

/*------------------------------------------------------------------------
 *Function Name: ads_diff_day
 *       Desc: 根据起始日、结束日计算天间隔
 *      Input: 开始日期串(YYYYMMDD) 结束日期串(YYYYMMDD)
 *     Return: 天数
 *-----------------------------------------------------------------------*/
int ads_diff_day( char *_start_date, char *_end_date );

/*------------------------------------------------------------------------
 *Function Name: ads_translate_date
 *       Desc: 将YYYY-MM-DD HH:MM:SS等的分隔符去掉，只返回数字
 *      Input: 
 *    strdate: 类似(YYYY-MM-DD HH:MM:SS)等组合日期串
 *   destdate: 结果串-纯数字的结束串 内存要够长，精确到秒则至少14位。
 *     Return: 纯数字的结束串 YYYYMMDDHHMMSS等
 *-----------------------------------------------------------------------*/
char *ads_translate_date(char *strdate, char *destdate);

/*------------------------------------------------------------------------
 *Function Name: ads_diff_sec
 *       Desc: 根据起始时间、结束时间计算间隔多少秒
 *      Input: 开始时间串(YYYYMMDDHHMMSS) 结束时间串(YYYYMMDDHHMMSS)
 *     Return: 间隔秒数
 *-----------------------------------------------------------------------*/
int ads_diff_sec( char *_start_datetime, char *_end_datetime );

/*------------------------------------------------------------------------
 *Function Name: ads_hex_to_file
 *       Desc: 将字符串以16进制方式写入指定的文件中
 *      Input: 文件 提示 内容 内容长度 flag=0
 *-----------------------------------------------------------------------*/
void ads_hex_to_file( char *file, char *prompt, char *data, int len, char flag );


/*------------------------------------------------------------------------
 *Function Name: ads_conv_str
 *       Desc: 检查 sstr 中是否含有串 "\XXX""\\""\n""\r""\xFF", 若是,按格式替换为对应字符 
 *      Output: 返回处理转义后的目的字符串长度dlen
 *-----------------------------------------------------------------------*/
void ads_conv_str( unsigned char * sstr, unsigned char * dstr, int * dlen );

/*------------------------------------------------------------------------
 *Function Name: ads_conv_bstr
 *       Desc: 二进制的转义字符替换 
 *             支持 "\XXX""\\""\n""\r""\xFF", 若是,按格式替换为对应字符 
 *      Output: 返回处理转义后的目的字符串长度dlen
 *-----------------------------------------------------------------------*/
void ads_conv_bstr( unsigned char * sstr, unsigned char * dstr, int * dlen );

/*------------------------------------------------------------------------
 *Function Name: ads_usleep
 *       Desc: 延时微秒精度时间
 *-----------------------------------------------------------------------*/
void ads_usleep( long usec );

/*------------------------------------------------------------------------
 *Function Name: ads_numtomoney
 *       Desc: 数字金额转换为中文金额
 *-----------------------------------------------------------------------*/
void ads_numtomoney( char * in, char * out );

/************************************************************************
函数声明:
int ads_substring(char *insrc, int istart, int ilen, char *outstr, int olen)
函数功能:从源字符串中截取子字符串
输入参数:
          char* instr    源字符串
          int istart     开始位移(若开始位置大于原始串长,返回NULL)
          int ilen       提取长度(若提取长度超过串长,截取至源串结束)
          char* outstr   目的字符串
          int olen       目的字符串长度
函数返回:
          int
          >0    获取长度
          -1    指针为空
          -2    起始超长
************************************************************************/
int ads_substring(char *insrc, int istart, int ilen, char *outstr, int olen);

/************************************************************************
函数声明:
int ads_getlistbydiv(char *sFrom,int iListno,char *sTo,int sTosize,char cDiv,char cEscape)
函数功能:
取以指定单分隔符分隔的字符串中指定序号对应的域内容(以分隔符cDiv分隔) 分隔的字串最大长度2048
输入参数: 
  char *sFrom    原始串
  int  iListno   分隔域序号 
  char *sTo      输出域内容
  char *sTosize  输出域大小
  char cDiv      分隔符
  char cEscape   转义符
返    回: 
  >0  成功,获取的域内容长..
  -1  无指定序号域
  -2  参数错误
************************************************************************/
int ads_getlistbydiv(char *sFrom,int iListno,char *sTo,int sTosize,char cDiv,char cEscape);

/************************************************************************
函数声明:
int ads_hextoasc2( char *insrc, int num, char *outsrc, int size)
函数功能:
将ASCII字串转换为二字节的HEX字串
输入参数: 
  char *insrc   待转换的二字节的HEX数据指针
  int  num      数据字符串长度
  char *outsrc  接收转换后的ASCII数据缓冲区指针
  int  size     缓冲区大小

返    回: 
  >0   成功
   0   失败
限    制:
************************************************************************/
int ads_hextoasc2( char *insrc, int num, char *outsrc, int size);

/* SOCKET */
int ads_analysis_port( char *_portstr, u_short *_port );
int ads_analysis_addr( char *_addrstr, u_int *_addr );
int ads_select( int _nfd, fd_set *_rfd, fd_set *_wfd,fd_set *_efd, struct timeval *_tv );
int ads_setnbio( int fd, int flg );
int ads_getsockerr( int sock );
int ads_bytesreadable( int sock );
int ads_sockisreadable( int sock, int tmval );
int ads_closesock( int sock );
int ads_tcp_connector( u_int _addr, u_short _port );
int ads_tcp_aconnector( u_int _addr, u_short _port );
int ads_tcp_aconn( u_int _addr, u_short _port, int _tmout );
int ads_tcp_accept( int sock, u_int *_peeraddr, u_short *_peerport );
void ads_closeread( int sock );
void ads_closewrite( int sock );
int ads_getsndbuflen( int sock );
int ads_getrcvbuflen( int sock );
int ads_send_nbytes( int sock, void *buf, int len );
int ads_recv_nbytes( int sock, void *buf, int len, int tmot );
int ads_peek_nbytes( int sock, void *buf, int len, int tmot );
int ads_tcp_listener( int *sockid, u_int _addr, u_short _port );
int ads_recv_fileds( int sockfd, int *fd, void *info, int infolen );
int ads_send_fileds( int sockfd, int fd, void *info, int infolen );
int ads_sp_listener( int *sockid, char *path );
int ads_sp_connector( char *path );
int ads_sp_accept( int sock );
int ads_get_interfaces( IFINFO *_ifaces, int _max_ifaces );
int ads_is_local_addr( u_int _addr );
int ads_tcp_setopt( int _sfd, int _opt_name, int _opt_val );

/* SEM */
int ads_mksem(key_t a_key); /* ads_mksem()  创建信号量 */
int ads_P(int sid); /* ads_P() 请求信号量 */
int ads_V(int sid); /* ads_V() 释放信号量 */

/* ADSAPI */
/*-------------------------------------------------------------------
 * Function name: ads_daemon_start
 *        Desc: 后台进程启动
 *-------------------------------------------------------------------*/
void ads_daemon_start();

/*-------------------------------------------------------------------
 * Function Name: ads_rtvjob
 *        Desc: 统计某进程个数
 *------------------------------------------------------------------*/
int ads_rtvjob(char * jobname);

/*-------------------------------------------------------------------------
 * Function Name: ads_get_dttm
 *        Desc: 按格式要求取日期/时间，返回串
 *-------------------------------------------------------------------------*/
void ads_get_dttm(char *chp,char type);

/*act.sa_handler = func;  这里等价于signal的第一个参数*/
/*act.sa_flags = !SA_RESTART;  LINUX是唯一默认为SA_RESTART的系统*/
/*sigaction(SIGALRM, &act, &oldact); 第三个参数现在是查询返回的，可以不关注*/
void * ads_signal(int signum, void (*handler)(int));

/*---------------------------------------------------------------
 * Function Name: ads_chkfile_exist()
 *          Desc: 检查文件是否存在
 *                flag: 0-按filename校验 1-按filepath+filename校验
 *        Return: 存在返回0 否则返回-1
 *--------------------------------------------------------------*/
int ads_chkfile_exist( char *filepath,char *filename, int flag );

/*---------------------------------------------------------------------
 *Function Name : char *ads_itoa(int i,char *outstr)
 *       Desc : 整型转化为字符串
 *       Input: i 传入的整数
 *      Output: outstr 转换后的字符串
 *       Return: 转换后的字符串
 *---------------------------------------------------------------------*/
char *ads_itoa(int i,char *outstr);

/*---------------------------------------------------------------------
 *Function Name : char *ads_ltoa(long l,char *outstr)
 *       Desc : 整型转化为字符串
 *       Input: l 传入的整数
 *      Output: outstr 转换后的字符串
 *       Return: 转换后的字符串
 *---------------------------------------------------------------------*/
char *ads_ltoa(long l,char *outstr);

/*----adsocket----*/
/*--------------------------------------------------------------------------
 * Function Name: ads_xread
 *        Desc: 读取SOCK数据
 *        Desc: 描述符 缓存区 缓存区大小 超时时间
 *--------------------------------------------------------------------------*/
int ads_xread(int i_sockfd,char * buffer,size_t buffersize,int t);

/*--------------------------------------------------------------
 * Function Name: ads_xwrite2()
 *        Desc: 向包连接方式的终端发送
 *-------------------------------------------------------------*/
int ads_xwrite2(char * xip,int xport,char * buffer,size_t buffersize);

/*--------------------------------------------------------------
 * Function Name: ads_xconnect()
 *        Desc: 建立与指定机器的连接(作为客户机)
 *-------------------------------------------------------------*/
int ads_xconnect(char *xip,int xport,int * sd);

/*------------------------------------------------------------------------
 * Function Name: ads_xbind
 *        Desc: 绑定指定端口(作为服务机)
 *-----------------------------------------------------------------------*/
int ads_xbind(int xport,int * sd);

/*-----------------------------------------------------------------
 * Function Name: ads_xaccept
 *----------------------------------------------------------------*/
int ads_xaccept(int sd,struct sockaddr * sa,int t);

/*--------------------------------------------------------------------------
 * Function Name: ads_readnum
 *        Desc: 按长度读取SOCK数据
 *--------------------------------------------------------------------------*/
int ads_xreadnum(int fd, void *vptr, size_t n, int iTimeOut);

/*--------------------------------------------------------------------------
 * Function Name: ads_readlensrc
 *        Desc: 按长度读取SOCK数据
 *        Desc: 描述符 数据缓存 缓存区大小 超时时间 报文头长度字节
 *--------------------------------------------------------------------------*/
int ads_xreadlensrc(int fd, void *vptr, size_t n, int iTimeOut, size_t headLen);

/*--------------------------------------------------------------------------
 * Function Name: ads_xreadlensrcall
 *        Desc: 按长度读取SOCK数据,返回包含报文头内容
 *        Desc: 描述符 数据缓存 缓存区大小 超时时间 报文头长度字节
 *--------------------------------------------------------------------------*/
int ads_xreadlensrcall(int fd, void *vptr, size_t n, int iTimeOut, size_t headLen);

/*--------------------------------------------------------------------------
 * Function Name: ads_xac_count
 *        Desc: 按长度读取SOCK数据
 *        Desc: 描述符 sockaddr 超时时间 统计次数
 *--------------------------------------------------------------------------*/
int ads_xac_count(int sd,struct sockaddr * sa,int timeout,int count);

/*--------------------------------------------------------------------------
 * Function Name: ads_xac_count
 *        Desc: 按长度读取SOCK数据
 *        Desc: 描述符 sockaddr 超时时间 统计次数 进程名 进程数
 *--------------------------------------------------------------------------*/
int ads_xac_ccnum(int sd,struct sockaddr * sa,int timeout,int count,char *proc,int iproc);

#ifdef __cplusplus
}
#endif

#endif
