#ifndef _fn_adsm_h
#define _fn_adsm_h
//#define PARAM_LEN 24
#define TOTAL_NUM 10
#define SCORE_NUM 5
/*---ZhengYaoWen---201301010---add---*/
struct ST_CFT_SXTJ_INFO        /*授信表表*/
{
	char tran_date[20+1];
    char yh_xm[30+1];
    char cert_type[1+1];
    char cert_no[19+1];
    char yh_tel[30+1];
    char yh_xb[10+1];
    int  yh_nl;
    char dp_xm[30+1];
    char dp_yezz[30+1];
    char dp_dz[50+1];
    char dp_kdsj[8+1];
    char dp_zycp[20+1];
    int  dp_xypf;
    char dp_hpl[8+1];
    char dp_zhpf[8+1];
    char cgysb[10+1];
    char jy_je1[16+1];
    char jy_je2[16+1];
    char jy_je3[16+1];
    char jy_je4[16+1];
    char jy_je5[16+1];
    char jy_je6[16+1];
    char jy_je7[16+1];
    char jy_je8[16+1];
    char jy_je9[16+1];
    char jy_je10[16+1];
    char jy_je11[16+1];
    char jy_je12[16+1];
	int  jy_bs1;
    int  jy_bs2;
    int  jy_bs3;
    int  jy_bs4;
    int  jy_bs5;
    int  jy_bs6;
    int  jy_bs7;
    int  jy_bs8;
    int  jy_bs9;
    int  jy_bs10;
    int  jy_bs11;
    int  jy_bs12;
    char xy_btdl[8+1];
    int  xy_wgcs;
    int  xy_tscs;
};

/*---ZhengYaoWen---201301010---add---*/
struct ST_ADSM_VOUCHER        /*对账表*/
{
 	char  v_date[15+1];
	char  chn_no[6+1];
	char  v_time[15+1];
	char  v_state[8+1];
	char  rmrk[125+1];
};

/*---ZhengYaoWen---201301018---add---*/
struct ST_ADSM_AGENCY        /*机构表*/
{
    char  agencyno[32+1];
    char  aname[128+1];
    char  shname[40+1];
    int   brclvl;
    char  agencyno_pre[32+1];
    char  agencyno1[32+1];
    char  agencyno2[32+1];
    char  agencyno3[32+1];
    char  agencyno4[32+1];
    char  agencyno5[32+1];
    char  agencyno6[32+1];
	char  create_date[35+1];
	char  create_man[32+1];
	char  modi_date[35+1];
	char  modi_man[32+1];
    char  backtext[50+1];
};

/*---ZhengYaoWen---201301018---add---*/
struct ST_ADSM_FLOGS        /*日志表*/
{
		char l_time[35+1];
		char l_ip[20+1];
		char l_opsys[50+1];
		char l_opsys_name[50+1];
		char l_browser[50+1];
		char l_model[254+1];
		char l_man[50+1];
};

/*---ZhengYaoWen---201301018---add---*/
struct ST_ADSM_USERS        /*用户表*/
{
		char u_ename[32+1];
		char u_password[100+1];
		char u_cname[128+1];
		int  u_gender;
		char u_mobile[20+1];
		int  u_state;
		int  brclvl;
		char agencyno[32+1];
		char u_droit_value[255+1];
		char u_create_date[35+1];
		char u_create_man[50+1];
		char u_modi_date[35+1];
		char u_modi_man[50+1];
		char u_remark[255+1];
};

/*---ZhengYaoWen---201301018---add---*/
struct ST_ADSM_FSYS_PARA        /*系统管理表*/
{
		char sp_ename[20+1];
		char sp_cname[50+1];
		char sp_value[128+1];
		char sp_remark[255+1];
};

/*---JiaYeHui---20131109---add---*/
struct ST_UNION_JRNL
{
        char  mch_no[32+1]; 
        char  mch_name[64+1]; 
        char  sd_agency[64+1]; 
        char  clear_date[8+1]; 
        char  create_date[8+1]; 
        char  term_no[8+1]; 
        char  trace_datetime[10+1]; 
        char  acoount_no[32+1]; 
        char  card_bank[32+1]; 
        char  trace_amount[16+1]; 
        char  mch_amount[16+1]; 
        char  acount_amout[16+1]; 
        char  trace_refer_no[12+1]; 
        char  trace_audit_no[6+1]; 
        char  trace_chn[32+1]; 
        char  tran_type[32+1]; 
        char  create_agency[32+1]; 
        char  create_teller[32+1]; 
        char  create_time[14+1]; 
};

struct ST_UNION_TERM_SUM
{
        char  mch_no[32+1];
        char  mch_name[64+1];
        char  sd_agency[64+1];
        char  clear_date[8+1];
        char  create_date[8+1];
        char  term_no[8+1];
        char  total_num[8+1];
        char  total_amount[16+1];
        char  mch_amount[16+1];
        char  clear_amount[16+1];
        char  create_agency[32+1];
        char  create_teller[32+1];
        char  create_time[14+1];
};

struct ST_UNION_TRANTYPE_SUM
{
        char  mch_no[32+1];
        char  mch_name[64+1];
        char  sd_agency[64+1];
        char  clear_date[8+1];
        char  create_date[8+1];
        char  tran_type[32+1];
        char  total_num[8+1];
        char  total_amount[16+1];
        char  mch_amount[16+1];
        char  clear_amount[16+1];
        char  create_agency[32+1];
        char  create_teller[32+1];
        char  create_time[14+1];
};

struct ST_LOAN_BANKRATE
{
    char bank_id[16+1];
    char bank_name[64+1];
    int  bank_rate1;
    int  bank_rate2;
    int  bank_rate3;
    int  bank_rate4;
    int  bank_rate5;
};

struct ST_LOAN_ELEMSCORE
{
    char net_mark[1+1];
    char elem_id[16+1];
    char elem_name[64+1];
	int elem_value_start;
	int elem_value_end;
    char elem_value_name[64+1];
    int  elem_score;
};

struct ST_LOAN_CLIENTSCORE
{
	char date[8+1];
	char cid[10+1];
	char mersys[6+1];
	char merno[64+1];
	int ori_score;
	int net_score;
	int cal_money;
};

/*
typedef enum
{
	TYPE_NONE = 0,
	TYPE_VALUE,
	TYPE_DATE,
	TYPE_AVE,
	TYPE_VALID
}Type;

typedef struct 
{
	char* param_name;
	Type param_type;
	int param_value;
}Para_Struct;

typedef struct 
{
	int value;
}Para_Value;
*/
struct ST_LOAN_CLIENTOPERATE_SCORE
{
    char Fcid[10+1];
    char Fstdmersys[6+1];
    char Fstdmerno[64+1];
	int  Fstd400idtp;
	int  Fstd400idno; 
	int  Fstd400cuno; 
	int  Fstd400cunm; 
	int  Fstd400sexx; 
	int  Fstdmarriag; 
	int  Fstd400mobl; 
	int  Fstdsmsflag; 
	int  Fstd400addr; 
	int  Fstd400zpcd; 
	int  Fstdpifyear; 
	int  Fstd400dlst; 
	int  Fstdessdegr; 
	int  Fstdessemal; 
	int  Fstd400idfl; 
	int  Fstdessrlnm; 
	int  Fstd400rlt1; 
	int  Fstd400tsys; 
	int  Fstd400wktm; 
	int  Fstdspqqno; 
	int  Fstdshopno; 
	int  Fstdshopnm; 
	int  Fstdspagtm; 
	int  Fstdsptype; 
	int  Fstdcatgrs; 
	int  Fstdcmpnm; 
	int  Fstdcmpad; 
	int  Fstdcmpzb; 
	int  Fstdcmpman; 
	int  Fstdcmptm; 
	int  Fstdcmlsno; 
	int  Fstdcmlspt; 
	int  Fstdcmlsdt; 
	int  Fstdcmswno; 
	int  Fstdcmswpt; 
	int  Fstdcmzzno; 
	int  Fstdcmzzpt; 
	int  Fstddkkno; 
	int  Fstdrztype; 
	int  Fstdrztime; 
	int  Fstdfssqdt; 
	int  Fstdppsqdt; 
	int  Fstdsign; 
	int  Fstdsqflag; 
	int  Fstdzmflag; 
	int  Fstdqtflag; 
	int  Fstdfrflag; 
	int  Fstdstflag; 
	int  Fstdpifflg; 
	int  Fstdksfhfg; 
	int  Fstdbaoyou; 
	int  Fstdbaotui; 
	int  Fstddachg; 
	int  Fstdpeisan; 
	int  Fstdxunifg; 
	int  Fstdtbaozs; 
	int  Fstdhwdaig; 
	int  Fstdbiang; 
	int  Fstdapmspf; 
	int  Fstdsppjpf; 
	int  Fstdfwtdpf; 
	int  Fstdfwpjpf; 
	int  Fstdfhsdfs; 
	int  Fstdfhpjfs; 
	int  Fstdggtrfy; 
	int  Fstdkfrll; 
	int  Fstdkfrsc; 
	int  Fstdkfxxat; 
	int  Fstddpfwat; 
	int  Fstdspgxtm; 
	int  Fstdmjxyfs; 
	int  Fstdmjxxdj; 
	int  Fstdmmxypf; 
	int  Fstdmmlvl; 
	int  Fstdnljsr; 
	int  Fstdmthsr; 
	int  Fstdmthxs; 
	int  Fstdhyamt; 
	int  Fstdhyxspm; 
	int  Fstdxjjybs; 
	int  Fstdddamt; 
	int  Fstdddzamt; 
	int  Fstdtuikpm; 
	int  Fstdtuihpm; 
	int  Fstdthzbis; 
	int  Fstdthzje; 
	int  Fstdqrthamt; 
	int  Fstdqrthje; 
	int  Fstdtousu; 
	int  Fstdtousul; 
	int  Fstdhytsl; 
	int  Fstdxxgg; 
	int  Fstdchufzs; 
	int  Fstdcfzcis; 
	int  Fstdtsjine; 
	int  Fstdtsbishu; 
	int  Fstdtuikze; 
	int  Fstdtuikzs; 
	int  Fstdzhpfen; 
	int  Fstdpjzhpf; 
	int  Fstdchaping; 
	int  Fstdtuiklv; 
	int  Fstdmjhytkl; 
	int  Fstdkefujr; 
	int  Fstdmjzrts; 
	int  Fstdcfambs; 
	int  Fstdcfakf; 
	int  Fstdcfbbs; 
	int  Fstdcfbkf; 
	int  Fstdcmbs; 
	int  Fstdcmkf; 
	int  Fstddykhjy; 
	int  Fstddyyhjy; 
	int  Fstddymjjy; 
};

/*---ZhengYaoWen---201400109---add---*/
struct ST_LOAN_MONITOR_INFO     /*监控信息表*/
{
	char cid[10+1];
	char stdmersys[6+1];
	char stdmerno[64+1];
	int  stdjkjb;
	char stdjksm[512+1];
    char create_time[20+1];
};


/*---ZhengYaoWen---201400109---add---*/
struct ST_LOAN_ORDER_INFO        /*订单信息表*/
{
    char cid[10+1];
    char stdmersys[6+1];
    char stdmerno[64+1];
    char stdddno[32+1];
    char stdddtm[8+1];
    int  stdddamt;
    int  stdddtype;
    char stdddmark[32+1];
    char stdddcode[64+1];
    char stdmfacc[64+1];
    int  stdmffs;
    int  stdmfdj;
    char create_time[20+1];
};

/*---ZhengYaoWen---201400109---add---*/
struct ST_LOAN_RETURN_INFO        /*退货退款信息表*/
{
    char cid[10+1];
    char stdmersys[6+1];
    char stdmerno[64+1];
    char stdtkno[32+1];
    char stdtknm[64+1];
    char stdtkyy[64+1];
    int  stdtkamt;
    char stdsqdate[8+1];
    char stdwcdate[8+1];
    char create_time[20+1];
};

/*---ZhengYaoWen---201400109---add---*/
struct ST_LOAN_COMPLAIN_INFO        /*投诉信息表*/
{
    char cid[10+1];
    char stdmersys[6+1];
    char stdmerno[64+1];
    char stdtsno[32+1];
    char stdtstm[8+1];
    char stdtsyy[64+1];
    int  stdtsamt;
    char stdtsjg[64+1];
    char create_time[20+1];
};

/*---ZhengYaoWen---201400109---add---*/
struct ST_LOAN_PENALIZE_INFO        /*处罚信息表*/
{
    char cid[10+1];
    char stdmersys[6+1];
    char stdmerno[64+1];
    char stdcfno[32+1];
    char stdcfyy[64+1];
    char stdcfxz[64+1];
    char stdcftm[8+1];
    int  stdcfkf;
    char create_time[20+1];
};

/*---ZhengYaoWen---201400109---add---*/
struct ST_LOAN_STATIC_INFO        /*增量统计表*/
{
    char cid[10+1];
    char stdmersys[6+1];
    char stdmerno[64+1];
    char stdmonth[6+1];
    int stdtklpm;
    int stdtsl;
    int stdjztsl;
    int stdzhpm;
    int stdzhpf;
    int stdcpl;
    int stdtkl;	
    int stdpjtkl;
    char create_time[20+1];
};
/*---WuZhiHao---201400112---add---*/
struct ST_LOAN_CLIENTOPERATE_INFO     /*客户经营信息表*/
{
	char cid[10+1];
	char stdmersys[6+1];
	char stdmerno[64+1];
	char stdmonth[6+1];
	char std400idtp[1+1];
	char std400idno[64+1];
	char std400cuno[10+1];
	char std400cunm[42+1];
	int  std400sexx;
	int  stdmarriag;
	char std400mobl[20+1];
	int  stdsmsflag;
	char std400addr[64+1];
	int  std400zpcd[6+1];
	int  stdpifyear;
	int  std400dlst;
	int  stdessdegr;
	char stdessemal[60+1];
	char std400idfl[100+1];
	char stdessrlnm[42+1];
	char std400rlt1[20+1];
	char std400tsys[4+1];
	char std400wktm[10+1];
	char stdspqqno[64+1];
	char stdshopno[64+1];
	char stdshopnm[64+1];
	char stdspagtm[10+1];
	int  stdsptype;
	char stdcatgrs[128+1];
	char stdcmpnm[64+1];
	char stdcmpad[128+1];
	int  stdcmpzb;
	char stdcmpman[64+1];
	char stdcmptm[10+1];
	char stdcmlsno[32+1];
	char stdcmlspt[128+1];
	char stdcmlsdt[10+1];
	char stdcmswno[32+1];
	char stdcmswpt[128+1];
	char stdcmzzno[8+1];
	char stdcmzzpt[128+1];
	char stddkkno[32+1];
	int  stdrztype;
	char stdrztime[10+1];
	char stdfssqdt[10+1];
	char stdppsqdt[10+1];
	int  stdsign;
	int  stdsqflag;
	int  stdzmflag;
	int  stdqtflag;
	int  stdfrflag;
	int  stdstflag;
	int  stdpifflg;
	int  stdksfhfg;
	int  stdbaoyou;
	int  stdbaotui;
	int  stddachg;
	int  stdpeisan;
	int  stdxunifg;
	int  stdtbaozs;
	int  stdhwdaig;
	int  stdbiang;
	int  stdapmspf;
	int  stdsppjpf;
	int  stdfwtdpf;
	int  stdfwpjpf;
	int  stdfhsdfs;
	int  stdfhpjfs;
	int  stdggtrfy;
	int  stdkfrll;
	int  stdkfrsc;
	int  stdkfxxat;
	int  stddpfwat;
	char stdspgxtm[10+1];
	int  stdmjxyfs;
	int  stdmjxxdj;
	int  stdmmxypf;
	int  stdmmlvl;
	int  stdnljsr;
	int  stddqxxsr;
	int  stddqxxbs;
	int  stdhyxspm;
	int  stdxjjybs;
	int  stdtuikpm;
	int  stdtuihpm;
	int  stddykhjy;
	int  stddyyhjy;
	int  stddymjjy;
};
#endif


