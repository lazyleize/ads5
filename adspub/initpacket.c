/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2012.03
 *--------------------------------------------------------------------
 *
 * File Name: initpack.c
 *      Desc: 报文转换处理模块
 *      Auth: JiaYeHui
 *      Modi: 
 *
 *====================================================================*/
#include <string.h>
#include <stdio.h>
#include "packet.h"
#include "rsparameter.h"
#include <stdlib.h>

#include "adsstruct.h"
#include "fn.h"
#include "db_stru.h"
#include "adsmon.h"
#include "tcp/adsresp.h"

#define XFILE "INIT"

void * give_addr(int);
extern RSPARAMETER * x_param;

/* 全局定义 */
char SEQ[7];
int  Binary_count;
Binary_List Binary_list[16];

struct T_ADSP_SYS  g_adsp_sys;
struct T_ADSP_CHN  g_adsp_chn;
struct T_ADSP_SEQ  g_adsp_seq;
struct T_ADSP_TRAN g_adsp_tran;

/* 监控信息 */
struct STRU_COMM_MON  g_stru_comm_mon;

Exchange g_hostio;
long g_xmlhandle;
int  g_from_atm;

/*------------------------------------------------------------------
 * Function Name: tran_pck()
 *        Desc: 从输入串生成输出串及控制系统内部变量
 *-----------------------------------------------------------------*/
int tran_pck(TransTab * pTran,char ** pBuffer,
    char * pInput,int iInput,char * pOutput)
{
    int i,j,k,t;
    long l;
    char * p1;
    char * p2;
    char * p3;
    int    outlen;
    int StrPosInSrc,LenInSrc,StrPosInDst,LenInDst,PgmVar,Fn;
    char tmpbuf[128];

    outlen=0;
    Binary_count=0;

/* #ifdef ISO8583 */
    if(pTran->Body[0].StrPosInSrc == 8583)
    {
        if(pTran->Body[0].LenInSrc == 1)
            return(tran_8583_1(pTran,pBuffer,pInput,iInput,pOutput));
        if(pTran->Body[0].LenInSrc == 2)
            return(tran_8583_2(pTran,pBuffer,pInput,iInput,pOutput));
        if(pTran->Body[0].LenInSrc == 3)
            return(tran_8583_3(pTran,pBuffer,pInput,iInput,pOutput));
    }
/* #endif */

    if(pTran->Body[0].StrPosInSrc == 8584)
    {
        if(pTran->Body[0].LenInSrc == 1)
            return(tran_xml_1(pTran,pBuffer,pInput,iInput,pOutput));
    }

    if(pTran->Body[0].StrPosInSrc == 8585)
    {
        if(pTran->Body[0].LenInSrc == 1)
            return(tran_div_1(pTran,pBuffer,pInput,iInput,pOutput));
    }
	
    for(i=0;i<pTran->body_number;i++)
    {
        /*----------------------------
         *jump_nz:返回码不成功时跳转
         *---------------------------*/
        if(memcmp(pTran->Body[i].Rem,"/jump_nz",8) == 0)
        {
            if((memcmp((char *)give_addr(25),"0000",4) != 0) &&
                (memcmp((char *)give_addr(25),"00",2) != 0))
            {
                memset(tmpbuf,0,sizeof(tmpbuf));
                sprintf(tmpbuf,"%s/etc/conf/",getenv("WORKDIR"));
                sscanf(pTran->Body[i].Rem,"%*s %s",tmpbuf+strlen(tmpbuf));
                return(tran_xlate2(pBuffer,tmpbuf,pInput,iInput,pOutput));
            }
        }

        /*-----------------------------------
         *输入输出串位置调整---绝对位置
         *----------------------------------*/
        if(pTran->Body[i].StrPosInSrc > 20000)
            p1=(char *)give_addr(pTran->Body[i].StrPosInSrc - 20000);
        else if(pTran->Body[i].StrPosInSrc >= 10000)
        {
            t=pTran->Body[i].StrPosInSrc - 10000;
            p1=pInput + *(int *)give_addr(t);
        }
        else if(pTran->Body[i].StrPosInSrc >= 0)
            p1=pInput + pTran->Body[i].StrPosInSrc;

        if(pTran->Body[i].StrPosInDst >= 10000)
        {
            t=pTran->Body[i].StrPosInDst - 10000;
            p2=pOutput + *(int *)give_addr(t);
        }
        else if(pTran->Body[i].StrPosInDst >= 0)
            p2=pOutput + pTran->Body[i].StrPosInDst;

        /*----------------------------------
         *输入串起始位置调整---相对位置
         *---------------------------------*/
        if(pTran->Body[i].StrPosInSrc == -1)
        {
            if(pTran->Body[i-1].LenInSrc < 0)
            {
                if(LenInSrc >= 10000)
                {
                    t=LenInSrc-10000;
                    LenInSrc=*(int *)give_addr(t);
                }
                p1=p1 + LenInSrc;    /*上次实际长度*/
            }
            else
            {
                if(pTran->Body[i-1].LenInSrc < 10000)
                    p1=p1 + pTran->Body[i-1].LenInSrc;
                else
                {
                    t=pTran->Body[i-1].LenInSrc - 10000;
                    p1=p1 + *(int *)give_addr(t);
                }
            }
        }

        /*-----------------------------
         *输出串位置调整---相对位置
         *----------------------------*/
        if(pTran->Body[i].StrPosInDst == -1)
        {
            if(pTran->Body[i-1].LenInDst < 0)
            {
                if(LenInDst >= 10000)
                {
                    t=LenInDst-10000;
                    LenInDst=*(int *)give_addr(t);
                }
                p2=p2 + LenInDst;
            }
            else
            {
                if(pTran->Body[i-1].LenInDst < 10000)
                    p2=p2 + pTran->Body[i-1].LenInDst;
                else
                {
                    t=pTran->Body[i-1].LenInDst - 10000;
                    p2=p2 + *(int *)give_addr(t);
                }
            }
        }

        /*-----------------------------
         *输入串长度调整
         *-----------------------------*/
        LenInDst=pTran->Body[i].LenInDst;
        LenInSrc=pTran->Body[i].LenInSrc;
        PgmVar=pTran->Body[i].PgmVar;
        Fn=pTran->Body[i].Fn;
        if(LenInSrc > 10000)
        {
            t=LenInSrc - 10000;
            LenInSrc = *(int *)give_addr(t);
        }
        if(PgmVar > 10000)
            PgmVar=PgmVar - 10000;

        /*----------------------------------
         *从系统内部或常量赋值(不使用源串)
         *---------------------------------*/
        if(pTran->Body[i].StrPosInSrc < -1)
        {
            if(pTran->Body[i].Type == 'C')    /*从常量取值*/
            {
                j=strlen(pTran->Body[i].Rem);
                if(LenInDst == -1)    /*与源长度相同*/
                    LenInDst=j;
                if(j>255) j=255;

                /*---------------------------
                 *系统内部变量赋值
                 *--------------------------*/
                if(pTran->Body[i].PgmVar > 0)
                {
                    if(pTran->Body[i].PgmVar > 10000)
                        l_copy((char *)give_addr(PgmVar)+LenInDst,
                            give_size(PgmVar)-LenInDst,
                            pTran->Body[i].Rem,
                            give_size(PgmVar)-LenInDst,
                            '0',pTran->Body[i].Type);
                    else
                        l_copy((char *)give_addr(PgmVar),give_size(PgmVar),
                            pTran->Body[i].Rem,give_size(PgmVar),'0',pTran->Body[i].Type);
                }

                /*----------------------------
                 *执行变换函数
                 *---------------------------*/
                t=(* routine[Fn].funname)();
                if(t != 0)
                    err_msg("[%s:%d] at[%d] Fn[%d] failed",XFILE,__LINE__,i,Fn);
                if(t < -1)
                    return -1;

                /*----------------------------
                 *构造目标串
                 *---------------------------*/
                if(LenInDst > 10000)
                {
                    t=LenInDst - 10000;
                    LenInDst = *(int *)give_addr(t);
                }
                if(LenInDst > 0)
                {
                    l_copy(p2,LenInDst,pTran->Body[i].Rem,j,
                    pTran->Body[i].Align,
                    pTran->Body[i].Type);
                }
            }/*从系统内部变量取值--数字,右对齐前补零*/
            else if((pTran->Body[i].Type == 'L')||(pTran->Body[i].Type == 'l'))
            {
                /*----------------------------
                 *执行变换函数
                 *---------------------------*/
                t=(* routine[Fn].funname)();
                if(t != 0)
                    err_msg("[%s:%d] at[%d] Fn[%d] failed",XFILE,__LINE__,i,Fn);
                if(t < -1)
                    return -1;

                /*----------------------------
                 *调整输出长度
                 *---------------------------*/
                if(LenInDst == -1)    /*与对应变量长度相同*/
                    LenInDst=give_size(PgmVar);
                if(LenInDst > 10000)
                {
                    t=LenInDst - 10000;
                    LenInDst = *(int *)give_addr(t);
                }
                /*----------------------------
                 *输出
                 *---------------------------*/
                if((give_size(PgmVar) > 0) && (LenInDst > 0))
                {
                    l=*(long *) give_addr(PgmVar);
                    turnitoa(l,p2,LenInDst);
                }
            }
            else/*从系统内部值取值--其它类型*/
            {
                /*----------------------------
                 *执行变换函数
                 *---------------------------*/
                t=(* routine[Fn].funname)();
                if(t != 0)
                    err_msg("[%s:%d] at[%d] Fn[%d] failed",XFILE,__LINE__,i,Fn);
                if(t < -1)
                    return -1;

                /*----------------------------
                 *调整输出长度
                 *---------------------------*/
                if(LenInSrc > 10000)
                { t=LenInSrc - 10000; LenInSrc = *(int *)give_addr(t); }
                if(pTran->Body[i].PgmVar > 10000)
                    j=give_size(pTran->Body[i].PgmVar - 10000);
                else
                    j=give_size(pTran->Body[i].PgmVar);
                if(LenInDst == -1)    /*与源长度相同*/
                    LenInDst=j;
                if(LenInDst == -3)    /*字符串长度*/
                    LenInDst=strlen((char *)give_addr(pTran->Body[i].PgmVar));

                /*----------------------------
                 *输出
                 *---------------------------*/
                if((j>0)&&(LenInDst>0))
                {
                    p3=(char *)give_addr(PgmVar);
                    l_copy(p2,LenInDst,p3,j, pTran->Body[i].Align, pTran->Body[i].Type);
                }
            }
        }
        else/*从输入串中取值*/
        {
            /*---------------------------
             *输入串长度调整
             *--------------------------*/
            if(LenInSrc==-1)    /*源长度由对应变量决定*/
                LenInSrc=*(int *)give_addr(PgmVar);

            /*---------------------------
             *内部变量赋值
             *--------------------------*/
            l=0;
            if((LenInSrc > -1) && ((p1 - pInput) <= iInput))
            {
                if((pTran->Body[i].Type == 'L')||
                    (pTran->Body[i].Type == 'l'))
                {
                    if(!isndigit(p1,LenInSrc))
                    {
                        l=p1 - pInput;
                        err_msg("[%s:%d] ADSP[%s] position %d(%s),len=[%d] isn't digitals,the input is %s",
                                 XFILE,__LINE__,pTran->tx_code,l,pTran->Body[i].Rem,pTran->Body[i].LenInSrc,pInput);
                        return -1;
                    }
                    l=turnatoi(p1,LenInSrc);
                    if(PgmVar > 0)
                        *(long *)give_addr(PgmVar)=l;
                }
                else if((pTran->Body[i].Type == 'N')||(pTran->Body[i].Type == 'n'))
                {
                    if(!isndigit(p1,LenInSrc))
                        l=0;
                    else
                        l=turnatoi(p1,LenInSrc);
                    if(PgmVar > 0)
                        *(long *)give_addr(PgmVar)=l;
                }
                else
                {
                    k=give_size(PgmVar);
                    if((LenInSrc>0)&&(k>0))
                    {
                        if(pTran->Body[i].PgmVar > 10000)
                            l_copy((char *)give_addr(PgmVar)+LenInDst,
                                k-LenInDst,
                                p1,LenInSrc,
                                pTran->Body[i].Align,
                                pTran->Body[i].Type);
                        else
                            l_copy((char *)give_addr(PgmVar),k,
                                p1,LenInSrc,
                                pTran->Body[i].Align,
                                pTran->Body[i].Type);
                    }
                }
            }

            /*----------------------------
             *执行变换函数
             *---------------------------*/
            t=(* routine[Fn].funname)();
            if(t != 0)
                err_msg("[%s:%d] at[%d] Fn[%d] failed",XFILE,__LINE__,i,Fn);
            if(t < -1)
                return -1;

            /*----------------------------
             *调整输出长度
             *---------------------------*/
            if(LenInSrc > 10000)
            {
                t=LenInSrc - 10000;
                LenInSrc = *(int *)give_addr(t);
            }
            if(LenInDst==-1)
                LenInDst=LenInSrc;    /*与源长度相同*/
            /*---------------------------
             *构造输出串
             *---------------------------*/
            if(PgmVar <= 0)
                l_copy(p2,LenInDst,p1,LenInSrc,
                    pTran->Body[i].Align,
                    pTran->Body[i].Type);
            else
            {
                if((pTran->Body[i].Type == 'L')||
                    (pTran->Body[i].Type == 'l')||
                    (pTran->Body[i].Type == 'N')||
                    (pTran->Body[i].Type == 'n'))
                {
                    memset(tmpbuf,0,sizeof(tmpbuf));
                    sprintf(tmpbuf,"%020ld",l);
                    l_copy(p2,LenInDst,tmpbuf,
                    strlen(tmpbuf),pTran->Body[i].Align,
                        pTran->Body[i].Type);
                }
                else
                l_copy(p2,LenInDst,(char *)give_addr(PgmVar),
                    LenInSrc,pTran->Body[i].Align,
                    pTran->Body[i].Type);
            }
        }

        /*----------------------------------
         *二进制字段记录
         *--------------------------------*/
        if((pTran->Body[i].Type == 'B')||(pTran->Body[i].Type == 'b'))
        {
            if(Binary_count < 15)
            {
                Binary_list[Binary_count].PosInDst=p2-pOutput;
                Binary_list[Binary_count].LenInDst=LenInDst;
                memcpy(Binary_list[Binary_count].xbuf,p2,LenInDst);
                Binary_list[Binary_count].PgmVar=PgmVar;
                Binary_count ++;
            }
        }

        if(LenInDst < 10000)
            outlen+=LenInDst;
        else
        {
            t=LenInDst - 10000;
            outlen+=*(int *)give_addr(t);
        }
    }

    return outlen;
}

/*------------------------------------------------------------------
 * Function Name: tran_xlate()
 *        Desc: 从输入串生成输出串及控制系统内部变量
 *        Retn: 输出串长度
 *-----------------------------------------------------------------*/
int tran_xlate(char ** pDefine,char * device,char * txcode,char *excode,
        char * pInput,int iInput,char * pOutput)
{
    TransTab * pp;
    char ** ppp;
    int i,j,k;

    rtrim(txcode,strlen(txcode));
    rtrim(excode,strlen(excode));
    rtrim(device,strlen(device));
    Binary_count=0;
    memcpy(&i,*pDefine,sizeof(i));
    pp=(TransTab *)(*pDefine)+sizeof(int);
    ppp=pDefine;
    for(j=0;j<i;j++)
    {
        if((strcmp(pp->device,device)==0) &&
            (strcmp(pp->tx_code,txcode)==0) &&
            (strcmp(pp->ex_code,excode)==0))
        {
            *pDefine=(char *)pp;
            k=tran_pck(pp,ppp,pInput,iInput,pOutput);
            return k;
        }
        pp++;
    }
    err_msg("[%s:%d] ADSP[%s:%s:%s] not found in sharemem, req=[%s]!",XFILE,__LINE__,device,txcode,excode,pInput);
    return 0;
}

/*------------------------------------------------------------------
 * Function Name: tran_xlate_select()
 *        Desc: 查找交易定义
 *        Retn: 输出串长度
 *-----------------------------------------------------------------*/
int tran_xlate_select(char ** pDefine,char * device,char * txcode,char *excode)
{
    TransTab * pp;
    char ** ppp;
    int i,j;

    rtrim(txcode,strlen(txcode));
    rtrim(excode,strlen(excode));
    rtrim(device,strlen(device));
    Binary_count=0;
    memcpy(&i,*pDefine,sizeof(i));
    pp=(TransTab *)(*pDefine)+sizeof(int);
    ppp=pDefine;
    for(j=0;j<i;j++)
    {
        if((strcmp(pp->device,device)==0) &&
            (strcmp(pp->tx_code,txcode)==0) &&
            (strcmp(pp->ex_code,excode)==0))
        {
            *pDefine=(char *)pp;
            return 0;
        }
        pp++;
    }
    err_msg("[%s:%d] ADSP[%s:%s:%s] not found in sharemem !",XFILE,__LINE__,device,txcode,excode);
    return -1;
}

/*-----------------------------------------------------------------------
 * Function Name: proc_transtab_done
 *        Desc: 根据交易码配置处理
 *            (1) 先定位交易码
 *            (2) 执行trans_chk配置函数
 *            (3) 根据交易码解析报文
 *            (4) 执行retrun_func函数
 *        Input: 
 *            @ptrans 交易配置指针地址 调用时输入&p1
 *                    p1=(char *)g_shmptr + sizeof(RSPARAMETER); 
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
int proc_transtab_done(char **ptrans,char *chn_no,char *txcode,char *excode,char *p_input,int i_input,char *p_output)
{
    int  i;
    int  i_buf_out=0;

    memset(p_output,0,sizeof(p_output));

    /* 定位交易 */
    i=tran_xlate_select(ptrans,chn_no,txcode,excode);
    if(i < 0)
    {
        sprintf(g_hostio.pub_errcode,"%s",E_APP_NO_TRANCODE);
        strcpy(g_hostio.pub_errmsg,"服务没有配置开通");
        err_msg("[%s:%d] Ip[%s] Err[%s][%s] ",__FILE__,__LINE__,g_hostio.s_ip,g_hostio.pub_errcode,g_hostio.pub_errmsg);
        return (-1);
    }
    strcpy(g_hostio.pub_returncode,((TransTab*)(*ptrans))->ret_code);

    /* 执行trans_chk */
    err_msg("[%s:%d] T1-[%s-%s] trans_chk[%d] ",__FILE__,__LINE__,chn_no,txcode,((TransTab *)(*ptrans))->trans_chk);
    i=(* routine[((TransTab *)(*ptrans))->trans_chk].funname)();
    if(i < 0)
    {
        err_msg("[%s:%d] T1-[%s-%s] trans_chk[%d]失败[%d]",__FILE__,__LINE__,chn_no,txcode,((TransTab *)(*ptrans))->trans_chk,i);
        return(-1);
    }
    else if(strcmp(g_hostio.flow_flag,"1") == 0)
    {
        return 0;
    }

    /* 解析报文 */
    /*err_msg("[%s:%d] T2-[%s-%s] 解析报文 ",__FILE__,__LINE__,chn_no,txcode);*/
    i_buf_out=tran_pck((TransTab *)(*ptrans),ptrans,p_input,i_input,p_output);
    if(i_buf_out < 0)
    {
        sprintf(g_hostio.pub_errcode,"%s",E_APP_ITEM_FALSE);
        strcpy(g_hostio.pub_errmsg,"解析报文失败");
        err_msg("[%s:%d] T2-[%s-%s] 解析报文失败[%d] ",__FILE__,__LINE__,chn_no,txcode,i_buf_out);
        return(-1);
    }

    /* 执行return_fun */
    err_msg("[%s:%d] T3-[%s-%s] return_func[%d] ",__FILE__,__LINE__,chn_no,txcode,((TransTab *)(*ptrans))->return_func);
    i=(* routine[((TransTab *)(*ptrans))->return_func].funname)();
    if(i < 0)
    {
        err_msg("[%s:%d] T3-[%s-%s] return_func[%d]失败 ",__FILE__,__LINE__,chn_no,txcode,((TransTab *)(*ptrans))->return_func,i);
        return(-1);
    }

    return i_buf_out;
}

/*------------------------------------------------------------------
 * Function Name: tran_xlate2()
 *        Desc: 从输入串生成输出串及控制系统内部变量
 *              以配置文件名进行查找
 *        Retn: 输出串长度
 *-----------------------------------------------------------------*/
int tran_xlate2(char ** pDefine,char * filename,
    char * pInput,int iInput,char * pOutput)
{
    TransTab * pp;
    char ** ppp;
    int i,j,k;

    /*memset(&g_tcb2,0,sizeof(g_tcb2));*/
    rtrim(filename,strlen(filename));
    Binary_count=0;
    memcpy(&i,*pDefine,sizeof(i));
    pp=(TransTab *)(*pDefine)+sizeof(int);
    ppp=pDefine;
    for(j=0;j<i;j++)
    {
        if(strcmp(pp->Body_file,filename)==0)
        {
            *pDefine=(char *)pp;
            k=tran_pck(pp,ppp,pInput,iInput,pOutput);
            return k;
        }
        pp++;
    }
    err_msg("[%s:%d] ADSP[%s] not found in sharemem, req=[%s]!",XFILE,__LINE__,filename,pInput);
    return 0;
}

/*------------------------------------------------------------
 * Function Name: l_copy()
 *        Desc: copy char,补空格
 *-----------------------------------------------------------*/
int l_copy(char *p1,int len1,char *p2,int len2,int f,int t)
{
    int i;

    /*--------------------
     *左对齐
     *-------------------*/
    if(f=='0')
        for(i=0;i<len1;i++)
        {
            if((t == 'B') || (t == 'b'))
                p1[i]=p2[i];
            else
            {
                if((i<len2) && (p2[i] != 0))
                    p1[i]=p2[i];
                else
                    p1[i]=' ';
            }
        }
    /*--------------------
     *右对齐
     *-------------------*/
    else
    {
        for(i=0;i<=len1;i++)
        {
            if((t == 'B') || (t == 'b'))
                p1[i]=p2[i];
            else
            {
                if(((len2-i) >= 0) && (p2[len2-i] != 0))
                    p1[len1-i]=p2[len2-i];
                else
                    p1[len1-i]=' ';
            }
        }
    }
}

