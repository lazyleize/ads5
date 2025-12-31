#ifndef    _hsmcmd_h
#define    _hsmcmd_h

#define    GEN_TPK_TAK           0x1B
#define    GEN_TPK_TAK_RP        0x1C
#define    CONV_PINBLOCK         0x61
#define    CONV_PINBLOCK_RP      0x62
#define    VER_CONV_MACBLOCK     0x85
#define    VER_CONV_MACBLOCK_RP  0x86

#define    GET_TMK_STATUS        0x03
#define    GET_TMK_STATUS_RP     0x04

#define    GEN_DATA_KEY_CHK      0x16
#define    GEN_DATA_KEY_CHK_RP   0x17

#define    GEN_PIN_BLOCK         0x60
#define    GEN_PIN_BLOCK_RP      0x61

#define    ADD_ODD_EVEN_BIT      0x15
#define    ADD_ODD_EVEN_BIT_RP   0x16

#define    GET_TMK               0x31
#define    GET_TMK_RP            0x32

#define    PUT_TMK               0x2A
#define    PUT_TMK_RP            0x2B

#define    SAV_KEY               203

#define    MAX_MACDATA_LEN       256

/* HSM Command 请求 */
typedef struct {
    int    req_code;                  /* 请求命令码 */
    char   h_tmk_idx[3];              /* 对主机主密钥索引 */
    char   h_tpk_type;                /* 对主机产生PIN-B时的类型,暂未用*/
    char   h_tpk[16];                 /* 对主机的PIN-KEY*/
    char   h_tak[16];                 /* 对主机的MAC-KEY*/
    char   t_tmk_idx[3];              /* 对终端主密钥索引*/
    char   t_tpk[16];                 /* 对终端的PIN-KEY*/
    char   t_tak[16];                 /* 对终端的MAC-KEY*/
    char   t_pin_block[16];           /* 对终端来的PIN-BLOCK*/
    char   t_pan[16];                 /* 对终端来的主账号*/
    char   t_mac_block[16];           /* 对终端来的MAC-BLOCK,真实的是8位*/
    int    t_macdata_len;             /* 对终端来的MAC-DATA的长度*/
    char   t_macdata[MAX_MACDATA_LEN];/* 从终端来的MAC-DATA*/
    char   h_pan[16];                 /* 对主机的主帐号*/
    int    h_macdata_len;             /* 对主机的MAC-DATA的长度*/
    char   h_macdata[MAX_MACDATA_LEN];/* 对主机制MAC-DATA*/
    char   pin[16];                   /* 对主机GEN-PIN时PIN的明文,暂未用*/
    char   tmk_idx[3];                /* 取得主密钥时的对应请求索引号,仅由man_tcb调用*/
    char   tmk[32];                   /* 向加密机灌录一个MasterKEY */
} HSMCMD_REQ;                         /* 总体冗余 */


/* HSM Command 响应 */
typedef struct {
    int    rep_code;              /* 返回指令代码 */
    int    err_code;              /* 返回出错代码 */
    char   t_tpk[32];             /* 返回对终端的PIN-KEY */
    char   t_tak[32];             /* 返回对终端的MAC-KEY */
    char   h_tpk[32];             /* 返回对主机的PIN-KEY */
    char   h_tak[32];             /* 返回对主机的MAC-KEY */
    char   h_pin_block[32];       /* 返回对主机的PIN-BLOCK */
    char   h_mac_block[32];       /* 返回对主机的MAC-BLOCK */
    char   tmk[32];               /* 返回指定的Master KEY */
} HSMCMD_REP;                     /* 冗余 */

#define HSMCMDMSG_LEN    (sizeof(HSMCMD_REQ) > sizeof(HSMCMD_REP) \
             ? sizeof(HSMCMD_REQ) : sizeof(HSMCMD_REP))
typedef struct
{
    long   type;
    int    len;                   /* 实际包长(In buff) */
    char   replay;                /* 要否应答标志:0-可以没有,1-要*/
    char   buff[HSMCMDMSG_LEN+1];
} HSMCMDMSG;

typedef struct
{
    char  ip[17];
    int   port;
    char  link_mode;              /*0-短连接,1-长连接,2-密码平台短连接,3-密码平台长连接*/
    int   retry;                  /*重试次数*/
    char  idx[4];
} HSMCFG;
#endif
