#ifndef _ads_mon
#define _ads_mon

/*---JiaYeHui---20170221---add---*/
struct STRU_COMM_MON /*监控信息*/
{
    char  chn_no[6+1];       /*渠道编号    */
    char  chn_name[40+1];    /*渠道名称    */
    char  tran_code[15+1];   /*交易码      */ 
    char  tran_name[40+1];   /*交易名称    */ 
    char  trans_id[16+1];    /*交易流水号  */
    char  uid[10+1];         /*商户号      */
    char  uid_name[20+1];    /*商户名称    */
    int   channel;           /*通道号      */
    int   pay_mode;          /*支付方式    */
    long  amount;            /*交易金额    */
    char  trans_t1[19+1];    /*发起时间    */
    char  trans_t2[19+1];    /*结束时间    */
    char  trans_time[19+1];  /*交易时间    */
    int   state;             /*交易状态    */
};

#endif
