#ifndef _comm_db_struct
#define _comm_db_struct

#define SELECT1 1

/* 手机登陆对应表 */
struct ST_AUTH_USER_MOBILE
{
    char mobile[20+1];
    char mobile_bak[60+1];
    char uid[10+1];
    char create_time[24+1];
};

/* EMAIL登陆对应表 */
struct ST_AUTH_USER_EMAIL
{
    char email[64+1];
    char email_bak[128+1];
    char uid[10+1];
    char create_time[24+1];
};

/* 会员名登录对应表*/
struct ST_AUTH_USER_NAME
{
    char name[25+1];
    char name_bak[60+1];
    char uid[10+1];
    char create_time[24+1];
};

/* 手机验证码表 */
struct ST_AUTH_USER_VERICODE {
	char uid[10+1];
	char mobile[20+1];
	int  total;
	char verify_code[6+1];
	int  state;
	int  last_fail_num;
	int  last_fail_min; 
	char last_fail_time[24+1];
	char last_time[24+1];
	char modify_time[24+1];
};
#endif
