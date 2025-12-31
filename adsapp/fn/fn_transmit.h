#ifndef _fn_transmit_h
#define _fn_transmit_h

#define check_in(NAME,MSG)  if (strlen(NAME) < 1) \
                            { \
                               strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);\
                               sprintf(g_hostio.pub_errmsg,"数据域[%s]不能为空，请输入%s！",#NAME,MSG);\
                               err_msg("[%s:%d][%s] ", __FILE__ , __LINE__ , g_hostio.pub_errmsg);\
                               return (-1);\
                            }

#endif