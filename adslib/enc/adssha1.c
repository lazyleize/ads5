/*
 * adssha1.c - SHA1哈希算法实现
 */

#include "adsenc.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// SHA1上下文结构
typedef struct {
    unsigned int state[5];
    unsigned int count[2];
    unsigned char buffer[64];
} SHA1_CTX;

// SHA1内部函数
static void SHA1Init(SHA1_CTX *context);
static void SHA1Update(SHA1_CTX *context, unsigned char *data, unsigned int len);
static void SHA1Final(unsigned char digest[20], SHA1_CTX *context);
static void SHA1Transform(unsigned int state[5], unsigned char buffer[64]);
static void SHA1Encode(unsigned char *output, unsigned int *input, unsigned int len);
static void SHA1Decode(unsigned int *output, unsigned char *input, unsigned int len);

#define SHA1CircularShift(bits,word) \
    (((word) << (bits)) | ((word) >> (32-(bits))))

void SHA1Init(SHA1_CTX *context)
{
    context->state[0] = 0x67452301;
    context->state[1] = 0xEFCDAB89;
    context->state[2] = 0x98BADCFE;
    context->state[3] = 0x10325476;
    context->state[4] = 0xC3D2E1F0;
    
    context->count[0] = 0;
    context->count[1] = 0;
}

void SHA1Update(SHA1_CTX *context, unsigned char *data, unsigned int len)
{
    unsigned int i, j;
    
    j = (context->count[0] >> 3) & 63;
    
    if ((context->count[0] += len << 3) < (len << 3))
        context->count[1]++;
    
    context->count[1] += (len >> 29);
    
    if ((j + len) > 63) {
        memcpy(&context->buffer[j], data, (i = 64 - j));
        SHA1Transform(context->state, context->buffer);
        
        for (; i + 63 < len; i += 64) {
            SHA1Transform(context->state, &data[i]);
        }
        j = 0;
    } else {
        i = 0;
    }
    
    memcpy(&context->buffer[j], &data[i], len - i);
}

void SHA1Final(unsigned char digest[20], SHA1_CTX *context)
{
    unsigned int index, padLen;
    unsigned int len;
    
    // 参考 sha1.c 的实现方式
    len = (context->count[0] >> 3) & 0x3f;
    
    // 填充：先添加 0x80
    context->buffer[len++] = 0x80;
    
    // 如果当前块剩余空间不足 56 字节，需要填充到 64 字节并处理
    if (len < 56) {
        // 填充 0 到 56 字节
        while (len < 56) {
            context->buffer[len++] = 0x00;
        }
    } else {
        // 如果剩余空间不足，先填充到 64 字节，处理这个块
        while (len < 64) {
            context->buffer[len++] = 0x00;
        }
        SHA1Transform(context->state, context->buffer);
        // 清空 buffer，准备下一个块
        memset(context->buffer, 0, 56);
        len = 0;
    }
    
    // 添加长度（64位，大端序）
    // 参考实现：data[63] = bitlen[0] & 0xFF, data[56] = bitlen[1] >> 24
    // 但我们的 count[0] 是低位，count[1] 是高位
    // SHA1 标准：w[14] 是高位，w[15] 是低位
    context->buffer[63] = (unsigned char)(context->count[0] & 0xff);
    context->buffer[62] = (unsigned char)((context->count[0] >> 8) & 0xff);
    context->buffer[61] = (unsigned char)((context->count[0] >> 16) & 0xff);
    context->buffer[60] = (unsigned char)((context->count[0] >> 24) & 0xff);
    context->buffer[59] = (unsigned char)(context->count[1] & 0xff);
    context->buffer[58] = (unsigned char)((context->count[1] >> 8) & 0xff);
    context->buffer[57] = (unsigned char)((context->count[1] >> 16) & 0xff);
    context->buffer[56] = (unsigned char)((context->count[1] >> 24) & 0xff);
    
    SHA1Transform(context->state, context->buffer);
    
    // 编码状态值为字节数组（大端序）
    SHA1Encode(digest, context->state, 20);
}

void SHA1Transform(unsigned int state[5], unsigned char buffer[64])
{
    unsigned int a, b, c, d, e, i, j, t;
    unsigned int w[80];
    
    for (i = 0, j = 0; i < 16; i++, j += 4)
        w[i] = (buffer[j] << 24) | (buffer[j + 1] << 16) | (buffer[j + 2] << 8) | buffer[j + 3];
    
    for (i = 16; i < 80; i++) {
        w[i] = SHA1CircularShift(1, w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16]);
    }
    
    a = state[0];
    b = state[1];
    c = state[2];
    d = state[3];
    e = state[4];
    
    for (i = 0; i < 20; i++) {
        t = SHA1CircularShift(5, a) + ((b & c) | ((~b) & d)) + e + w[i] + 0x5A827999;
        e = d;
        d = c;
        c = SHA1CircularShift(30, b);
        b = a;
        a = t;
    }
    
    for (i = 20; i < 40; i++) {
        t = SHA1CircularShift(5, a) + (b ^ c ^ d) + e + w[i] + 0x6ED9EBA1;
        e = d;
        d = c;
        c = SHA1CircularShift(30, b);
        b = a;
        a = t;
    }
    
    for (i = 40; i < 60; i++) {
        t = SHA1CircularShift(5, a) + ((b & c) | (b & d) | (c & d)) + e + w[i] + 0x8F1BBCDC;
        e = d;
        d = c;
        c = SHA1CircularShift(30, b);
        b = a;
        a = t;
    }
    
    for (i = 60; i < 80; i++) {
        t = SHA1CircularShift(5, a) + (b ^ c ^ d) + e + w[i] + 0xCA62C1D6;
        e = d;
        d = c;
        c = SHA1CircularShift(30, b);
        b = a;
        a = t;
    }
    
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
}

void SHA1Encode(unsigned char *output, unsigned int *input, unsigned int len)
{
    unsigned int i, j;
    
    for (i = 0, j = 0; j < len; i++, j += 4) {
        output[j] = (unsigned char)((input[i] >> 24) & 0xff);
        output[j + 1] = (unsigned char)((input[i] >> 16) & 0xff);
        output[j + 2] = (unsigned char)((input[i] >> 8) & 0xff);
        output[j + 3] = (unsigned char)(input[i] & 0xff);
    }
}

void SHA1Decode(unsigned int *output, unsigned char *input, unsigned int len)
{
    unsigned int i, j;
    
    for (i = 0, j = 0; j < len; i++, j += 4)
        output[i] = ((unsigned int)input[j]) << 24 |
                   (((unsigned int)input[j + 1]) << 16) |
                   (((unsigned int)input[j + 2]) << 8) |
                   ((unsigned int)input[j + 3]);
}

int ads_sha1string(const unsigned char *instr, int inlen, unsigned char *digest)
{
    if (!instr || !digest) return -1;
    
    SHA1_CTX context;
    SHA1Init(&context);
    SHA1Update(&context, (unsigned char*)instr, inlen);
    SHA1Final(digest, &context);
    
    return 0;
}

int ads_sha1file(char *infilename, unsigned char *digest)
{
    if (!infilename || !digest) return -1;
    
    FILE *file = fopen(infilename, "rb");
    if (!file) return -1;
    
    SHA1_CTX context;
    SHA1Init(&context);
    
    unsigned char buffer[1024];
    size_t bytes;
    
    while ((bytes = fread(buffer, 1, sizeof(buffer), file)) != 0) {
        SHA1Update(&context, buffer, bytes);
    }
    
    fclose(file);
    SHA1Final(digest, &context);
    
    return 0;
}

/************************************************************************
*  Subroutine: ads_hmac_sha1(key, keylen, data, datalen, digest)        *
*  Input:                                                               *
*    const unsigned char *key: HMAC密钥                                *
*    int keylen: 密钥长度                                              *
*    const unsigned char *data: 待处理数据                            *
*    int datalen: 数据长度                                            *
*    unsigned char *digest: 输出的HMAC-SHA1摘要(20字节)              *
*  Return:                                                              *
*    成功返回0 失败-1                                                  *
*  Description:                                                         *
*    HMAC-SHA1算法实现，用于TOTP                                       *
************************************************************************/
int ads_hmac_sha1(const unsigned char *key, int keylen, 
                  const unsigned char *data, int datalen, 
                  unsigned char *digest)
{
    if (!key || !data || !digest) return -1;
    
    unsigned char ipad[64];
    unsigned char opad[64];
    unsigned char keybuf[64];
    unsigned char temp[20];
    int i;
    
    // 如果密钥长度超过64字节，先进行SHA1哈希
    if (keylen > 64) {
        if (ads_sha1string(key, keylen, keybuf) != 0) return -1;
        keylen = 20;
        key = keybuf;
    } else {
        memcpy(keybuf, key, keylen);
    }
    
    // 用0填充到64字节
    memset(keybuf + keylen, 0, 64 - keylen);
    
    // 生成ipad和opad
    for (i = 0; i < 64; i++) {
        ipad[i] = keybuf[i] ^ 0x36;
        opad[i] = keybuf[i] ^ 0x5C;
    }
    
    // 计算 inner hash: SHA1(ipad || data)
    SHA1_CTX context;
    SHA1Init(&context);
    SHA1Update(&context, ipad, 64);
    SHA1Update(&context, (unsigned char*)data, datalen);
    SHA1Final(temp, &context);
    
    // 计算 outer hash: SHA1(opad || inner_hash)
    SHA1Init(&context);
    SHA1Update(&context, opad, 64);
    SHA1Update(&context, temp, 20);
    SHA1Final(digest, &context);
    
    return 0;
}
