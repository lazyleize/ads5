#ifndef _db_stru
#define _db_stru
#include "dataconst.h"

/*---JiaYeHui---20120412---add---*/
struct T_ADSP_SYS /*系统参数表*/
{
    char  adsp_no[20+1];    /*系统编号*/
    char  adsp_name[60+1];  /*系统名称*/
    char  adsp_stat[1+1];   /*系统状态*/
    char  adsp_date[8+1];   /*系统时间*/
    char  clear_date[8+1];  /*清算日期*/
    char  act_date[8+1];    /*账务日期*/
    int   dayend_flag;      /*日终步骤*/
    char  dayend_date[8+1]; /*下次日终日期*/
    char  dayend_time[6+1]; /*下次日终时间*/
    int   dayend_sec;       /*下次日终间隔秒数*/
    int   file_len;         /*文件限制数*/
    int   chk_keep;         /*临时文件保留天数*/
    char  rmrk[32+1];       /*备注*/
};

/*---JiaYeHui---20120413---add---*/
struct T_ADSP_CHN         /*系统渠道表*/
{
    char  chn_no[6+1];    /*渠道编号*/
    char  chn_name[40+1]; /*渠道名称*/
    char  chn_stat[1+1];  /*渠道状态*/
    char  mng_brch[9+1];  /*管理机构*/
    char  vteller[12+1];  /*虚拟柜员*/
    char  vterm[5+1];     /*虚拟终端*/
    char  beg_time[6+1];  /*开始时间*/
    char  end_time[6+1];  /*结束时间*/
    int   tx_off;         /*交易码偏移位*/
    int   tx_len;         /*交易码长度*/
    int   ex_tx_off;      /*扩展交易码偏移位*/
    int   ex_tx_len;      /*扩展交易码长度*/
    char  act_no1[35+1];  /*账号1*/
    char  act_no2[35+1];  /*账号2*/
    char  act_no3[35+1];  /*账号3*/
    char  rmrk[32+1];     /*备注*/
};

/*---JiaYeHui---20120418---add---*/
struct T_ADSP_SEQ         /*系统流水表*/
{
    int   id;             /*流水号ID*/
    char  id_name[40+1];  /*ID名称*/
    char  seq_date[8+1];  /*流水日期*/
    int   seq_no;         /*流水号*/
    int   seq_min;        /*最小流水号*/
    int   seq_max;        /*最大流水号*/
    int   seq_step;       /*步长*/
};

/*---JiaYeHui---20120418---add---*/
struct T_ADSP_JRNL         /*系统流水表*/
{
    char  adsp_date[8+1];
    int   seq_no;
    char  chn_no[6+1];
    char  brch_no[9+1];
    char  teller_no[12+1];
    char  rckr_no[12+1];
    char  act_brch[9+1];
    char  act_teller[12+1];
    char  tx_date[8+1];
    char  tx_time[6+1];
    char  tx_seq[30+1];
    char  act_date[8+1];
    char  act_time[9+1];
    char  oth_date[8+1];
    char  oth_time[6+1];
    char  tx_mode[1+1];
    char  tx_type[1+1];
    char  proc_code[15+1];
    char  tx_code[15+1];
    char  old_date[8+1];
    int   old_seq;
    float tx_amt;
    float tx_fee;
    float tx_late;
    char  tx_flag[5+1];
    char  host_seq[19+1];
    char  oth_seq[32+1];
    char  act_no1[35+1];
    char  act_name1[60+1];
    char  curr_no1[3+1];
    char  act_type1[4+1];
    char  act_no2[35+1];
    char  act_name2[60+1];
    char  curr_no2[3+1];
    char  act_type2[4+1];
    char  ret_code[20+1];
    char  ret_msg[100+1];
    char  summary[40+1];
    char  clear_date[16+1];
    char  rmrk1[16+1];
    char  rmrk2[32+1];
};

/*---JiaYeHui---20120730---add---*/
struct T_ADSP_KEY /*系统密钥表*/
{
    char  key_code[6+1];    /*密钥代号*/
    char  key_name[40+1];   /*密钥名称*/
    char  key_master[48+1]; /*主密钥*/
    char  key1_id[1+1];     /*密钥1*/
    char  key1[48+1];       /*密钥1*/
    char  key2_id[1+1];     /*密钥2*/
    char  key2[48+1];       /*密钥2*/
    char  key3_id[1+1];     /*密钥3*/
    char  key3[48+1];       /*密钥3*/
    char  key4_id[1+1];     /*密钥4*/
    char  key4[48+1];       /*密钥4*/
    char  key5_id[1+1];     /*密钥5*/
    char  key5[48+1];       /*密钥5*/
    char  key6_id[1+1];     /*密钥6*/
    char  key6[48+1];       /*密钥6*/
};

/*---JiaYeHui---20121019---add---*/
struct T_ADSP_TRAN /*交易码表*/
{
    char  chn_no[6+1];       /*渠道编号         */
    char  tran_code[15+1];   /* 交易码          */ 
    char  tran_type[1+1];    /* 交易类型        */ 
    char  tran_stat[1+1];    /* 交易状态        */ 
    char  tran_name[40+1];   /* 交易中文名称    */ 
    int   tran_num;          /* 暂不用，默认为1 */ 
    char  tran_oth[1+1];     /* 其它系统标识    */
    char  tran_hx[1+1];      /* 核心系统标识    */
    char  ins_jrnl[1+1];     /* 是否登记流水表  */ 
    char  flag1[1+1];        /* 是否参加对帐标志*/  
    char  flag2[1+1];        /* 保留标志2       */ 
    char  rmrk[16+1];        /* 备注            */ 
};

struct ATMP_EHB    /*错误码表*/
{
    char     err_code[5];         /*ADS错误码*/  
    short    rout_no;             /*处理函数编号*/
    char     card_retn[2];        /*是否吞卡:Y-退卡;N-吞卡*/
    char     atmp_st[2];          /*发生错误时ADS是否关闭:0-No;1-Yes*/
    char     ch_explain[81];      /*中文含义*/
    char     mach0_err_code[5];   /*C端错误码*/
    char     mach1_err_code[5];
    char     mach2_err_code[5];
    char     mach3_err_code[5];
    char     mach4_err_code[5];
    char     mach5_err_code[5];
    char     mach6_err_code[5];
    char     mach7_err_code[5];
    char     mach8_err_code[5];
    char     mach9_err_code[5];
};

/*---ZhengYaoWen---20130710---add---*/
struct T_USER /*用户表*/
{
    char   uin[64+1];
    char   nickname[128+1];
    char   truename[128+1];
    int    sex;
    int    user_integral;
    char   password[64+1];
    char   last_login_time[64+1];
    char   last_login_ip[64+1];
};

/*---ZhengYaoWen---20130721---add---*/
struct T_AUTH_USERS /*审批员表*/
{
    char   uin[64+1];
    char   nickname[128+1];
    char   truename[128+1];
    int    gender;
    char   state_type[32+1];
    char   password[64+1];
    char   last_login_time[64+1];
    char   last_login_ip[64+1];
};

/*---ZhengYaoWen---20130722---add---*/
struct T_LOAN__PRODUCT /*贷款产品表*/
{
    char product_id[6+1];
    char product_desc[256+1];
    int contract_type;
    char lender_dept_id[32+1];
    char lender_dept_name[32+1];
    char start_date[15+1];
    char end_date[15+1];
    int cur_type;
    int min_amount;
    int max_amount;
    int min_days;
    int max_days;
    int in_days_type;
    int in_rate_type;
    int in_rate;
    int float_min_in_rate;
    int float_max_in_rate;
    int exec_in_rate;
    int overdue_in_rate;
    int in_compound_flag;
    int in_effec_flag;
    int extension_flag;
    int extension_max_times;
    int extension_deadlines_days;
    int prepay_notice_days;
    int prepay_max_amount;
    int prepay_charge_flag;
    int prepay_charge_standard;
    int draw_type;
    int pay_type;
    int pay_plan_flag;
    int pay_capital_period_type;
    int first_pay_capital_type;
    int first_pay_capital_day;
    int first_pay_in_type;
    int first_pay_in_day;
    int recal_in_flag;
    int recal_prepay_flag;
    int overdue_flag;
    int orverdue_days;
    int auto_pay_flag;
    int ac_item;
    int over_due_ac_item;
    int inactive_ac_item;
    int bad_ac_item;
    int check_01;
    int check_02;
    int check_03;
    int check_04;
    int check_05;
    int check_06;
    int check_07;
    int check_08;
    int check_09;
    int check_10;
    int check_11;
    int check_12;
    int check_13;
    int check_14;
    int check_15;
    int check_16;
    int check_17;
    int check_18;
    int check_19;
    int check_20;
    char create_dept[32+1];
    char create_teller[32+1];
    char create_time[25+1];
    char modify_comm[256+1];
    char modify_dept[32+1];
    char modify_teller[32+1];
    char modify_time[25+1];
};

/*---ZhengYaoWen---20130723---add---*/
struct T_LOAN_RECEIPT /*借据表*/
{
    char receipt_no[32+1];
    char ex_receipt_no[64+1];
    int contract_type;
    char contract_no[32+1];
    char ex_contract_no[64+1];
    char loan_dept[32+1];
    char cid[10+1];
    char cname[32+1];
    char uin[64+1];
    int login_type;
    char loan_usage_desc[64+1];
    char product_id[32+1];
    char product_name[64+1];
    int apply_days;
    int ac_item;
    int in_dates_type;
    int draw_type;
    int pay_type;
    int in_rate_standard;
    char in_rate_confirm_date[25+1];
    int in_rate_float;
    int in_rate_exec;
    int in_def_rate_float;
    int in_def_rate;
    int apply_amount;
    int loan_amount;
    int loan_balance;
    char loan_start_date[25+1];
    char loan_end_date[25+1];
    int refund_days;
    char this_refund_date[25+1];
    char next_refund_date[25+1];
    int extension_times;
    char extension_end_date[25+1];
    int loan_pay_times;
    int loan_payed_times;
    int state;
    int limitpay_status;
    char custom_loan_comm[64+1];
    int dealer_bank_type;
    char dealer_bank_id[32+1];
    char dealer_ac_name[32+1];
    int bank_type;
    char bank_id[64+1];
    char bank_ac_name[32+1];
    char custom_mgr_teller[64+1];
    char custom_mgr_name[32+1];
    char apply_time[25+1];
    char approver_teller[64+1];
    char approver_comm[64+1];
    char approve_time[25+1];
    char approver2_teller[64+1];
    char approver2_comm[64+1];
    char approve2_time[25+1];
    char issue_teller[64+1];
    char issue_time[64+1];
    char modify_time[25+1];
};

/*---ZhengYaoWen---201301010---add---*/
struct T_ADSM_VOUCHER        /*对账表*/
{
     char  v_date[15+1];
    char  chn_no[6+1];
    char  v_time[15+1];
    char  v_state[8+1];
    char  rmrk[125+1];
};

/*---ZhengYaoWen---201301018---add---*/
struct T_ADSM_AGENCY        /*机构表*/
{
        int id;
        char agencyno[8+1];
        char aname[40+1];
        char shname[20+1];
        char fno[8+1];
        char brclvl[8+1];
        char backtext[50+1];
};

/*---ZhengYaoWen---201301018---add---*/
struct T_ADSM_ROLES_MENU        /*角色菜单表*/
{
        int r_id;
        int m_id;
};

/*---ZhengYaoWen---201301018---add---*/
struct T_ADSM_ROLES        /*角色表*/
{
        int r_id;
        char r_name[50+1];
        int r_pri;
        char r_state[1+1];
        int r_orderby;
        char r_remark[255+1];
        char r_create_date[35+1];
        char r_create_man[50+1];
        char r_modi_date[35+1];
        char r_modi_man[5+1];
};

/*---ZhengYaoWen---201301018---add---*/
struct T_ADSM_FLOGS        /*日志表*/
{
        int l_id;
        char l_time[35+1];
        char l_ip[20+1];
        char l_opsys[50+1];
        char l_opsys_name[50+1];
        char l_browser[50+1];
        char l_model[254+1];
        char l_page[50+1];
        char l_man[50+1];
        char l_result[1+1];
        char l_op[512+1];
        char l_err_info[512+1];
};

/*---ZhengYaoWen---201301018---add---*/
struct T_ADSM_USERS_MENU        /*用户菜单表*/
{
        int u_id;
        int m_id;
};

/*---ZhengYaoWen---201301018---add---*/
struct T_ADSM_USERS        /*用户表*/
{
        int u_id;
        int u_sid;
        int r_id;
        char u_ename[50+1];
        char u_password[100+1];
        char u_cname[50+1];
        char u_gender[1+1];
        int u_age;
        char u_mobile[20+1];
        char u_state[1+1];
        int u_orderby;
        char u_remark[255+1];
        char u_create_date[35+1];
        char u_create_man[50+1];
        char u_modi_date[35+1];
        char u_modi_man[50+1];
        int a_id;
        char u_droit_value[255+1];
};

/*---ZhengYaoWen---201301018---add---*/
struct T_ADSM_MPARA_KID        /*分区管理菜单表*/
{
        char mk_id[50+1];
        char mk_name[50+1];
        char mk_remark[255+1];
};

/*---ZhengYaoWen---201301018---add---*/
struct T_ADSM_MPARA_MANA        /*分区管理表*/
{
        char mk_id[50+1];
        char mm_value[50+1];
        char mm_name[50+1];
        char mm_default[1+1];
        int mm_s_id;
        int mm_orderby;
};

/*---ZhengYaoWen---201301018---add---*/
struct T_ADSM_FSYS_PARA        /*系统管理表*/
{
        char sp_ename[20+1];
        char sp_cname[50+1];
        char sp_value[50+1];
        char sp_remark[255+1];
};

/*---ZhengYaoWen---201301018---add---*/
struct T_ADSM_MENU        /*菜单表*/
{
        int m_id;
        int m_f_id;
        char m_name[50+1];
        char m_url[100+1];
        char m_type[1+1];
        int m_layer;
        int m_all_layer;
        char m_page_type[1+1];
        char m_islog[1+1];
        int m_orderby;
        char m_state[1+1];
        char m_create_date[35+1];
        char m_create_man[50+1];
        char m_modi_date[35+1];
        char m_mode_man[50+1];
        int m_visible;
};

struct HSM_STAT
{
    int     index;
    long    normal_time;
    long    error_time;
};

struct X_MEM
{
    int    t_chn;
    int    t_seq;
    int    t_key;
    int    t_tran;

    struct T_ADSP_SYS  x_adsp_sys;
    struct T_ADSP_CHN  x_adsp_chn[200];
    struct T_ADSP_SEQ  x_adsp_seq[21];
    struct T_ADSP_KEY  x_adsp_key[300];
    struct T_ADSP_TRAN  x_adsp_tran[300];
    struct HSM_STAT    x_hsm[20];

    int    HSM_TIMEOUT;
    int    HSM_OFFSET;
    char   HSM_TMK_DEFAULT[128];
};
typedef struct X_MEM X_MEM;

struct X_DBMSG
{
    long    msgid;
    char    cmd[64];
    char    table[32];
    char    text[6036];  //原为1940
};
typedef struct X_DBMSG X_DBMSG;
#endif
