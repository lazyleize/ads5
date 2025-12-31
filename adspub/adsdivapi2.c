/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2011.2012
 *--------------------------------------------------------------------
 *
 * File Name: xsdivapi2.c
 *      Desc: 分隔符组包及拆包处理,高级API调用:分隔符->Fixed
 *      Auth: JiaYeHui
 *      Date: 2013-01-15
 *====================================================================*/
#include <string.h>
#include <stdio.h>
#include "packet.h"
#include "fn.h"

void * give_addr(int);
extern Binary_List Binary_list[16];
extern int Binary_count;
extern long g_xmlhandle;

#define XFILE "DIV-API-2"

/*------------------------------------------------------------------
 * Function Name: tran_div_2
 *        Desc: 把div报文转成内部定义报文
 *-----------------------------------------------------------------*/
int tran_div_2(TransTab * pTran,char ** pBuffer,
    char * pInput,int iInput,char * pOutput)
{
    int i,j,k,t,x;
    long l;
    char * p1;
    char * p2;
    char * p3;
    int  outlen;
    int  StrPosInSrc,LenInSrc,StrPosInDst,LenInDst,PgmVar,Fn;
    char tmpbuf[1024];
    char xmlbuf[1024];
    int  id,jd,iListno;
    char cDiv;
    char cEscape;

    outlen=0;
    Binary_count=0;

    /*
    #SrcPos SrcLen  Type    Fn  PgmVar  DstPos  DstLen  Align   Rem
    #源起始位   源长度 目标类型 变换函数号  内部变量号  目标起始位  目标长度    对齐方式  REM
    */

    /*---------------------------------------
     *检查是否正确调用
     *--------------------------------------*/
    if((pTran->Body[0].StrPosInSrc != 8585) || (pTran->Body[0].LenInSrc != 2))
    {
        err_msg("[%s:%d] Invalid call. Flag is[%d:%d](Expect [8584:1])",
            XFILE,__LINE__,pTran->Body[0].StrPosInSrc,pTran->Body[0].LenInSrc);
        return -1;
    }
    cDiv=pTran->Body[0].StrPosInDst;
    cEscape=pTran->Body[0].LenInDst;
    iListno=0;
    /*---------------------------------------
     *从第二行开始!
     *-------------------------------------*/
    for(i=1;i<pTran->body_number;i++)
    {
        /*-----------------------------------
         *检查所用div是否正确
         *----------------------------------*/
        /*iListno=pTran->Body[i].StrPosInSrc;*/
        if( (pTran->Body[i].StrPosInSrc <= 0) && (pTran->Body[i].StrPosInSrc != -2) )
        {
            err_msg("[%s:%d] [%d/%s]-xml strposinSrc number is wrong[-2]",
                XFILE,__LINE__,iListno,pTran->Body[i].Rem);
            return -1;
        }

        if(pTran->Body[i].StrPosInSrc > 0)
        {
            jd=0;
            while (pInput[id])
            {
                if(jd > 1024) jd=1024;
                xmlbuf[jd]=pInput[id];
                if( id==0 )
                {
                    if( pInput[id] == cDiv )
                    {
                        xmlbuf[jd]=0;
                        iListno++;
                        if( pTran->Body[i].StrPosInSrc == 1)
                        {
                            if(pTran->Body[i].LenInSrc < jd) 
                            { 
                                jd=pTran->Body[i].LenInSrc;
                                xmlbuf[jd]=0;
                            } 
                            p1=xmlbuf;
                            break;
                        }
                        jd=0;
                    }
                    else
                       jd++;
                 }
                 else if(pInput[id-1] != cEscape)
                 {
                     if ( pInput[id] == cDiv )
                     {
                         xmlbuf[jd]=0;
                         iListno++;
                         if( iListno == pTran->Body[i].StrPosInSrc )
                         {
                            if(pTran->Body[i].LenInSrc < jd) 
                            { 
                                jd=pTran->Body[i].LenInSrc;
                                xmlbuf[jd]=0;
                            } 
                            p1=xmlbuf;
                            break;
                         }
                         jd=0;
                      }
                      else
                          jd++;
                 }
                 else
                     jd++;
                 id++;
            }

            if(jd != 0)
                p1=NULL;
        }
        else
            p1=NULL;

        /*-----------------------------------
         *输出串位置调整---绝对位置
         *注： 分隔符没有大于0的赋值 
         *只有第一列位0，以后的位-1
         *----------------------------------*/
        /*
        if(pTran->Body[i].StrPosInDst >= 10000)
        {
            t=pTran->Body[i].StrPosInDst - 10000;
            p2=pOutput + *(int *)give_addr(t);
        }
        else if(pTran->Body[i].StrPosInDst >= 0)
            p2=pOutput + pTran->Body[i].StrPosInDst;
        */
        if(pTran->Body[i].StrPosInDst >= 0)
            p2=pOutput + pTran->Body[i].StrPosInDst;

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
                p2=p2 + LenInDst +1;
            }
            else
            {
                if(pTran->Body[i-1].LenInDst < 10000)
                    p2=p2 + pTran->Body[i-1].LenInDst +1;
                else
                {
                    t=pTran->Body[i-1].LenInDst - 10000;
                    p2=p2 + *(int *)give_addr(t);
                }
            }
        }
        if(pTran->Body[i].StrPosInDst > -2)
            LenInDst=pTran->Body[i].LenInDst;
        else
            LenInDst=0;

        /*-----------------------------
         *输入串长度调整
         *-----------------------------*/
        LenInSrc=pTran->Body[i].LenInSrc;
        PgmVar=pTran->Body[i].PgmVar;
        Fn=pTran->Body[i].Fn;
        if(LenInSrc == -1)
        {
            if(p1 == NULL)
                LenInSrc=*(int *)give_addr(PgmVar);
            else
                /*
                LenInSrc=size_field(pTran->Body[i].StrPosInSrc);
                */
                LenInSrc=0;
                ;
        }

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
        if(p1 == NULL)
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
                    err_msg("[%s:%d] at[%d] Fn[%d] failed", XFILE,__LINE__,i,Fn);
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
                    l_copy(p2,LenInDst,pTran->Body[i].Rem,j, pTran->Body[i].Align, pTran->Body[i].Type);
                    p2[LenInDst]=cDiv;
                }
            }/*从系统内部变量取值--数字,右对齐前补零*/
            else if((pTran->Body[i].Type == 'L')||
                (pTran->Body[i].Type == 'l'))
            {
                /*----------------------------
                 *执行变换函数
                 *---------------------------*/
                t=(* routine[Fn].funname)();
                if(t != 0)
                    err_msg("[%s:%d] at[%d] Fn[%d] failed", XFILE,__LINE__,i,Fn);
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
                    p2[LenInDst]=cDiv;
                }
            }
            else/*从系统内部值取值--其它类型*/
            {
                /*----------------------------
                 *执行变换函数
                 *---------------------------*/
                t=(* routine[Fn].funname)();
                if(t != 0)
                    err_msg("[%s:%d] at[%d] Fn[%d] failed", XFILE,__LINE__,i,Fn);
                if(t < -1)
                    return -1;

                /*----------------------------
                 *调整输出长度
                 *---------------------------*/
                if(pTran->Body[i].PgmVar > 10000)
                    j=give_size(pTran->Body[i].PgmVar - 10000);
                else
                    j=give_size(pTran->Body[i].PgmVar);
                if(LenInDst == -1)    /*与源长度相同*/
                    LenInDst=j;
                /*----------------------------
                 *输出
                 *---------------------------*/
                if((j>0)&&(LenInDst>0))
                {
                    p3=(char *)give_addr(PgmVar);
                    l_copy(p2,LenInDst,p3,j, pTran->Body[i].Align, pTran->Body[i].Type);
                    p2[LenInDst]=cDiv;
                }
            }
        }
        else/*从输入串中取值*/
        {
            /*---------------------------
             *内部变量赋值
             *--------------------------*/
            l=0;
            if(LenInSrc > -1)
            {
                if((pTran->Body[i].Type == 'L')||
                    (pTran->Body[i].Type == 'l'))
                {
                    if(!isndigit(p1,LenInSrc))
                    {
                        err_msg("[%s:%d] [%s]'s message len=[%d][%s] isn't digitals ",XFILE,__LINE__,pTran->Body[i].Rem,LenInSrc,xmlbuf);
                        return -1;
                    }
                    l=turnatoi(p1,LenInSrc);
                    if(PgmVar > 0)
                        *(long *)give_addr(PgmVar)=l;
                }
                else if((pTran->Body[i].Type == 'N')||
                    (pTran->Body[i].Type == 'n'))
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
                            div_copy((char *)give_addr(PgmVar)+LenInDst,
                                k-LenInDst,
                                p1,LenInSrc,
                                pTran->Body[i].Align,
                                pTran->Body[i].Type);
                        else
                            div_copy((char *)give_addr(PgmVar),k,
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
            if(LenInDst==-1)
                LenInDst=LenInSrc;    /*与源长度相同*/

            /*---------------------------
             *构造输出串
             *---------------------------*/
            if(PgmVar <= 0)
            {
                l_copy(p2,LenInDst,p1,LenInSrc, pTran->Body[i].Align, pTran->Body[i].Type);
                p2[LenInDst]=cDiv;
            }
            else
            {
                if((pTran->Body[i].Type == 'L')|| (pTran->Body[i].Type == 'l')|| (pTran->Body[i].Type == 'N')|| (pTran->Body[i].Type == 'n'))
                {
                    memset(tmpbuf,0,sizeof(tmpbuf));
                    sprintf(tmpbuf,"%020ld",l);
                    l_copy(p2,LenInDst,tmpbuf, strlen(tmpbuf),pTran->Body[i].Align, pTran->Body[i].Type);
                    p2[LenInDst]=cDiv;
                }
                else
                {
                    l_copy(p2,LenInDst,(char *)give_addr(PgmVar), LenInSrc,pTran->Body[i].Align, pTran->Body[i].Type);
                    p2[LenInDst]=cDiv;
                }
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
            outlen+= (LenInDst+1);
        else
        {
            t=LenInDst - 10000;
            outlen+= (*(int *)give_addr(t) +1);
        }
    }

    return outlen;
}

int div_copy(char *p1,int len1,char *p2,int len2,int f,int t)
{
    int i;

    for(i=0;i<len2;i++)
    {
        if((t == 'B') || (t == 'b'))
            p1[i]=p2[i];
        else
        {
            if((i<len2) && (p2[i] != 0))
                p1[i]=p2[i];
            else
               break; 
        }
    }
}

int l_copy_adddiv(char *p1,int len1,char *p2,int len2,int f,int t)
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
