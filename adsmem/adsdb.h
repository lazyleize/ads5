#ifndef _adsdb_h
#define _adsdb_h

/*---JiaYeHui---20120412---add---*/
struct DB_T_ADSP_SYS /*系统参数表*/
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
} t_adsp_sys; 

/*---JiaYeHui---20120413---add---*/
struct DB_T_ADSP_CHN  /*系统渠道表*/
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
} t_adsp_chn;

/*---JiaYeHui---20120418---add---*/
struct DB_T_ADSP_SEQ         /*系统流水表*/
{
    int   id;             /*流水号ID*/
    char  id_name[40+1];  /*ID名称*/
    char  seq_date[8+1];  /*流水日期*/
    int   seq_no;         /*流水号*/
    int   seq_min;        /*最小流水号*/
    int   seq_max;        /*最大流水号*/
    int   seq_step;       /*步长*/
} t_adsp_seq; 

/*---JiaYeHui---20120419---add---*/
struct DB_T_ADSP_JRNL         /*系统流水表*/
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
} t_adsp_jrnl; 

/*---JiaYeHui---20120730---add---*/
struct DB_T_ADSP_KEY /*系统密钥表*/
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
} t_adsp_key;

/*---JiaYeHui---20121019---add---*/
struct DB_T_ADSP_TRAN /*交易码表*/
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
} t_adsp_tran;

struct DB_ATMP_EHB    /*错误码表*/
{
    char    err_code[5];        /*ADS错误码*/
    short   rout_no;            /*处理函数编号*/
    char    card_retn[2];       /*是否吞卡:Y-退卡;N-吞卡*/
    char    atmp_st[2];         /*发生错误时ADS是否关闭:0-No;1-Yes*/
    char    ch_explain[81];     /*中文含义*/
    char    mach0_err_code[5];  /*C端错误码*/
    char    mach1_err_code[5];
    char    mach2_err_code[5];
    char    mach3_err_code[5];
    char    mach4_err_code[5];
    char    mach5_err_code[5];
    char    mach6_err_code[5];
    char    mach7_err_code[5];
    char    mach8_err_code[5];
    char    mach9_err_code[5];
} atmp_ehb;

#endif  /*end of _db_stru_eh*/
