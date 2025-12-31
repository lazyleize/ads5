/*
 * adslog.c - ADS日志模块
 */

#include "adstcp.h"
#include <sys/msg.h>
#include <sys/ipc.h>
#include <time.h>
#include <stdarg.h>

#define MSGKEY 12345
#define LOGQ 1

int adserreg(int level, char *msg, int len, ...)
{
    // 简化的日志注册
    return E_OK;
}

int adserregs(int level, char *msg, int len, ...)
{
    // 简化的日志注册
    return E_OK;
}

int adserrlog(char *file, char *func, int line, char *msg, ...)
{
    // 简化的错误日志
    char buffer[1024];
    va_list args;
    va_start(args, msg);
    vsnprintf(buffer, sizeof(buffer), msg, args);
    va_end(args);
    
    printf("[%s:%s:%d] %s\n", file, func, line, buffer);
    return E_OK;
}
