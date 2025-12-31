#ifndef _fn_auth_h
#define _fn_auth_h
#define BOOL int
#define TRUE  1
#define FALSE 0
#define MAX_VERICODE_NUM 20
//最多允许实名次数
#define MAX_FAIL_NUM 5 

#define VERICODE_USED 1
#define VERICODE_UNUSED 2
#define VERICODE_EXPIRE 3
#define USERSTATE_NORMAL 1
#define USERSTATE_UNNORMAL 2
#define REALNAME_FINISH 1
#define REALNAME_UNFINISH 2
#define REALNAME_UNVERIFY 3 
#define REALNAME_UNPASS 4
#define CARDTYPE_BAND 1
#define CARDTYPE_UNBAND 2
#define CARDTYPE_WRONG 3
#define LOGINSTATE_IN 1
#define LOGINSTATE_OUT 2
#define LOGINSTATE_OTH 3
#define STATUS_BAND 1
#define STATUS_UNBAND 2

/* 推广日期 */
#define BEGIN_DAYS "20150701"
#define END_DAYS   "20150931"
#define LEARN_AMOUNT 1000000 
#define RECOMMEND_AMOUNT   3000
#define COUPON_TYPE_LEARN 1
#define COUPON_TYPE_RECOMMEND 2
#define COUPON_TYPE_GIFT   3

/* 密码强度类型 */
enum EPassword
{
	ePassword_Unknown = 0,
	ePassword_Weak    = 1,
	ePassword_Middle  = 2,
	ePassword_Strong  = 3
};
/* 用户注册类型 */
enum EUserType {
	eUserType_Normal = 1,
	eUserType_Manager = 2
};
/* 用户登录状态 */
enum EUserState {
	eUserState_Normal  = 1,//帐号正常，已绑定手机或邮箱
	eUserState_UnNormal = 2, //帐号可以使用，但尚未绑定手机和邮箱
};

/* 用户登录表 */
struct ST_AUTH_USER    
{
    char uid[10+1];
    char syscode[8+1];
    char pwd[64+1];
    char pwd_tran[16+1];
    char country[10+1];
    char name[25+1];
    char mobile[20+1];
    char email[64+1];
    char card_no[32+1];
    int  user_type;
    int  state;
    int  truename_status;
    int  transpwd_status;
    int  mobile_status;
    int  email_status;
    int  card_status;
    int  answer_status;
    int  login_status;
    int  last_fail_num;
    int  last_fail_min;
    char last_fail_time[24+1];
    char last_fail_ip[32+1];
    char last_ip[32+1];
    char last_time[24+1];
    char loading_ip[32+1];
    char loading_time[24+1];
    char state_detail[32+1];
    char create_time[24+1];
    char modify_time[24+1];
};

/* 手机登陆对应表 */
struct ST_AUTH_USER_MOBILE 
{
	char mobile[20+1];
	char mobile_bak[60+1];
	int  chn_no;
	char uid[10+1];
	char uid_wx[10+1];
    char create_time[24+1];
    char modify_time[24+1];
};

/* EMAIL登陆对应表 */
struct ST_AUTH_USER_EMAIL
{
	char email[64+1];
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

/* 用户实名信息表*/
struct ST_AUTH_REAL_NAME
{
	char uid[10+1];
	char real_name[64+1];
	int  id_type;
	char id_no[64+1];
	char id_addr_a[128+1];
	char id_addr_b[128+1];
	int  sex;
	char birthday[32+1];
	char address[64+1];
	char hometown[64+1];
	char mobile[20+1];
	char phone[32+1];
	char email[64+1];
	int  fail_num;
	char create_time[24+1];
	char modify_time[24+1];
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

/* 用户推荐表 */
struct ST_CDH_AUTH_RECOMMEND
{
	char uid[10+1];
	char uid_rec[10+1];
	char mobile_rec[20+1];
	int  decide;
	int  state;	
	char create_time[24+1];	
	char actual_time[24+1];	
};

/* 银行卡绑定表 */
struct ST_AUTH_BIND_CARD
{
	char uid[10+1];	
	int  card_type;
	char card_no[32+1];
	char card_name[64+1];	
	char bank_branch_no[12+1];	
	char bank_branch_name[64+1];	
	char bank_no[3+1];	
	char bank_name[40+1];	
	char provice_no[2+1];	
	char provice_name[20+1];	
	char city_no[4+1];
	char city_name[64+1];	
	int  state;
	char create_time[24+1];	
	char modify_time[24+1];	
};

/* 用户优惠券表 */
struct ST_CDH_AUTH_COUPON
{
	char uid[10+1];	
	char uid_rec[10+1];	
	char coupon_no[16+1];
	long coupon_money;	
	int state;	
	char lose_date[8+1];	
	int coupon_type;
	char state_desc[64+1];
	char create_time[24+1];	
	char actual_time[24+1];	
};

#endif

