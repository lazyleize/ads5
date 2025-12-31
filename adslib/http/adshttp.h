
#include <string.h>
#include <stdio.h>

#ifndef __HTTPLIB_H
#define __HTTPLIB_H

#define   E_FAIL         -1
#define   E_OK            0

#define HTTP_OK "200", "OK"
#define HTTP_PARTIAL "206", "Partial Content"
#define HTTP_REDIRECT "301", "Moved Permanently"
#define HTTP_BATREQUEST "400", "Bad Request"
#define HTTP_UNAUTHORIZED "401", "Unauthorized"
#define HTTP_FORBIDDEN "403", "Forbidden"
#define HTTP_NOTFOUND "404", "Not Found"
#define HTTP_ENTITYTOOLARGE "413", "Request Entity Too Large"
#define HTTP_INTERNALERROR "500", "Internal Server Error"
#define HTTP_NOTIMPLEMENTED "501", "Not Implemented"

/* 上传文件的最大长度 */
#define HTTP_FILE_MAXLEN 64 * 1024 * 1024
/* 内容的最大长度 */
#define HTTP_CONTENT_MAXLEN 8192
/* 编码方式 */
#define HTTP_ENCODING "GB2312"
/* URL等串的长度 */
#define HTTP_STR_LEN 1024
/* 认证方式 */
#define HTTP_AUTH_METH "Basic" /* Base64编码 */
/* 协议号 */
#define HTTP_PROT "HTTP/1.1"
/* FORM编码 */
#define HTTP_FORM_URL "application/x-www-form-urlencoded" /* 普通数据上传编码 */
#define HTTP_FORM_URL_LEN 33
#define HTTP_FORM_MUL "multipart/form-data" /* 多文件上传编码 */
#define HTTP_FORM_MUL_LEN 19
#define HTTP_FORM_MUL_BOUND "boundary="
#define HTTP_FORM_MUL_DATA "Content-Disposition: form-data"
#define HTTP_FORM_MUL_TYPE "Content-Type: application/octet-stream"
#define HTTP_FORM_MUL_DATA_LEN 30
#define HTTP_FORM_MUL_FILENAME "filename="
#define HTTP_FORM_MUL_FILENAME_LEN 9
#define HTTP_FORM_MUL_NAME "name="
#define HTTP_FORM_MUL_NAME_LEN 5

/* 对于请求ALA服务，转换服务名转发ALA */
#define APPS_ALAROUTER "ALAROUTER"

/* 对于请求SOAP服务，转换服务名SOAP_RPC_XXXX/SOAP_MSG_XXXX */
#define APPS_SOAP_RPC "SOAP_RPC_"
#define APPS_SOAP_MSG "SOAP_MSG_"

/* 默认当作SOAP服务的URL */
#define J2EE_SOAP_SERVLET "/soap/servlet"
#define J2EE_SOAP_LEN 13

#define J2EE_SOAP_RPC "/soap/servlet/rpcrouter"
#define J2EE_SOAP_MSG "/soap/servlet/messagerouter"

#ifdef __cplusplus
extern "C" {
#endif

/* 公用API */
extern void http_url_conv_str( char *, char * );
extern void http_set_timeout( int );

/* 服务端API */
extern int https_return( char *, char * );
extern int https_connection( void );
extern int https_recv_file( void );
extern int https_send_file( void );

/* 客户端API */
int ads_httpc_recvfile( char *, char *, char *, char *, char * );
int ads_httpc_sendfile( char *, char *, char *, char *, char * );

/*--------------------------------------------------------------------------
 * Function Name: ads_readhttp
 *        Desc: 按长度读取SOCK数据
 *        Desc: 描述符 数据缓存 缓存区大小 超时时间 报文头长度 报文体长度
 *--------------------------------------------------------------------------*/
int ads_readhttp(int fd, char *httpBuff, size_t iBuff, int iTimeOut, int *headLen, int *bodyLen);

/*--------------------------------------------------------------------------
 * Function Name: ads_sendhttp
 *        Desc: 发送HTTP数据
 *        Desc: 描述符 http头数据 http体数据 http体长度
 *        Desc: 返回发送http体数据长度
 *-------------------------------------------------------------------------*/
int ads_sendhttp(int fd, char *http_head, char *http_body, int bodylen);

#ifdef _cplusplus
}
#endif

#endif /* __HTTPLIB_H */
