/*
 * adsbase32.c - Base32编码解码实现（用于TOTP密钥）
 */

#include "adsenc.h"
#include <string.h>
#include <stdlib.h>

static const char base32_chars[] = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";

static int base32_char_value(char c)
{
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= '2' && c <= '7') return c - '2' + 26;
    return -1;
}

/************************************************************************
*  Subroutine: ads_base32_enc(instr, inlen, outstr, outlen)            *
*  Input:                                                               *
*    char *instr: 待编码的二进制数据                                    *
*    unsigned long inlen: 输入数据长度                                  *
*    char *outstr: 输出的Base32编码字符串                              *
*    unsigned long outlen: 输出缓冲区长度                               *
*  Return:                                                              *
*    返回编码后的字符串长度，失败返回0                                  *
*  Description:                                                         *
*    Base32编码，用于TOTP密钥                                           *
************************************************************************/
unsigned long ads_base32_enc(char *instr, unsigned long inlen, char *outstr, unsigned long outlen)
{
    if (!instr || !outstr) return 0;
    
    unsigned long i = 0, j = 0;
    unsigned long buffer = 0;
    int bits = 0;
    
    while (i < inlen && j < outlen - 1) {
        buffer = (buffer << 8) | (unsigned char)instr[i++];
        bits += 8;
        
        while (bits >= 5 && j < outlen - 1) {
            outstr[j++] = base32_chars[(buffer >> (bits - 5)) & 0x1F];
            bits -= 5;
        }
    }
    
    if (bits > 0 && j < outlen - 1) {
        outstr[j++] = base32_chars[(buffer << (5 - bits)) & 0x1F];
    }
    
    outstr[j] = '\0';
    return j;
}

/************************************************************************
*  Subroutine: ads_base32_dec(instr, inlen, outstr, outlen)            *
*  Input:                                                               *
*    char *instr: Base32编码的字符串                                    *
*    unsigned long inlen: 输入字符串长度                                *
*    char *outstr: 输出的二进制数据                                    *
*    unsigned long outlen: 输出缓冲区长度                              *
*  Return:                                                              *
*    返回解码后的数据长度，失败返回0                                    *
*  Description:                                                         *
*    Base32解码，用于TOTP密钥                                           *
************************************************************************/
unsigned long ads_base32_dec(char *instr, unsigned long inlen, char *outstr, unsigned long outlen)
{
    if (!instr || !outstr) return 0;
    
    unsigned long i = 0, j = 0;
    unsigned long buffer = 0;
    int bits = 0;
    int val;
    
    while (i < inlen && j < outlen - 1) {
        val = base32_char_value(instr[i++]);
        if (val < 0) continue; // 跳过无效字符（如空格、换行等）
        
        buffer = (buffer << 5) | val;
        bits += 5;
        
        while (bits >= 8 && j < outlen - 1) {
            outstr[j++] = (buffer >> (bits - 8)) & 0xFF;
            bits -= 8;
        }
    }
    
    outstr[j] = '\0';
    return j;
}

