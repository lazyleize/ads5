#ifndef __COMM_ADSM_H
#define __COMM_ADSM_H

#define SUPER_USER          "888888"       //超级用户
#define SUPER_AGENCY        "999999"       //最高级机构
#define FIRST_BRCLVL         1             //1级机构
#define SECOND_BRCLVL        2             //2级机构
#define THREE_BRCLVL         3             //3级机构
#define FOUR_BRCLVL          4             //4级机构
#define FIVE_BRCLVL          5             //5级机构
#define SIX_BRCLVL           6             //6级机构

int i;
char sql[20480];

/*-----------------------------------------------------------------------
 *   Function Name: query_flag_count
 *            Desc: 查询起始笔数、结束笔数
 *            Date: 2013-09-30
 *-----------------------------------------------------------------------*/
short query_flag_count(int *pageno_in,int *pagecount_in,int *totalcount_in,int *startcount_out,int *endcount_out);
     
/*-----------------------------------------------------------------------
 * Function Name: add_sys_log_mana
 *          Desc: 添加系统日志
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-07
 *-----------------------------------------------------------------------*/
short add_sys_log_mana();;

/*-----------------------------------------------------------------------
 * Function Name: check_agency_info
 *          Desc: 检查机构是否已存在
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-18
 *-----------------------------------------------------------------------*/
short check_agency_info(char *in_agencyno,int *out_totalcount);

/*-----------------------------------------------------------------------
 * Function Name: check_user_info
 *          Desc: 检查用户是否已存在
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-09
 *-----------------------------------------------------------------------*/
short check_user_info(char *u_ename_in,int *out_totalcount);

/*-----------------------------------------------------------------------
 * Function Name: check_user_pwd_info
 *          Desc: 检查旧密码是否正确
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-23
 *-----------------------------------------------------------------------*/
short check_user_pwd_info(char *u_ename_in,char *old_password_in,int *totalcount_out);

/*-----------------------------------------------------------------------
 * Function Name: adsm_commagencycheck
 *          Desc: 判断机构操作权限
 *          Desc: 登录机构，登录机构等级，待操作机构
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-01
 *-----------------------------------------------------------------------*/
short adsm_commagencycheck(char *username,char *useragencyno,int useragencylv,char *check_agencyno,int *out_agencylv);

/*-----------------------------------------------------------------------
 * Function Name: adsm_commusercheck
 *          Desc: 判断用户操作权限
 *          Desc: 登录机构，登录机构等级，待操作机构
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-01
 *-----------------------------------------------------------------------*/
short adsm_commusercheck(char *username,char *useragencyno,int useragencylv,\
                           char *check_name,char *check_agencyno,int check_agencylv);

/*-----------------------------------------------------------------------
 * Function Name: check_loan_bankrate_info
 *          Desc: 检查银行分配记录是否存在
 *          Auth: WuZhiHao
 *          Date: 2013-12-25
 *-----------------------------------------------------------------------*/
short check_loan_bankrate_info(char *bank_id,int *out_totalcount);

/*-----------------------------------------------------------------------
 * Function Name: check_loan_elemscore_info
 *          Desc: 检查要素评分记录是否存在
 *          Auth: WuZhiHao
 *          Date: 2013-12-26
 *-----------------------------------------------------------------------*/
short check_loan_elemscore_info(char *elem_id,int elem_value_start,int *out_totalcount);

/*-----------------------------------------------------------------------
 * Function Name: check_loan_clientoperate_score_info
 *          Desc: 检查客户经营得分记录是否存在
 *          Auth: WuZhiHao
 *          Date: 2013-12-27
 *-----------------------------------------------------------------------*/
short check_loan_clientoperate_score_info(char *mersys,char* merno,int *out_totalcount);

/*-----------------------------------------------------------------------
 * Function Name: check_loan_clientscore_info
 *          Desc: 检查客户得分记录是否存在
 *          Auth: WuZhiHao
 *          Date: 2013-12-27
 *-----------------------------------------------------------------------*/
short check_loan_clientscore_info(char *mersys,char* merno,int *out_totalcount);

/*-----------------------------------------------------------------------
 *  * Function Name: check_monitor_info
 *          Desc: 检查监控信息是否已经存在
 *          Auth: WuZhiHao
 *          Date: 2014-01-08
 *-----------------------------------------------------------------------*/
short check_monitor_info(char *mersys,char* merno,int *out_totalcount);

/*-----------------------------------------------------------------------
 * Function Name: checkMersysAndMerno 
 *          Desc: 检查商户平台和商户ID是否为空
 *          Auth: ZhengYaoWen
 *          @param stdmersys : 商户平台
 *          @param stdmerno  : 商户ID
 *          Date: 2014-01-09
 *-----------------------------------------------------------------------*/
short checkMersysAndMerno(char *stdmersys,char *stdmerno);

/*-----------------------------------------------------------------------
 *  * Function Name: check_client_basic_info
 *          Desc: 检查客户信息是否已经存在
 *          Auth: WuZhiHao
 *          Date: 2014-01-19
 *-----------------------------------------------------------------------*/
short check_client_basic(char *cid,int *out_totalcount);
/*-----------------------------------------------------------------------
 * Function Name: check_copr_info
 *          Desc: 检查账号对应信息是否已存在
 *          Auth: WuZhiHao
 *          Date: 2014-01-21
 *-----------------------------------------------------------------------*/
short check_copr_info(char *uin,int *out_totalcount);

/*-----------------------------------------------------------------------
 * Function Name: check_client_company
 *          Desc: 检查客户的公司信息是否已经存在
 *          Auth: WuZhiHao
 *          Date: 2014-01-20
 *-----------------------------------------------------------------------*/
short check_client_company(char *cid,int *out_totalcount);
/*-----------------------------------------------------------------------
 * Function Name: query_copr_info_byuin
 *          Desc: 根据uin查询客户ID
 *          Auth: WuZhiHao
 *          Date: 2014-01-20
 *-----------------------------------------------------------------------*/
short query_copr_info_byuin(char *uin,char *cid);

/*-----------------------------------------------------------------------
 * Function Name: credit_query_auth_flag_count
 *          Desc: 查询担保、贷款人起始笔数
 *          Auth: ZhengYaoWen 
 *          Date: 2013-07-26
 *-----------------------------------------------------------------------*/
short credit_query_auth_flag_count(int *pageno,int *pagecount,int *totalcount,int *beginno);
/*-----------------------------------------------------------------------
 *  * Function Name: check_client_family
 *          Desc: 检查客户的家庭信息是否已经存在
 *          Auth: WuZhiHao
 *          Date: 2014-01-20
 *-----------------------------------------------------------------------*/
short check_client_family(char *cid,int *out_totalcount);
/*-----------------------------------------------------------------------
 * Function Name: check_loan_contract
 *          Desc: 检查合同信息是否已经存在
 *          Auth: WuZhiHao
 *          Date: 2014-01-22
 *-----------------------------------------------------------------------*/
short check_loan_contract(char *contract_no,int *out_totalcount);
/*-----------------------------------------------------------------------
 * Function Name: check_loan_product
 *          Desc: 检查贷款产品信息是否已存在
 *          Auth: WuZhiHao
 *          Date: 2014-01-22
 *-----------------------------------------------------------------------*/
short check_loan_product(char *product_id,int *out_totalcount);
#endif 
