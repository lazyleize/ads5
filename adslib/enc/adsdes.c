/*
 * adsdes.c - DES/3DES加密算法实现
 */

#include "adsenc.h"
#include <string.h>
#include <stdlib.h>
#include <time.h>

// 声明共享内存指针（如果可用）
// 如果链接时没有定义，使用弱符号默认值为 NULL
#ifdef __GNUC__
__attribute__((weak)) void *g_shmptr = NULL;
#else
extern void *g_shmptr;
// 如果链接时未定义，提供一个默认定义（某些编译器不支持弱符号）
// 这种情况下，需要在链接的程序中定义 g_shmptr，或者将其初始化为 NULL
#endif

// 声明密钥表结构（如果可用）
#ifndef _DB_STRU_H
struct T_ADSP_KEY {
    char  key_code[6+1];
    char  key_name[40+1];
    char  key_master[48+1];
    char  key1_id[1+1];
    char  key1[48+1];
    char  key2_id[1+1];
    char  key2[48+1];
    char  key3_id[1+1];
    char  key3[48+1];
    char  key4_id[1+1];
    char  key4[48+1];
    char  key5_id[1+1];
    char  key5[48+1];
    char  key6_id[1+1];
    char  key6[48+1];
};

struct X_MEM {
    int    t_chn;
    int    t_seq;
    int    t_key;
    int    t_tran;
    struct T_ADSP_KEY  x_adsp_key[300];
};
#endif

// 辅助函数：将十六进制字符串转换为字节
static int hex_to_bytes(char *hex_str, unsigned char *bytes, int max_bytes)
{
    int len = strlen(hex_str);
    if (len % 2 != 0 || len / 2 > max_bytes) return -1;
    
    int i;
    for (i = 0; i < len; i += 2) {
        char hex_byte[3] = {hex_str[i], hex_str[i+1], 0};
        bytes[i/2] = (unsigned char)strtol(hex_byte, NULL, 16);
    }
    return len / 2;
}

// DES内部函数
static void des_encrypt_block(unsigned char *block, unsigned char *key);
static void des_decrypt_block(unsigned char *block, unsigned char *key);
static void des_key_schedule(unsigned char *key, unsigned int *schedule);
static void des_round(unsigned int *left, unsigned int *right, unsigned int *key_schedule, int round);
static void des_ip(unsigned char *block, unsigned int *left, unsigned int *right);
static void des_fp(unsigned int *left, unsigned int *right, unsigned char *block);
static void des_f_function(unsigned int *right, unsigned int *key_schedule, int round);
static void des_expand(unsigned int right, unsigned int *expanded);
static void des_sbox(unsigned int *expanded);
static void des_permute(unsigned int *expanded);

// DES置换表
static const int IP[] = {
    58, 50, 42, 34, 26, 18, 10, 2,
    60, 52, 44, 36, 28, 20, 12, 4,
    62, 54, 46, 38, 30, 22, 14, 6,
    64, 56, 48, 40, 32, 24, 16, 8,
    57, 49, 41, 33, 25, 17, 9, 1,
    59, 51, 43, 35, 27, 19, 11, 3,
    61, 53, 45, 37, 29, 21, 13, 5,
    63, 55, 47, 39, 31, 23, 15, 7
};

static const int FP[] = {
    40, 8, 48, 16, 56, 24, 64, 32,
    39, 7, 47, 15, 55, 23, 63, 31,
    38, 6, 46, 14, 54, 22, 62, 30,
    37, 5, 45, 13, 53, 21, 61, 29,
    36, 4, 44, 12, 52, 20, 60, 28,
    35, 3, 43, 11, 51, 19, 59, 27,
    34, 2, 42, 10, 50, 18, 58, 26,
    33, 1, 41, 9, 49, 17, 57, 25
};

static const int PC1[] = {
    57, 49, 41, 33, 25, 17, 9,
    1, 58, 50, 42, 34, 26, 18,
    10, 2, 59, 51, 43, 35, 27,
    19, 11, 3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15,
    7, 62, 54, 46, 38, 30, 22,
    14, 6, 61, 53, 45, 37, 29,
    21, 13, 5, 28, 20, 12, 4
};

static const int PC2[] = {
    14, 17, 11, 24, 1, 5,
    3, 28, 15, 6, 21, 10,
    23, 19, 12, 4, 26, 8,
    16, 7, 27, 20, 13, 2,
    41, 52, 31, 37, 47, 55,
    30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53,
    46, 42, 50, 36, 29, 32
};

static const int E[] = {
    32, 1, 2, 3, 4, 5,
    4, 5, 6, 7, 8, 9,
    8, 9, 10, 11, 12, 13,
    12, 13, 14, 15, 16, 17,
    16, 17, 18, 19, 20, 21,
    20, 21, 22, 23, 24, 25,
    24, 25, 26, 27, 28, 29,
    28, 29, 30, 31, 32, 1
};

static const int P[] = {
    16, 7, 20, 21,
    29, 12, 28, 17,
    1, 15, 23, 26,
    5, 18, 31, 10,
    2, 8, 24, 14,
    32, 27, 3, 9,
    19, 13, 30, 6,
    22, 11, 4, 25
};

// DES 实现（使用真正的 DES 算法）
void ads_des(unsigned char *option, unsigned char *inkey, unsigned char *source, unsigned char *dest)
{
    if (!option || !inkey || !source || !dest) return;
    
    unsigned char block[8];
    memcpy(block, source, 8);
    
    if (*option == 'E') {
        des_encrypt_block(block, inkey);
    } else if (*option == 'D') {
        des_decrypt_block(block, inkey);
    }
    
    memcpy(dest, block, 8);
}

int ads_des_string(char *option, unsigned char *inkey, char *instr, int instrlen, char *outstr)
{
    if (!option || !inkey || !instr || !outstr) return -1;
    
    int outlen = ((instrlen + 7) / 8) * 8;
    unsigned char *temp = malloc(outlen);
    if (!temp) return -1;
    
    // 填充到8字节边界
    memcpy(temp, instr, instrlen);
    int i;
    for (i = instrlen; i < outlen; i++) {
        temp[i] = 0;
    }
    
    // 分块处理
    for (i = 0; i < outlen; i += 8) {
        ads_des(option, inkey, temp + i, (unsigned char*)outstr + i);
    }
    
    free(temp);
    return outlen;
}

int ads_3des_string(char *option, unsigned char *inkey, char *instr, int instrlen, char *outstr)
{
    if (!option || !inkey || !instr || !outstr) return -1;
    
    int outlen = ((instrlen + 7) / 8) * 8;
    unsigned char *temp = malloc(outlen);
    if (!temp) return -1;
    
    // 填充到8字节边界
    memcpy(temp, instr, instrlen);
    int i;
    for (i = instrlen; i < outlen; i++) {
        temp[i] = 0;
    }
    
    unsigned char key1[8], key2[8];
    memcpy(key1, inkey, 8);
    memcpy(key2, inkey + 8, 8);
    
    // 分块处理
    for (i = 0; i < outlen; i += 8) {
        if (*option == 'E') {
            ads_des("E", key1, temp + i, (unsigned char*)outstr + i);
            ads_des("D", key2, (unsigned char*)outstr + i, (unsigned char*)outstr + i);
            ads_des("E", key1, (unsigned char*)outstr + i, (unsigned char*)outstr + i);
        } else {
            ads_des("D", key1, temp + i, (unsigned char*)outstr + i);
            ads_des("E", key2, (unsigned char*)outstr + i, (unsigned char*)outstr + i);
            ads_des("D", key1, (unsigned char*)outstr + i, (unsigned char*)outstr + i);
        }
    }
    
    free(temp);
    return outlen;
}

int ads_des_idstr(char *option, int id, char *instr, int instrlen, char *outstr)
{
    if (!option || !instr || !outstr || id < 0 || id > 39) return -1;
    
    unsigned char key[8];
    int i;
    int found = 0;
    
    // id=0 时直接使用硬编码的密钥（从实际运行的库中提取）
    if (id == 0) {
        key[0] = 0x01;
        key[1] = 0x01;
        key[2] = 0x08;
        key[3] = 0x08;
        key[4] = 0x06;
        key[5] = 0x01;
        key[6] = 0x03;
        key[7] = 0x04;
        found = 1;
    }
    // 其他 id 尝试从共享内存的密钥表中读取密钥
    else if (g_shmptr != NULL) {
        struct X_MEM *shmptr = (struct X_MEM *)g_shmptr;
        char target_id = (char)(id + '0'); // id=1 -> '1', id=2 -> '2'
        
        // 遍历密钥表，查找匹配的密钥
        for (i = 0; i < shmptr->t_key && i < 300; i++) {
            struct T_ADSP_KEY *key_rec = &(shmptr->x_adsp_key[i]);
            char *key_hex = NULL;
            
            // 检查 key1_id 到 key6_id 是否匹配 target_id
            if (key_rec->key1_id[0] == target_id && key_rec->key1_id[0] != '\0') {
                key_hex = key_rec->key1;
            } else if (key_rec->key2_id[0] == target_id && key_rec->key2_id[0] != '\0') {
                key_hex = key_rec->key2;
            } else if (key_rec->key3_id[0] == target_id && key_rec->key3_id[0] != '\0') {
                key_hex = key_rec->key3;
            } else if (key_rec->key4_id[0] == target_id && key_rec->key4_id[0] != '\0') {
                key_hex = key_rec->key4;
            } else if (key_rec->key5_id[0] == target_id && key_rec->key5_id[0] != '\0') {
                key_hex = key_rec->key5;
            } else if (key_rec->key6_id[0] == target_id && key_rec->key6_id[0] != '\0') {
                key_hex = key_rec->key6;
            }
            
            if (key_hex != NULL && hex_to_bytes(key_hex, key, 8) == 8) {
                found = 1;
                break;
            }
        }
    }
    
    // 如果未找到密钥，使用简化的密钥生成方式（向后兼容）
    if (!found) {
        for (i = 0; i < 8; i++) {
            key[i] = (unsigned char)(id + i);
        }
    }
    
    return ads_des_string(option, key, instr, instrlen, outstr);
}

void ads_3des(unsigned char *option, unsigned char *inkey, unsigned char *source, unsigned char *dest)
{
    if (!option || !inkey || !source || !dest) return;
    
    unsigned char key1[8], key2[8];
    memcpy(key1, inkey, 8);
    memcpy(key2, inkey + 8, 8);
    
    if (*option == 'E') {
        ads_des("E", key1, source, dest);
        ads_des("D", key2, dest, dest);
        ads_des("E", key1, dest, dest);
    } else {
        ads_des("D", key1, source, dest);
        ads_des("E", key2, dest, dest);
        ads_des("D", key1, dest, dest);
    }
}

void ads_mac(unsigned char *mackey, unsigned char *source, unsigned char *outbuf)
{
    if (!mackey || !source || !outbuf) return;
    
    // 简化的MAC计算
    unsigned char block[8];
    memcpy(block, source, 8);
    
    int i, j;
    for (i = 8; i < strlen((char*)source); i += 8) {
        for (j = 0; j < 8; j++) {
            block[j] ^= source[i + j];
        }
    }
    
    ads_des("E", mackey, block, outbuf);
}

void ads_get_verifycode(char *verifycode)
{
    if (!verifycode) return;
    
    srand(time(NULL));
    int i;
    for (i = 0; i < 8; i++) {
        verifycode[i] = '0' + (rand() % 10);
    }
    verifycode[8] = '\0';
}

void ads_getnewkey(unsigned char *newkey, int len)
{
    if (!newkey || len <= 0) return;
    
    srand(time(NULL));
    int i;
    for (i = 0; i < len; i++) {
        int val = rand() % 16;
        newkey[i] = (val < 10) ? ('0' + val) : ('A' + val - 10);
    }
}

// DES 实现（参考 des.c）
// S盒定义
static const unsigned char Sfun_Tab[8][64] = {
    {14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7,
     0, 15, 7, 4, 14, 2, 13, 1, 10, 6, 12, 11, 9, 5, 3, 8,
     4, 1, 14, 8, 13, 6, 2, 11, 15, 12, 9, 7, 3, 10, 5, 0,
     15, 12, 8, 2, 4, 9, 1, 7, 5, 11, 3, 14, 10, 0, 6, 13},
    {15, 1, 8, 14, 6, 11, 3, 4, 9, 7, 2, 13, 12, 0, 5, 10,
     3, 13, 4, 7, 15, 2, 8, 14, 12, 0, 1, 10, 6, 9, 11, 5,
     0, 14, 7, 11, 10, 4, 13, 1, 5, 8, 12, 6, 9, 3, 2, 15,
     13, 8, 10, 1, 3, 15, 4, 2, 11, 6, 7, 12, 0, 5, 14, 9},
    {10, 0, 9, 14, 6, 3, 15, 5, 1, 13, 12, 7, 11, 4, 2, 8,
     13, 7, 0, 9, 3, 4, 6, 10, 2, 8, 5, 14, 12, 11, 15, 1,
     13, 6, 4, 9, 8, 15, 3, 0, 11, 1, 2, 12, 5, 10, 14, 7,
     1, 10, 13, 0, 6, 9, 8, 7, 4, 15, 14, 3, 11, 5, 2, 12},
    {7, 13, 14, 3, 0, 6, 9, 10, 1, 2, 8, 5, 11, 12, 4, 15,
     13, 8, 11, 5, 6, 15, 0, 3, 4, 7, 2, 12, 1, 10, 14, 9,
     10, 6, 9, 0, 12, 11, 7, 13, 15, 1, 3, 14, 5, 2, 8, 4,
     3, 15, 0, 6, 10, 1, 13, 8, 9, 4, 5, 11, 12, 7, 2, 14},
    {2, 12, 4, 1, 7, 10, 11, 6, 8, 5, 3, 15, 13, 0, 14, 9,
     14, 11, 2, 12, 4, 7, 13, 1, 5, 0, 15, 10, 3, 9, 8, 6,
     4, 2, 1, 11, 10, 13, 7, 8, 15, 9, 12, 5, 6, 3, 0, 14,
     11, 8, 12, 7, 1, 14, 2, 13, 6, 15, 0, 9, 10, 4, 5, 3},
    {12, 1, 10, 15, 9, 2, 6, 8, 0, 13, 3, 4, 14, 7, 5, 11,
     10, 15, 4, 2, 7, 12, 9, 5, 6, 1, 13, 14, 0, 11, 3, 8,
     9, 14, 15, 5, 2, 8, 12, 3, 7, 0, 4, 10, 1, 13, 11, 6,
     4, 3, 2, 12, 9, 5, 15, 10, 11, 14, 1, 7, 6, 0, 8, 13},
    {4, 11, 2, 14, 15, 0, 8, 13, 3, 12, 9, 7, 5, 10, 6, 1,
     13, 0, 11, 7, 4, 9, 1, 10, 14, 3, 5, 12, 2, 15, 8, 6,
     1, 4, 11, 13, 12, 3, 7, 14, 10, 15, 6, 8, 0, 5, 9, 2,
     6, 11, 13, 8, 1, 4, 10, 7, 9, 5, 0, 15, 14, 2, 3, 12},
    {13, 2, 8, 4, 6, 15, 11, 1, 10, 9, 3, 14, 5, 0, 12, 7,
     1, 15, 13, 8, 10, 3, 7, 4, 12, 5, 6, 11, 0, 14, 9, 2,
     7, 11, 4, 1, 9, 12, 14, 2, 0, 6, 10, 13, 15, 3, 5, 8,
     2, 1, 14, 7, 4, 10, 8, 13, 15, 12, 9, 0, 3, 5, 6, 11}
};

// DES 辅助函数（从 des.c 移植）
static void DoFirstChange(unsigned char *s)
{
    unsigned char i, j;
    unsigned char t[8];
    for (i = 0; i < 8; ++i) t[i] = 0;
    for (i = 0; i < 8; ++i) {
        for (j = 0; j < 8; ++j) {
            t[7 - j] |= ((s[i] >> j) & 0x01) << i;
        }
    }
    for (i = 0; i < 4; ++i) {
        s[i] = t[2 * i + 1];
        s[i + 4] = t[2 * i];
    }
}

static void DoKey(unsigned char *s, unsigned char *C, unsigned char *D)
{
    unsigned char i, j;
    unsigned char t[8];
    for (i = 0; i < 8; ++i) t[i] = 0;
    for (i = 0; i < 8; ++i) {
        for (j = 0; j < 8; ++j) {
            t[7 - j] |= ((s[i] & (0x01 << j)) >> j) << i;
        }
    }
    for (i = 0; i < 4; i++) {
        C[i] = t[i];
        D[i] = t[6 - i];
    }
    C[3] &= 0xf0;
    D[3] = (D[3] & 0x0f) << 4;
}

static void DoLeft(unsigned char *s, short n)
{
    unsigned char L, t, i;
    L = 0xff << (8 - n);
    t = (s[0] & L) >> 4;
    s[3] |= t;
    for (i = 0; i < 3; i++) {
        s[i] = s[i] << n;
        t = (s[i + 1] & L) >> (8 - n);
        s[i] |= t;
    }
    s[3] = s[3] << n;
}

static void DoRight(unsigned char *s, short n)
{
    unsigned char i, l, l1;
    for (i = 0; i < n; ++i) {
        l = s[0] & 1;
        s[0] >>= 1;
        l1 = s[1] & 1;
        s[1] >>= 1;
        s[1] |= (l << 7);
        l = s[2] & 1;
        s[2] >>= 1;
        s[2] |= (l1 << 7);
        s[3] >>= 1;
        s[3] |= (l << 7);
        if ((s[3] & 0xf) != 0) {
            s[0] |= 0x80;
            s[3] &= 0xf0;
        }
    }
}

static void SetKey(unsigned char encrypt, unsigned char *C, unsigned char *D, short n, unsigned char *K)
{
    unsigned char i;
    for (i = 0; i < 6; ++i) K[i] = 0;
    if (encrypt) {
        DoLeft(C, n);
        DoLeft(D, n);
    }
    K[0] = ((C[1] & 4) << 5) | ((C[2] & 0X80) >> 1) | (C[1] & 0X20) | ((C[2] & 1) << 4) |
           ((C[0] & 0X80) >> 4) | ((C[0] & 8) >> 1) | ((C[0] & 0X20) >> 4) | ((C[3] & 0X10) >> 4);
    K[1] = ((C[1] & 2) << 6) | ((C[0] & 4) << 4) | ((C[2] & 8) << 2) | ((C[1] & 0X40) >> 2) |
           ((C[2] & 2) << 2) | ((C[2] & 0x20) >> 3) | ((C[1] & 0X10) >> 3) | ((C[0] & 0X10) >> 4);
    K[2] = ((C[3] & 0x40) << 1) | ((C[0] & 0X01) << 6) | ((C[1] & 0X01) << 5) | ((C[0] & 2) << 3) |
           ((C[3] & 0X20) >> 2) | ((C[2] & 0x10) >> 2) | ((C[1] & 0X08) >> 2) | ((C[0] & 0X40) >> 6);
    K[3] = ((D[1] & 0x08) << 4) | ((D[2] & 0X01) << 6) | (D[0] & 0X20) | ((D[1] & 0x80) >> 3) |
           ((D[2] & 0X20) >> 2) | ((D[3] & 0x20) >> 3) | ((D[0] & 0X40) >> 5) | ((D[1] & 0X10) >> 4);
    K[4] = ((D[2] & 0x02) << 6) | ((D[2] & 0X80) >> 1) | ((D[0] & 0X08) << 2) | (D[2] & 0x10) |
           ((D[1] & 0X01) << 3) | ((D[2] & 0x08) >> 1) | ((D[1] & 0X20) >> 4) | ((D[3] & 0X10) >> 4);
    K[5] = ((D[0] & 0x04) << 5) | ((D[3] & 0X80) >> 1) | ((D[2] & 0X40) >> 1) | ((D[1] & 0x04) << 2) |
           ((D[2] & 0X04) << 1) | ((D[0] & 0x01) << 2) | ((D[0] & 0X80) >> 6) | ((D[0] & 0X10) >> 4);
    if (!encrypt) {
        DoRight(C, n);
        DoRight(D, n);
    }
}

static void E_expand(unsigned char *s, unsigned char *r)
{
    r[0] = ((s[3] & 0x01) << 7) | ((s[0] & 0xf8) >> 1) | ((s[0] & 0x18) >> 3);
    r[1] = ((s[0] & 0x07) << 5) | ((s[0] & 0x01) << 3) | ((s[1] & 0x80) >> 3) | ((s[1] & 0xe0) >> 5);
    r[2] = ((s[1] & 0x18) << 3) | ((s[1] & 0x1f) << 1) | ((s[2] & 0x80) >> 7);
    r[3] = ((s[1] & 0x01) << 7) | ((s[2] & 0xf8) >> 1) | ((s[2] & 0x18) >> 3);
    r[4] = ((s[2] & 0x07) << 5) | ((s[2] & 0x01) << 3) | ((s[3] & 0x80) >> 3) | ((s[3] & 0xe0) >> 5);
    r[5] = ((s[3] & 0x18) << 3) | ((s[3] & 0x1f) << 1) | ((s[0] & 0x80) >> 7);
}

static void P_chang(unsigned char *s)
{
    unsigned char i;
    unsigned char t[4];
    t[0] = ((s[1] & 0x01) << 7) | ((s[0] & 0x02) << 5) | ((s[2] & 0x10) << 1) | ((s[2] & 0x08) << 1) |
           (s[3] & 0x08) | ((s[1] & 0x10) >> 2) | ((s[3] & 0x10) >> 3) | ((s[2] & 0x80) >> 7);
    t[1] = (s[0] & 0x80) | ((s[1] & 0x02) << 5) | ((s[2] & 0x02) << 4) | ((s[3] & 0x40) >> 2) |
           (s[0] & 0x08) | ((s[2] & 0x40) >> 4) | (s[3] & 0x02) | ((s[1] & 0x40) >> 6);
    t[2] = ((s[0] & 0x40) << 1) | ((s[0] & 0x01) << 6) | ((s[2] & 0x01) << 5) | ((s[1] & 0x04) << 2) |
           ((s[3] & 0x01) << 3) | ((s[3] & 0x20) >> 3) | ((s[0] & 0x20) >> 4) | ((s[1] & 0x80) >> 7);
    t[3] = ((s[2] & 0x20) << 2) | ((s[1] & 0x08) << 3) | ((s[3] & 0x04) << 3) | ((s[0] & 0x04) << 2) |
           ((s[2] & 0x04) << 1) | ((s[1] & 0x20) >> 3) | ((s[0] & 0x10) >> 3) | ((s[3] & 0x80) >> 7);
    for (i = 0; i < 4; ++i) s[i] = t[i];
}

static unsigned char Find_S(unsigned char *s, short ns)
{
    unsigned char col, num, index = 0;
    if (ns == 1 || ns == 5) {
        col = ((s[0] & 0x80) >> 6) | ((s[0] & 0x04) >> 2);
        num = (s[0] & 0x78) >> 3;
        index = col * 16 + num;
    }
    if (ns == 2 || ns == 6) {
        col = (s[0] & 0x02) | ((s[1] & 0x10) >> 4);
        num = ((s[0] & 0x01) << 3) | ((s[1] & 0xe0) >> 5);
        index = col * 16 + num;
    }
    if (ns == 3 || ns == 7) {
        col = ((s[1] & 0x08) >> 2) | ((s[2] & 0x40) >> 6);
        num = ((s[1] & 0x07) << 1) | ((s[2] & 0x80) >> 7);
        index = col * 16 + num;
    }
    if (ns == 4 || ns == 8) {
        col = ((s[2] & 0x20) >> 4) | (s[2] & 0x01);
        num = ((s[2] & 0x1e) >> 1);
        index = col * 16 + num;
    }
    return Sfun_Tab[ns - 1][index];
}

static void f_fun(unsigned char *R, unsigned char *K, unsigned char *m)
{
    unsigned char i;
    unsigned char t[6];
    E_expand(R, t);
    for (i = 0; i < 6; ++i) t[i] ^= K[i];
    m[0] = (Find_S(t, 1) << 4) | Find_S(t, 2);
    m[1] = (Find_S(t, 3) << 4) | Find_S(t, 4);
    m[2] = (Find_S(t + 3, 5) << 4) | Find_S(t + 3, 6);
    m[3] = (Find_S(t + 3, 7) << 4) | Find_S(t + 3, 8);
    P_chang(m);
}

// 真正的 DES 单块加密/解密（从 des.c 移植）
static void des_single(unsigned char encrypt, unsigned char *datat, unsigned char *keyt)
{
    unsigned char i, j;
    unsigned char en_loop[16] = {1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1};
    unsigned char de_loop[16] = {1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1, 1};
    unsigned char C0[4], D0[4], K[6];
    unsigned char *L, *R, c;
    unsigned char s1[9], s2[9], t[8], tx1[4], t2[6];
    
    for (i = 0; i < 8; ++i) {
        s1[i] = datat[i];
        s2[i] = keyt[i];
    }
    s1[8] = 0;
    s2[8] = 0;
    DoFirstChange(s1);
    L = s1;
    R = s1 + 4;
    DoKey(s2, C0, D0);
    for (i = 0; i < 16; ++i) {
        if (encrypt) {
            SetKey(encrypt, C0, D0, en_loop[i], K);
        } else {
            SetKey(encrypt, C0, D0, de_loop[i], K);
        }
        
        f_fun(R, K, t);
        
        E_expand(R, t2);
        for (j = 0; j < 6; ++j) {
            t2[j] ^= K[j];
        }
        
        tx1[0] = (Find_S(t2, 1) << 4) | Find_S(t2, 2);
        tx1[1] = (Find_S(t2, 3) << 4) | Find_S(t2, 4);
        tx1[2] = (Find_S(t2 + 3, 5) << 4) | Find_S(t2 + 3, 6);
        tx1[3] = (Find_S(t2 + 3, 7) << 4) | Find_S(t2 + 3, 8);
        P_chang(tx1);
        
        for (j = 0; j < 4; ++j) {
            tx1[j] ^= L[j];
            L[j] = R[j];
            R[j] = tx1[j];
        }
    }
    for (i = 0; i < 4; ++i) {
        c = R[i];
        s1[i + 4] = L[i];
        s1[i] = c;
    }
    
    for (i = 0; i < 8; ++i) t[i] = 0;
    for (i = 0; i < 8; ++i) {
        for (j = 0; j < 4; ++j) {
            t[i] |= ((s1[j] << (7 - i)) & 0x80) >> (2 * j + 1);
            t[i] |= ((s1[j + 4] << (7 - i)) & 0x80) >> (2 * j);
        }
    }
    for (i = 0; i < 8; ++i) {
        datat[i] = t[i];
    }
}

// DES 加密/解密块函数
static void des_encrypt_block(unsigned char *block, unsigned char *key)
{
    des_single(1, block, key);
}

static void des_decrypt_block(unsigned char *block, unsigned char *key)
{
    des_single(0, block, key);
}

// 其他辅助函数
int ads_enakey(unsigned char *inbuf, unsigned char *outbuf)
{
    if (!inbuf || !outbuf) return -1;
    
    // 简化的异或加密
    int i;
    for (i = 0; i < 8; i++) {
        outbuf[i] = inbuf[i] ^ inbuf[i + 8];
    }
    return 0;
}

int ads_enc_masterkey(unsigned char *inkey, unsigned char *encrykey, unsigned char *outkey)
{
    if (!inkey || !encrykey || !outkey) return -1;
    
    // 简化的主密钥加密
    int i;
    for (i = 0; i < 8; i++) {
        outkey[i] = inkey[i] ^ encrykey[i];
    }
    return 0;
}

int ads_dec_masterkey(unsigned char *inkey, unsigned char *encrykey, unsigned char *outkey)
{
    return ads_enc_masterkey(inkey, encrykey, outkey);
}

int ads_enc_pinkey(unsigned char *inkey, unsigned char *encrykey, unsigned char *enAkey, unsigned char *outkey)
{
    if (!inkey || !encrykey || !enAkey || !outkey) return -1;
    
    // 简化的PIN密钥加密
    int i;
    for (i = 0; i < 8; i++) {
        outkey[i] = inkey[i] ^ encrykey[i] ^ enAkey[i];
    }
    return 0;
}

int ads_dec_pinkey(unsigned char *inkey, unsigned char *encrykey, unsigned char *enAkey, unsigned char *outkey)
{
    return ads_enc_pinkey(inkey, encrykey, enAkey, outkey);
}
