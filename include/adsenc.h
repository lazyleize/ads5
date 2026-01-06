
#ifndef _ADSENC_H
#define _ADSENC_H

#ifdef __cplusplus
extern "C" {
#endif

/*BASE64 编码*/
unsigned long ads_base64_enc(char *instr,unsigned long inlen, char *outstr, unsigned long outlen);

/*BASE64 解码*/
unsigned long ads_base64_dec(char *instr,unsigned long inlen,char *outstr,unsigned long outlen);

/*BASE64 URLSAFE 编码*/
unsigned long ads_urlsafe_base64_enc(char *instr,unsigned long inlen, char *outstr, unsigned long outlen);

/*BASE64 URLSAFE 解码*/
unsigned long ads_urlsafe_base64_dec(char *instr,unsigned long inlen,char *outstr,unsigned long outlen);

/*MD5 计算内存的16位散列值*/
char* ads_md5string(char *instr,unsigned int inlen,unsigned char *outstr);

/*MD5 计算文件的16位散列值*/
char* ads_md5file(char* infilename,unsigned char *outstr);

/************************************************************************
*  Subroutine: ads_des(option, inkey, source, dest)                     * 
*  Input:                                                               *
*    unsigned char *option : 选项("D":解密; "E":加密)                   *
*    unsigned char *inkey : 密钥(8位)                                   *
*    unsigned char *source : 输入串(8位)                                *
*    unsigned char *dest : 输出串(8位)                                  *
*  Return:                                                              *
*    无                                                                 *    
*  Description:                                                         *
*    DES 算法                                                           *
************************************************************************/
void ads_des(unsigned char *option, unsigned char *inkey, unsigned char *source, unsigned char *dest);

/************************************************************************
*  Subroutine: ads_des_string(option, inkey, instr, instrlen, dest)     *
*  Input:                                                               *
*    unsigned char *option : 选项("D":解密; "E":加密)                   *
*    unsigned char *inkey : 密钥(8位)                                   *
*    unsigned char *instr : 输入串                                      *
*    unsigned char *instrlen : 输入串长度                               *
*    unsigned char *dest : 输出串 大于输入串长度  ((sourcelen/8)+1)*8   *
*  Return:                                                              *
*    返回dest字符串长度                                                 *    
*  Description:                                                         *
*    DES算法 对字符串加密解密                                           *
************************************************************************/
int ads_des_string(char *option,unsigned char *inkey,char *instr,int instrlen,char *outstr);

/************************************************************************
*  Subroutine: ads_3des_string(option, inkey, instr, instrlen, dest)    *
*  Input:                                                               *
*    unsigned char *option : 选项("D":解密; "E":加密)                   *
*    unsigned char *inkey : 密钥(8位)                                   *
*    unsigned char *instr : 输入串                                      *
*    unsigned char *instrlen : 输入串长度                               *
*    unsigned char *dest : 输出串 大于输入串长度  ((sourcelen/8)+1)*8   *
*  Return:                                                              *
*    返回dest字符串长度                                                 *    
*  Description:                                                         *
*    3DES算法 对字符串加密解密                                           *
************************************************************************/
int ads_3des_string(char *option,unsigned char *inkey,char *instr,int instrlen,char *outstr);

/************************************************************************
*  Subroutine: ads_des_idstr(option, id, source, sourcelen, dest)       *
*  Input:                                                               *
*    unsigned char *option : 选项("D":解密; "E":加密)                   *
*    unsigned char *id     : 支持(0-39)个选项加解密 0登录密码 1交易密码 *
*    unsigned char *source : 输入串                                     *
*    unsigned char *dest   : 输出串 大于输入串长度  ((sourcelen/8)+1)*8 *
*  Return:                                                              *
*    返回dest字符串长度  返回-1是错误                                   *    
*  Description:                                                         *
*    DES算法 对字符串加密解密                                           *
************************************************************************/
int ads_des_idstr(char *option,int id,char *instr,int instrlen,char *outstr);

/*把16进制的inbuf压缩成字节后，再加密*/
/*inbuf是16位，outkey是8位*/
/*功能：传入16位16进制明文，异或加密为密文*/
int ads_enakey(unsigned char *inbuf,unsigned char *outbuf);

/*把16进制的inkey压缩成字节后，8位主密钥解密,再用此主密钥加密inkey*/
/*主密钥8位，outkey也是8位*/
/*功能：传入16位16进制明inkey,8位已异或加密的主密钥,输出主密钥DES加密的密钥 8位*/
int ads_enc_masterkey(unsigned char *inkey,unsigned char *encrykey,unsigned char *outkey);

/*encrykey或解密,再用它DES解密inkey*/
/*功能：传入8位DES加密的密文inkey,8位已异或加密的主密钥encrykey*/
/*功能：主密钥DES解密密钥inkey*/
int ads_dec_masterkey(unsigned char * inkey,unsigned char *encrykey,unsigned char *outkey);

/*enAkey解密,再用它DES解密encrykey,16位的inkey压缩为8位,再用已解密的encrykey加密inkey*/
/*功能：传入16位16进制明inkey,8位已DES加密的PIN密钥，8位已异或加密的主密钥enAkey*/
/*功能：主密钥先DES解密PIN密钥，再用PIN密钥加密inkey*/
int ads_enc_pinkey(unsigned char *inkey,unsigned char *encrykey,unsigned char *enAkey,unsigned char *outkey);
        
/*enAkey解密,再用它DES解密encrykey,用已解密的encrykey解密inkey*/
/*功能：传入8位的密文inkey,8位已DES加密的PIN密钥，8位已异或加密的主密钥enAkey*/
/*功能：主密钥先DES解密PIN密钥，再用PIN密钥解密inkey*/
int ads_dec_pinkey(unsigned char * inkey,unsigned char *encrykey,unsigned char *enAkey,unsigned char *outkey);

/************************************************************************
*  Subroutine: ads_get_verifycode(verifycode)                           *
*  Input:                                                               *
*    char *verifycode: 生成的8位随机数                                  *
*  Return:                                                              *
*    无                                                                 *
*  Description:                                                         *
*    随机生成一个8位的随机数字                                          *
************************************************************************/
void ads_get_verifycode(char *verifycode);

/************************************************************************
*  Subroutine: ads_getnewkey(unsigned char *newkey, int len)            *
*  Input:                                                               *
*    unsigned char *newkey : 随机产生的key                              *
*    int len : key的长度                                                *
*  Return:                                                              *
*    无                                                                 *
*  Description:                                                         *
*    随机产生一个key                                                    *
*    key内容为: '0'-'9','A'-'F'                                         *
************************************************************************/
void ads_getnewkey(unsigned char *newkey, int len);

/************************************************************************
*  Subroutine: ads_mac(mackey, source, outbuf)                          *
*  Input:                                                               *
*    unsigned char *mackey : 用于加密的密钥(8位)(解密过的)              *
*    unsigned char *source : 被加密的字符串(长度为8的倍数)              *
*    unsigned char *outbuf : 生成的加密BLOCK(8位)                       *
*  Return:                                                              *
*    无                                                                 *
*  Description:                                                         *
*    生成一个加密的BLOCK                                                *
************************************************************************/
void ads_mac(unsigned char *mackey, unsigned char *source, unsigned char *outbuf);

/************************************************************************
*  Subroutine: ads_3des(option, inkey, source, dest)                    *
*  Input:                                                               *
*    unsigned char *option : 选项("D":解密; "E":加密)                   *
*    unsigned char *inkey : 密钥(16位)                                  *
*    unsigned char *source : 输入串(8位)                                *
*    unsigned char *dest : 输出串(8位)                                  *
*  Return:                                                              *
*    无                                                                 *    
*  Description:                                                         *
*    3DES 算法                                                          *
************************************************************************/
void ads_3des(unsigned char *option, unsigned char *inkey, unsigned char *source, unsigned char *dest);

/************************************************************************
*  Subroutine: ads_sha1string(const unsigned char *instr,               * 
*                          int inlen, unsigned char digest)             *
*  Input:                                                               *
*    unsigned char *instr: 待摘要字符串                                 *
*    int inlen     *inlen: 字符串长度                                   *
*    unsigned char digest: 字符串摘要                                   *
*  Return:                                                              *
*     成功返回0 失败-1                                                  *
*  Description:                                                         *
*    生成一个长度20字符串摘要                                           *
************************************************************************/
int ads_sha1string(const unsigned char *instr, int inlen, unsigned char *digest);

/************************************************************************
*  Subroutine: ads_sha1string(char *infilename,unsigned char *digest    *
*  Input:                                                               *
*    char *infilename    : 待摘要文件                                   *
*    unsigned char digest: 字符串摘要                                   *
*  Return:                                                              *
*     成功返回0 失败-1                                                  *
*  Description:                                                         *
*    生成一个长度20字符串摘要                                           *
************************************************************************/
int ads_sha1file(char *infilename, unsigned char *digest);

/************************************************************************
*  Subroutine: ads_hmac_sha1(key, keylen, data, datalen, digest)         *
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
                  unsigned char *digest);

/*BASE32 编码*/
unsigned long ads_base32_enc(char *instr, unsigned long inlen, char *outstr, unsigned long outlen);

/*BASE32 解码*/
unsigned long ads_base32_dec(char *instr, unsigned long inlen, char *outstr, unsigned long outlen);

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
                       long time_step, int digits);

/************************************************************************
*  Subroutine: ads_totp_verify(secret, secretlen, token, time_step,     *
*                             digits, window)                           *
*  Input:                                                               *
*    const unsigned char *secret: TOTP密钥(二进制)                    *
*    int secretlen: 密钥长度                                           *
*    long token: 待验证的动态码                                        *
*    long time_step: 时间步长(秒)，通常为30                            *
*    int digits: 动态码位数，通常为6                                    *
*    int window: 时间窗口容差(步数)，通常为1                           *
*  Return:                                                              *
*    验证成功返回0，失败返回-1                                         *
*  Description:                                                         *
*    验证TOTP动态码，兼容Google Authenticator                          *
*    允许在时间窗口内验证（容错时间偏差）                              *
************************************************************************/
int ads_totp_verify(const unsigned char *secret, int secretlen, 
                   long token, long time_step, int digits, int window);

#ifdef __cplusplus
}
#endif
#endif
