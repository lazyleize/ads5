#ifndef BIOSHASH_H_
#define BIOSHASH_H_

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EM_SOFT_SHA_PKG_ONLYONE             0       //哈希分包，仅有一包
#define EM_SOFT_SHA_PKG_START               1       //哈希分包，多个包中的开始包
#define EM_SOFT_SHA_PKG_MID                 2       //哈希分包，多个包中的中间包
#define EM_SOFT_SHA_PKG_END                 3       //哈希分包，多个包中的结束包

int dev_soft_md5(unsigned int group, unsigned int datalen, unsigned char* pdata, unsigned int* poutlen,
	unsigned char* poutdata);

int dev_soft_sha1(unsigned int mode, unsigned int datalen, unsigned char* pdata, unsigned int* poutlen,
	unsigned char* poutdata);

int dev_soft_sha224(unsigned int mode, unsigned int datalen, unsigned char* pdata, unsigned int* poutlen,
	unsigned char* poutdata);

int dev_soft_sha256(unsigned int mode, unsigned int datalen, unsigned char* pdata, unsigned int* poutlen,
	unsigned char* poutdata);

int dev_soft_sha384(unsigned int mode, unsigned int datalen, unsigned char* pdata, unsigned int* poutlen,
	unsigned char* poutdata);

int dev_soft_sha512(unsigned int mode, unsigned int datalen, unsigned char* pdata, unsigned int* poutlen,
	unsigned char* poutdata);

#endif



