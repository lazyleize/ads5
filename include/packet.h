#ifndef _packet_h
#define _packet_h
struct Body
{
    int    StrPosInSrc;    /*源的起始位置*/
    int    LenInSrc;       /*源的长度*/
    char   Type;           /*类型*/
    int    Fn;             /*处理函数号*/
    int    PgmVar;         /*内部变量号*/
    int    StrPosInDst;    /*目标的起始位置*/
    int    LenInDst;       /*目标的长度*/
    char   Align;          /*目标的对齐方式:'0'-左,'1'-右*/
    char   Rem[256];       /*备注 --64--256--20120704-upd-*/
};
typedef struct Body Body;

struct TransTab
{
    char   tx_code[16];    /*请求交易码*/
    char   ex_code[5];     /*扩展交易码*/
    char   ret_code[16];   /*返回交易码*/
    char   device[7];      /*设备类型*/
    int    body_number;    /*定义配置文件中的项数,自动统计*/
    Body   Body[128];      /*定义配置*/
    int    trans_chk;      /*出口执行一的函数号*/
    char   from_or_to[5];  /*交易类型*/
    int    return_func;    /*出口执行二的函数号*/
    int    timeout;        /*超时秒数*/
    char   Body_file[128]; /*定义配置文件名*/
};
typedef struct TransTab TransTab;

struct Binary_List
{
    int PosInDst;          /*目标的起始位置*/
    int LenInDst;          /*目标的长度*/
    int xbuf[256];         /*目标内容*/
    int PgmVar;            /*目标内容所在变量号,比xbuf优先*/
};
typedef struct Binary_List Binary_List;
typedef long  ADSXMLHANDLE;

int ads_read_body(Body * pBody,char * filename);
int ads_read_trans(void * pTransTab);
int tran_xlate(char** pDefine,char* device,char*txcode,char*excode,char* pInput,int iInput,char*pOutput);
int tran_xlate2(char** pDefine,char* filename,char* pInput,int iInput,char* pOutput);
int tran_pck(TransTab * pTran,char ** pBuffer, char * pInput,int iInput,char * pOutput);
int tran_xlate_select(char ** pDefine,char * device,char * txcode,char *excode);
void * give_addr(int serial);
int give_size(int serial);

/*-----------------------------------------------------------------------
 * Function Name: proc_transtab_done
 *        Desc: 根据交易码配置处理
 *            (1) 先定位交易码
 *            (2) 执行trans_chk配置函数
 *            (3) 根据交易码解析报文
 *            (4) 执行retrun_func函数
 *        Input: 
 *            @ptrans 交易配置指针地址 调用时输入&p1
 *                    p1=(char *)shmptr + sizeof(RSPARAMETER); 
 *                    返回后有改变,地址变更为查找到的交易地址
 *            @chn_no 交易渠道
 *            @txcode 交易码
 *            @excode 交易扩展码
 *            @p_input  输入字符串内容
 *            @i_input  输入字符串长度
 *        Output:
 *            @p_output 输出结果
 *        Return:
 *            成功: 返回p_output字符串包长度
 *            失败: 返回-1
 *-----------------------------------------------------------------------*/
int proc_transtab_done(char **ptrans,char *chn_no,char *txcode,char *excode,char *p_input,int i_input,char *p_output);
#endif
