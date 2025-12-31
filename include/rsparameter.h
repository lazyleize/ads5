#ifndef _rsparameter_h
#define _rsparameter_h
struct RSPARAMETER
{
    int    CMD_PORT;           /*ADS接收ADSM的服务端口*/
    int    DB_SERVICE_AMOUNT;  /*数据库服务进程数*/
    int    LOG_SERVICE_AMOUNT; /*日志服务进程数*/
    int    DEVICE_AMOUNT;      /*终端渠道数*/
    int    BK_WORK_KEY_LEN;    /*LINK使用3DES则应是48,否则是16*/

    struct    ADS_ID           /*本地ADS标识*/
    {
        char id[7];
        char ver[4];
        char level;            /*级别P-生产,T/D-测试*/
    }ADS_ID;

    struct    HOST_ADDR        /*银行后台服务配置*/
    {
        char ip[17];
        int  port;
        int  err_time_current; /*当前故障次数*/
        int  err_time_limit;   /*故障限数*/
        char status;           /*最后故障类型1-通讯,2-TC77*/
    }HOST_ADDR;

    struct    MON              /*ADSM接收监控信息配置*/
    {
        char ip[17];
        int  port;
    }MON;

    int    DEBUG_count;
    struct    DEBUG            /*跟踪控制*/
    {
        char ID[20];
        char VALUE[10];
    }DEBUG[20];

    int  HSM_count;            /*加密机配置台数，最多20台*/
    struct    HSMCFG           /*加密机配置*/
    {
        char ip[17];
        int  port;
        char link_mode;        /*0-短连接,1-长连接,2-密码平台短连接,3-密码平台长连接*/
        int  retry;
        char idx[4];
        int  err_time_current; /*当前连接不成功次数*/
        int  err_time_limit;   /*故障时出错次数*/
    }HSMCFG[20];

    int  ADSCLI_count;          /*第三方服务数，最多60*/
    struct    ADSCLI_ADDR       /*第三方服务配置*/
    {
        char id[20];           /*服务标签*/
        char ip[17];           /*IP地址*/
        int  port;             /*服务端口*/
        int  timeout;          /*超时时间*/
        char link_mode;        /*0-短连接,1-长连接*/
        int  err_time_current; /*当前故障次数*/
        int  err_time_limit;   /*故障限数*/
        char status;           /*最后故障类型1-通讯,2-TC77*/
    }ADSCLI_ADDR[60];

	int  SAFE_count;          /*安全服务数，最多10*/
	struct    SAFE_ADDR       /*第三方安全服务配置*/
    {
        char id[20];           /*服务标签*/
        char ip[17];           /*IP地址*/
        int  port;             /*服务端口*/
        int  timeout;          /*超时时间*/
        char link_mode;        /*0-短连接,1-长连接*/
        int  repeat_time;      /*进程重用次数*/
    }SAFE_ADDR[10];

    int  ADSSVR_count;          /*本机服务数，最多60*/
    struct    ADSSVR_ADDR       /*本机服务配置*/
    {
        char id[20];           /*服务标签*/
        char ip[17];           /*IP地址*/
        int  port;             /*服务端口*/
        int  pro_limit;        /*进程最大数*/
        int  alive_second;     /*进程存活秒数*/
        int  repeat_time;      /*进程重用次数*/
    }ADSSVR_ADDR[60];
};
typedef struct RSPARAMETER RSPARAMETER;
RSPARAMETER * x_param;
void * load_shm();
int load_param(void *p);
/*int ads_get_seq( int id, int step );*/
#endif
