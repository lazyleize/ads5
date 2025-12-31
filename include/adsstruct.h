#ifndef    _adsstruct_h
#define    _adsstruct_h

/*Exchange*/
typedef   struct
{
/*0 */    char   empty;
/*1 */    char   device[7];               /* 渠道标识 */
/*2 */    char   tx_code[16];             /* 交易码(16位) */
/*3 */    char   trn_id[5];               /* 交易识别号**/
/*4 */    char   return_code[16];         /* 交易返回码(16位) */
/*5 */    char   trn_date[9];             /* 交易日期(CCYYMMDD)-平台日期 */
/*6 */    char   trn_time[7];             /* 交易时间(HHMMSS) -平台时间 */
/*7 */    char   tx_seqno[5];             /* 交易序列号 */
/*8 */    char   corr_seqno[5];           /* 欲冲正的交易序列号 */
/*9 */    char   err_code[5];             /* 错误码,请求时为:关机/吞卡原因 */
/*10*/    char   mac[9];                  /* MAC校验码 */
/*11*/    char   card_no[25];             /* 卡号(:19位)  */
/*12*/    char   cardseq[3];              /* 卡序号 */
/*13*/    char   tx_acn[25];              /* 交易帐号(:19位) */
/*14*/    char   card_trn_type;           /* 卡交易标志,H-有卡交易 N-无卡交易 */
/*15*/    char   trk3i[104];              /* 磁道三 */
/*16*/    char   trk2i[37];               /* 磁道二 */
/*17*/    char   tx_amt[16];              /* 交易金额 */
/*18*/    char   money_type[4];           /* 币种 */
/*19*/    char   tfr_ac1[25];             /* 转帐帐号一 */
/*20*/    char   tfr_ac2[25];             /* 转帐帐号二 */
/*21*/    char   tfr_ac3[25];             /* 转帐帐号三 */
/*22*/    char   tfr_ac4[25];             /* 转帐帐号四 */
/*23*/    char   req_info[121];           /* 请求信息 */
/*24*/    char   f_end;                   /* 未完标志 (0：未完，还有记录；1：传送完毕) */
/*25*/    char   rej_cod[5];              /* 拒绝码(:请求时为例外码；回应代码4位) */
/*26*/    char   packet_content[1024];    /* packet */
/*27*/    int    var_packet_len;          /* 可变包包长*/
/*28*/    char   comm_st;                 /* 通讯状态    */
/*29*/    char   payment_no[26];          /* 缴费编号  */
/*30*/    char   payment_date[21];        /* 缴费年月  */
/*31*/    char   agency_seqno[13];        /* 代理中间业务流水号*/
/*32*/    char   s_ip[16];                /* 终端IP地址*/
/*33*/    char   local_date[9];           /* 本地日期YYYYMMDD*/
/*34*/    char   local_time[7];           /* 本地日期HHMMSS*/
/*35*/    char   jiatmp1[33];             /* jiayh test  */
/*36*/    char   jiatmp2[33];             /* jiayh test  */
/*37*/    int    key_len;                 /* MACKEY/PINKEY长度*/
/*38*/    char   oldpin_off[48];          /* 老pinoffset TPK,PIN  Key*/
/*39*/    char   oldpin[9];               /* 老pin PIN BLOCK*/
/*40*/    char   newpin[9];               /* 新pin NEW PIN BLOCK*/
/*41*/    char   newpin_off[48];          /* 新pinoffset TAK,MAC  Key*/
/*42*/    char   result;                  /* 主机命令结果 */
/*43*/    char   flow_flag[2];            /* 流程判断条件 */
/*44*/    char   xml_headbuf[48];         /* xml报文头 */
/*45*/    char   hx_trancode[16];         /* 交易码(15位) */
/*46*/    char   hx_returncode[16];       /* 交易码(15位) */
/*47*/    int    http_headlen;            /* http头长度 */
/*48*/    int    http_bodylen;            /* http体长度 */
/*49*/    char   http_headbuf[256];       /* http报文头 */
/*50*/    int    pub_seqlen;              /* 主流水号 */
/*51*/    int    pub_inlen;               /* 输入串长度 */
/*52*/    int    pub_outlen;              /* 输出串长度 */
/*53*/    int    pub_baklen;              /* 备用长度变量 */
/*54*/    char   pub_charseq1[33];        /* 流水号1 */
/*55*/    char   pub_charseq2[33];        /* 流水号2 */
/*56*/    char   pub_errcode[17];         /* 错误代码 */
/*57*/    char   pub_errmsg[129];         /* 错误描述 */
/*58*/    char   pub_trancode[17];        /* 交易码 */
/*59*/    char   pub_returncode[17];      /* 返回交易码 */
} Exchange;

#endif





