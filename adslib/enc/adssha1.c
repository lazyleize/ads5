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
    unsigned char bits[8];
    unsigned int index, padLen;
    
    SHA1Encode(bits, context->count, 8);
    
    index = (context->count[0] >> 3) & 0x3f;
    padLen = (index < 56) ? (56 - index) : (120 - index);
    SHA1Update(context, (unsigned char*)"\x80", 1);
    while (padLen--)
        SHA1Update(context, (unsigned char*)"\0", 1);
    
    SHA1Update(context, bits, 8);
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
