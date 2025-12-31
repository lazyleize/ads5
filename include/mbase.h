#ifndef __MBASE_H__
#define __MBASE_H__

#include <libmemcached/memcached.h>

/**********************************************************************
 *  set数据长度 不能超过MBASE_MAX_LEN定义的值
 **********************************************************************/
#define MBASE_MAX_LEN 102400

/**********************************************************************
 *  函数:  adsmbase_get
 *  功能:  根据传入的key，获取相应的数据
 *  参数:
    key 传入的key
    sbuff 根据key获取返回结果，存入sbuff里边
    ibuff 内存块sbuff的大小，调用时传入sizeof(ibuff)
    sip   内存服务器地址
    iport 内存服务器端口 一般填11210
 *  返回值:
    成功  返回获取数据value的长度
    失败  返回-1 key长度有误 大于60
    失败  返回-2 mem_create 错误
    失败  返回-3 mem_server 增加服务器错误
    失败  返回-4 mem_get notfound 找不到key
    失败  返回-5 mem_get other fail 其它错误
 *  Auth: JiaYeHui  Date: 2016-12-21
 **********************************************************************/
int adsmbase_get(const char *key, char *sbuff, const size_t ibuff,char *sip,int iport);

/**********************************************************************
 *  函数:  adsmbase_set
 *  功能:  根据传入的key和对应的value，存入内存中
 *  参数:
    key   传入的key
    sbuff 传入的value
    ibuff 传入的value的大小，调用时传入strlen(ibuff)
    sip   内存服务器地址
    iport 内存服务器端口 一般填11210
 *  返回值:
    成功  返回0
    失败  返回-1
    成功  返回获取数据value的长度
    失败  返回-1 key长度有误 大于60
    失败  返回-2 mem_create 错误
    失败  返回-3 mem_server 增加服务器错误
    失败  返回-4 mem_set fail 写入内存错误
 *  Auth: JiaYeHui  Date: 2016-12-21
 **********************************************************************/
int adsmbase_set(const char *key, char *sbuff, const size_t ibuff,char *sip,int iport);

/**********************************************************************
 *  函数:  adsmbase_del
 *  功能:  根据传入的key， 删除相应的数据
 *  参数:
    key 传入的key
    sip   内存服务器地址
    iport 内存服务器端口 一般填11210
 *  返回值:
    成功  返回0
    失败  返回-1 key长度有误 大于60
    失败  返回-2 mem_create 错误
    失败  返回-3 mem_server 增加服务器错误
    失败  返回-4 mem_del notfound 找不到key
    失败  返回-5 mem_del other fail 其它错误
 *  Auth: JiaYeHui  Date: 2016-12-21
 **********************************************************************/
int adsmbase_del(const char *key, char *sip,int iport);

#endif 
