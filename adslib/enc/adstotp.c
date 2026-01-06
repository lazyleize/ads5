/*
 * adstotp.c - TOTP (Time-based One-Time Password) 实现
 * 兼容Google Authenticator标准
 */

#include "adsenc.h"
#include <string.h>
#include <time.h>
#include <stdlib.h>

/************************************************************************
*  Subroutine: ads_totp_generate(secret, secretlen, time_step, digits) *
*  Input:                                                               *
*    const unsigned char *secret: TOTP密钥(二进制)                    *
*    int secretlen: 密钥长度                                           *
*    long time_step: 时间步长(秒)，通常为30                            *
*    int digits: 生成的动态码位数，通常为6                             *
*  Return:                                                              *
*    返回生成的TOTP动态码(整数)，失败返回-1                             *
*  Description:                                                         *
*    生成TOTP动态码，兼容Google Authenticator                          *
************************************************************************/
long ads_totp_generate(const unsigned char *secret, int secretlen, 
                       long time_step, int digits)
{
    if (!secret || secretlen <= 0 || time_step <= 0 || digits <= 0) return -1;
    
    // 获取当前时间戳（秒，UTC时间）
    time_t current_time = time(NULL);
    long counter = current_time / time_step;
    
    // 将counter转换为8字节大端序
    unsigned char counter_bytes[8];
    int i;
    for (i = 7; i >= 0; i--) {
        counter_bytes[i] = counter & 0xFF;
        counter >>= 8;
    }
    
    // 计算HMAC-SHA1
    unsigned char hmac[20];
    if (ads_hmac_sha1(secret, secretlen, counter_bytes, 8, hmac) != 0) {
        return -1;
    }
    
    // 动态截断（Dynamic Truncation）
    int offset = hmac[19] & 0x0F;
    long binary = ((hmac[offset] & 0x7F) << 24) |
                  ((hmac[offset + 1] & 0xFF) << 16) |
                  ((hmac[offset + 2] & 0xFF) << 8) |
                  (hmac[offset + 3] & 0xFF);
    
    // 根据位数取模
    long divisor = 1;
    int d;
    for (d = 0; d < digits; d++) {
        divisor *= 10;
    }
    
    return binary % divisor;
}

/************************************************************************
*  Subroutine: ads_totp_verify(secret, secretlen, token, time_step,     *
*                             digits, window)                           *
*  Input:                                                               *
*    const unsigned char *secret: TOTP密钥(二进制)                    *
*    int secretlen: 密钥长度                                           *
*    long token: 待验证的动态码                                        *
*    long time_step: 时间步长(秒)，通常为30                            *
*    int digits: 动态码位数，通常为6                                    *
*    int window: 时间窗口容差(步数)，通常为1（即±1个时间窗口）         *
*  Return:                                                              *
*    验证成功返回0，失败返回-1                                         *
*  Description:                                                         *
*    验证TOTP动态码，兼容Google Authenticator                          *
*    允许在时间窗口内验证（容错时间偏差）                              *
************************************************************************/
int ads_totp_verify(const unsigned char *secret, int secretlen,long token, long time_step, int digits, int window)
{
    if (!secret || secretlen <= 0 || time_step <= 0 || digits <= 0) return -1;
    
    // 获取当前时间戳（秒，UTC时间）
    time_t current_time = time(NULL);
    long counter = current_time / time_step;
    
    // 在时间窗口内验证
    int i;
    for (i = -window; i <= window; i++) {
        long test_counter = counter + i;
        
        // 将counter转换为8字节大端序
        unsigned char counter_bytes[8];
        int j;
        long temp_counter = test_counter;
        for (j = 7; j >= 0; j--) {
            counter_bytes[j] = temp_counter & 0xFF;
            temp_counter >>= 8;
        }
        
        // 计算HMAC-SHA1
        unsigned char hmac[20];
        if (ads_hmac_sha1(secret, secretlen, counter_bytes, 8, hmac) != 0) {
            continue;
        }
        
        // 动态截断
        int offset = hmac[19] & 0x0F;
        long binary = ((hmac[offset] & 0x7F) << 24) |
                      ((hmac[offset + 1] & 0xFF) << 16) |
                      ((hmac[offset + 2] & 0xFF) << 8) |
                      (hmac[offset + 3] & 0xFF);
        
        // 根据位数取模
        long divisor = 1;
        int d;
        for (d = 0; d < digits; d++) {
            divisor *= 10;
        }
        
        long test_token = binary % divisor;
        
        if (test_token == token) {
            return 0; // 验证成功
        }
    }
    
    return -1; // 验证失败
}

