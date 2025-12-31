/*
 * mbase.c - Memcached基础操作模块
 * 基于libmemcached库实现
 */

#include "mbase.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_KEY_LEN 60

int adsmbase_get(const char *key, char *sbuff, const size_t ibuff, char *sip, int iport)
{
    memcached_st *memc;
    memcached_return rc;
    char *value;
    size_t value_length;
    uint32_t flags;
    
    // 检查key长度
    if (strlen(key) > MAX_KEY_LEN) {
        return -1;
    }
    
    // 创建memcached实例
    memc = memcached_create(NULL);
    if (memc == NULL) {
        return -2;
    }
    
    // 添加服务器
    rc = memcached_server_add(memc, sip, iport);
    if (rc != MEMCACHED_SUCCESS) {
        memcached_free(memc);
        return -3;
    }
    
    // 获取数据
    value = memcached_get(memc, key, strlen(key), &value_length, &flags, &rc);
    
    if (rc == MEMCACHED_NOTFOUND) {
        memcached_free(memc);
        return -4;
    } else if (rc != MEMCACHED_SUCCESS) {
        memcached_free(memc);
        return -5;
    }
    
    // 检查缓冲区大小
    if (value_length >= ibuff) {
        free(value);
        memcached_free(memc);
        return -6; // 缓冲区太小
    }
    
    // 复制数据
    memcpy(sbuff, value, value_length);
    sbuff[value_length] = '\0';
    
    free(value);
    memcached_free(memc);
    
    return value_length;
}

int adsmbase_set(const char *key, char *sbuff, const size_t ibuff, char *sip, int iport)
{
    memcached_st *memc;
    memcached_return rc;
    
    // 检查key长度
    if (strlen(key) > MAX_KEY_LEN) {
        return -1;
    }
    
    // 检查数据长度
    if (ibuff > MBASE_MAX_LEN) {
        return -1;
    }
    
    // 创建memcached实例
    memc = memcached_create(NULL);
    if (memc == NULL) {
        return -2;
    }
    
    // 添加服务器
    rc = memcached_server_add(memc, sip, iport);
    if (rc != MEMCACHED_SUCCESS) {
        memcached_free(memc);
        return -3;
    }
    
    // 设置数据
    rc = memcached_set(memc, key, strlen(key), sbuff, ibuff, 0, 0);
    
    memcached_free(memc);
    
    if (rc != MEMCACHED_SUCCESS) {
        return -4;
    }
    
    return 0;
}

int adsmbase_del(const char *key, char *sip, int iport)
{
    memcached_st *memc;
    memcached_return rc;
    
    // 检查key长度
    if (strlen(key) > MAX_KEY_LEN) {
        return -1;
    }
    
    // 创建memcached实例
    memc = memcached_create(NULL);
    if (memc == NULL) {
        return -2;
    }
    
    // 添加服务器
    rc = memcached_server_add(memc, sip, iport);
    if (rc != MEMCACHED_SUCCESS) {
        memcached_free(memc);
        return -3;
    }
    
    // 删除数据
    rc = memcached_delete(memc, key, strlen(key), 0);
    
    memcached_free(memc);
    
    if (rc == MEMCACHED_NOTFOUND) {
        return -4;
    } else if (rc != MEMCACHED_SUCCESS) {
        return -5;
    }
    
    return 0;
}
