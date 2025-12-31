/*
 * adsbase64.c - Base64编码解码实现
 */

#include "adsenc.h"
#include <string.h>
#include <stdlib.h>

static const char base64_chars[] = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static const char base64_urlsafe_chars[] = 
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

static int base64_char_value(char c)
{
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+' || c == '-') return 62;
    if (c == '/' || c == '_') return 63;
    return -1;
}

unsigned long ads_base64_enc(char *instr, unsigned long inlen, char *outstr, unsigned long outlen)
{
    if (!instr || !outstr || outlen < (inlen + 2) / 3 * 4) return 0;
    
    unsigned long i = 0, j = 0;
    unsigned char a, b, c;
    
    while (i < inlen) {
        a = instr[i++];
        b = (i < inlen) ? instr[i++] : 0;
        c = (i < inlen) ? instr[i++] : 0;
        
        unsigned long triple = (a << 16) | (b << 8) | c;
        
        outstr[j++] = base64_chars[(triple >> 18) & 0x3F];
        outstr[j++] = base64_chars[(triple >> 12) & 0x3F];
        outstr[j++] = (i - 2 < inlen) ? base64_chars[(triple >> 6) & 0x3F] : '=';
        outstr[j++] = (i - 1 < inlen) ? base64_chars[triple & 0x3F] : '=';
    }
    
    outstr[j] = '\0';
    return j;
}

unsigned long ads_base64_dec(char *instr, unsigned long inlen, char *outstr, unsigned long outlen)
{
    if (!instr || !outstr) return 0;
    
    unsigned long i = 0, j = 0;
    unsigned char a, b, c, d;
    
    while (i < inlen && instr[i] != '=') {
        a = base64_char_value(instr[i++]);
        b = (i < inlen && instr[i] != '=') ? base64_char_value(instr[i++]) : 0;
        c = (i < inlen && instr[i] != '=') ? base64_char_value(instr[i++]) : 0;
        d = (i < inlen && instr[i] != '=') ? base64_char_value(instr[i++]) : 0;
        
        if (a == -1 || b == -1 || c == -1 || d == -1) return 0;
        
        unsigned long triple = (a << 18) | (b << 12) | (c << 6) | d;
        
        if (j < outlen) outstr[j++] = (triple >> 16) & 0xFF;
        if (j < outlen && instr[i-2] != '=') outstr[j++] = (triple >> 8) & 0xFF;
        if (j < outlen && instr[i-1] != '=') outstr[j++] = triple & 0xFF;
    }
    
    return j;
}

unsigned long ads_urlsafe_base64_enc(char *instr, unsigned long inlen, char *outstr, unsigned long outlen)
{
    if (!instr || !outstr || outlen < (inlen + 2) / 3 * 4) return 0;
    
    unsigned long i = 0, j = 0;
    unsigned char a, b, c;
    
    while (i < inlen) {
        a = instr[i++];
        b = (i < inlen) ? instr[i++] : 0;
        c = (i < inlen) ? instr[i++] : 0;
        
        unsigned long triple = (a << 16) | (b << 8) | c;
        
        outstr[j++] = base64_urlsafe_chars[(triple >> 18) & 0x3F];
        outstr[j++] = base64_urlsafe_chars[(triple >> 12) & 0x3F];
        outstr[j++] = (i - 2 < inlen) ? base64_urlsafe_chars[(triple >> 6) & 0x3F] : '=';
        outstr[j++] = (i - 1 < inlen) ? base64_urlsafe_chars[triple & 0x3F] : '=';
    }
    
    outstr[j] = '\0';
    return j;
}

unsigned long ads_urlsafe_base64_dec(char *instr, unsigned long inlen, char *outstr, unsigned long outlen)
{
    if (!instr || !outstr) return 0;
    
    unsigned long i = 0, j = 0;
    unsigned char a, b, c, d;
    
    while (i < inlen && instr[i] != '=') {
        a = base64_char_value(instr[i++]);
        b = (i < inlen && instr[i] != '=') ? base64_char_value(instr[i++]) : 0;
        c = (i < inlen && instr[i] != '=') ? base64_char_value(instr[i++]) : 0;
        d = (i < inlen && instr[i] != '=') ? base64_char_value(instr[i++]) : 0;
        
        if (a == -1 || b == -1 || c == -1 || d == -1) return 0;
        
        unsigned long triple = (a << 18) | (b << 12) | (c << 6) | d;
        
        if (j < outlen) outstr[j++] = (triple >> 16) & 0xFF;
        if (j < outlen && instr[i-2] != '=') outstr[j++] = (triple >> 8) & 0xFF;
        if (j < outlen && instr[i-1] != '=') outstr[j++] = triple & 0xFF;
    }
    
    return j;
}
