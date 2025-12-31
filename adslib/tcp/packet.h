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

int ads_read_body(Body * pBody,char * filename);
int ads_read_trans(void * pTransTab);
int tran_xlate(char** pDefine,char* device,char*txcode,char*excode,char* pInput,int iInput,char*pOutput);
int tran_xlate2(char** pDefine,char* filename,char* pInput,int iInput,char* pOutput);

struct Binary_List
{
    int PosInDst;          /*目标的起始位置*/
    int LenInDst;          /*目标的长度*/
    int xbuf[256];         /*目标内容*/
    int PgmVar;            /*目标内容所在变量号,比xbuf优先*/
};
typedef struct Binary_List Binary_List;
typedef long  ADSXMLHANDLE;
#endif
