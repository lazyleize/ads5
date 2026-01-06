#include "sha.h"

#define FUNCT0(x,y,z)   (((x) & (y)) | ((~x) & (z)))				//(0,19)
#define FUNCT1(x,y,z)   ((x) ^ (y) ^ (z))							//(20,39)
#define FUNCT2(x,y,z)   (((x) & (y)) | ((x) & (z)) | ((y) & (z)))	//(40,59)
#define FUNCT3(x,y,z)   ((x) ^ (y) ^ (z))							//(60,79)

#define ROTLEFT(a,b)   ((((a) << (b)) | ((a) >> (32 - (b)))))
#define DBL_INT_ADD(a,b,c) if ((a) > 0xffffffff - (c)) ++(b); (a) += (c); 

typedef struct
{
	unsigned char data[64];	//W值
	unsigned int datalen;	//运算时数据长度
	unsigned int bitlen[2];	//实际数据长度
	unsigned int state[5];	//H值
} SHA1_CTX;

static void internal_sha1_init(SHA1_CTX* ctx)
{
	/*Wi*/
	memset(ctx->data, 0x00, sizeof(ctx->data));

	/*参与计算的数据长度*/
	ctx->datalen = 0;

	/*实际的数据长度*/
	ctx->bitlen[0] = 0;
	ctx->bitlen[1] = 0;

	/*哈希初值*/
	ctx->state[0] = 0x67452301;
	ctx->state[1] = 0xefcdab89;
	ctx->state[2] = 0x98badcfe;
	ctx->state[3] = 0x10325476;
	ctx->state[4] = 0xc3d2e1f0;
}

static void internal_sha1_transform(SHA1_CTX* ctx, unsigned char data[])
{
	unsigned int index = 0;
	unsigned int temp = 0;

	unsigned int ST[5] = { 0 };
	unsigned int m[80] = { 0 };

	unsigned int  k[4] = { 0x5a827999, 0x6ed9eba1, 0x8f1bbcdc, 0xca62c1d6 };

	for (index = 0; index < 80; index++)
	{
		if (index < 16)
		{
			m[index] = ((unsigned int)(data[index * 4]) << 24) | ((unsigned int)(data[(index * 4) + 1]) << 16) |
				((unsigned int)(data[(index * 4) + 2]) << 8) | ((unsigned int)(data[(index * 4) + 3]));
		}
		else
		{
			m[index] = m[index - 3] ^ m[index - 8] ^ m[index - 14] ^ m[index - 16];
			m[index] = ROTLEFT(m[index], 1);
		}
	}

	memcpy((unsigned char*)ST, (unsigned char*)ctx->state, sizeof(ctx->state));

	for (index = 0; index < 80; index++)
	{
		switch (index / 20)
		{
		case 0:
			temp = FUNCT0(ST[1], ST[2], ST[3]) + k[0];
			break;
		case 1:
			temp = FUNCT1(ST[1], ST[2], ST[3]) + k[1];
			break;
		case 2:
			temp = FUNCT2(ST[1], ST[2], ST[3]) + k[2];
			break;
		case 3:
			temp = FUNCT3(ST[1], ST[2], ST[3]) + k[3];
			break;
		}
		temp += ROTLEFT(ST[0], 5) + ST[4] + m[index]; 	//这里就是上面生成的80个分组了

		ST[4] = ST[3];
		ST[3] = ST[2];
		ST[2] = ROTLEFT(ST[1], 30);   					//循环左移30位
		ST[1] = ST[0];
		ST[0] = temp;
	}

	ctx->state[0] += ST[0];
	ctx->state[1] += ST[1];
	ctx->state[2] += ST[2];
	ctx->state[3] += ST[3];
	ctx->state[4] += ST[4];

	memset((unsigned char*)k, 0x00, sizeof(k));
	memset((unsigned char*)m, 0x00, sizeof(m));
	memset((unsigned char*)ST, 0x00, sizeof(ST));
}

static void internal_sha1_update(SHA1_CTX* ctx, unsigned char data[], unsigned int len)
{
	unsigned int index = 0;

	for (index = 0; index < len; ++index)
	{
		ctx->data[ctx->datalen] = data[index];
		ctx->datalen++;
		if (ctx->datalen == 64)
		{
			internal_sha1_transform(ctx, ctx->data); //数据转换
			DBL_INT_ADD(ctx->bitlen[0], ctx->bitlen[1], 512);
			ctx->datalen = 0;
		}
	}
}

static void internal_sha1_final(SHA1_CTX* ctx, unsigned int* outlen, unsigned char hash[])
{
	unsigned int len = 0;
	unsigned int index = 0;

	len = ctx->datalen;

	// 填充缓冲区中剩余的所有数据。 
	if (ctx->datalen < 56)
	{
		ctx->data[len++] = 0x80;
		while (len < 56)
		{
			ctx->data[len++] = 0x00;
		}
	}
	else
	{
		ctx->data[len++] = 0x80;
		while (len < 64)
		{
			ctx->data[len++] = 0x00;
		}
		internal_sha1_transform(ctx, ctx->data);
		memset(ctx->data, 0, 56);
	}

	// 追加到填充的总消息长度（以位为单位）并进行转换。
	DBL_INT_ADD(ctx->bitlen[0], ctx->bitlen[1], ctx->datalen * 8);
	ctx->data[63] = ctx->bitlen[0];
	ctx->data[62] = ctx->bitlen[0] >> 8;
	ctx->data[61] = ctx->bitlen[0] >> 16;
	ctx->data[60] = ctx->bitlen[0] >> 24;
	ctx->data[59] = ctx->bitlen[1];
	ctx->data[58] = ctx->bitlen[1] >> 8;
	ctx->data[57] = ctx->bitlen[1] >> 16;
	ctx->data[56] = ctx->bitlen[1] >> 24;
	internal_sha1_transform(ctx, ctx->data);

	// 由于此实现使用小字节序字节排序，而SHA使用大字节序，因此在将最终状态复制到输出哈希时，反转所有字节。
	for (index = 0; index < 4; ++index)
	{
		hash[index] = (ctx->state[0] >> (24 - index * 8)) & 0x000000ff;
		hash[index + 4] = (ctx->state[1] >> (24 - index * 8)) & 0x000000ff;
		hash[index + 8] = (ctx->state[2] >> (24 - index * 8)) & 0x000000ff;
		hash[index + 12] = (ctx->state[3] >> (24 - index * 8)) & 0x000000ff;
		hash[index + 16] = (ctx->state[4] >> (24 - index * 8)) & 0x000000ff;
	}

	memset((unsigned char*)ctx, 0x00, sizeof(SHA1_CTX));
	*outlen = 20;
}

static int internal_algorithm_sha1(unsigned int mode, const unsigned char* message, unsigned int length, unsigned int* outlen, unsigned char* output)
{
	unsigned int index = 0;
	unsigned int group = 0;
	unsigned int region = 0;
	static SHA1_CTX ctx = { 0 };

	if ((mode == EM_SOFT_SHA_PKG_ONLYONE) || (mode == EM_SOFT_SHA_PKG_START))
	{
		internal_sha1_init(&ctx);
	}

	group = length / 64;
	region = length % 64;

	for (index = 0; index < group; index++)
	{
		internal_sha1_update(&ctx, (unsigned char*)&message[index * 64], 64);
	}

	if ((mode == EM_SOFT_SHA_PKG_ONLYONE) || (mode == EM_SOFT_SHA_PKG_END))
	{
		if (region != 0)
		{
			internal_sha1_update(&ctx, (unsigned char*)&message[index * 64], region);
		}

		internal_sha1_final(&ctx, outlen, output);
	}

	return 0;
}

/*****************************************************************************
 * 函 数 名  : dev_soft_sha1
 * 创 建 者  : pengpai
 * 创建日期  : 2021年9月22日
 * 函数功能  : 软算法SHA1运算
 * 输入参数  : unsigned int mode     			输入使用模式
			   unsigned int datalen      	输入明文长度
			   unsigned char *pdata      	输入明文数据
 * 输出参数  : unsigned int *poutlen     		输出密文长度
			   unsigned char *poutdata   	输出密文数据
 * 返 回 值  : int
 * 调用关系  :
 * 其    它  :

*****************************************************************************/
int dev_soft_sha1(unsigned int mode, unsigned int datalen, unsigned char* pdata, unsigned int* poutlen, unsigned char* poutdata)
{
	if ((mode & 0x03) > EM_SOFT_SHA_PKG_END)
	{
		return -6;
	}
	if ((datalen == 0) || (pdata == NULL))
	{
		return -6;
	}
	if ((poutlen == NULL) || (poutdata == NULL))
	{
		return -6;
	}

	return internal_algorithm_sha1((mode & 0x03), (const unsigned char*)pdata, datalen, poutlen, poutdata);
}


