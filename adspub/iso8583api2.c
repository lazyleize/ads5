/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2011,2012.
 *--------------------------------------------------------------------
 *
 * File Name: iso8583ap2.c
 *      Desc: 8583组包及拆包处理,高级API:Fixed->8583
 *      Auth: JiaYeHui
 *
 *====================================================================*/
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "iso8583.h"
#include "fn.h"

void * give_addr(int);
extern Binary_List Binary_list[16];
extern int Binary_count;

#define XFILE "ISO-API-2"

/*------------------------------------------------------------------
 * Function Name: tran_8583_2
 *	    Desc: 把内部固定格式报文转成8583格式
 *-----------------------------------------------------------------*/
int tran_8583_2(TransTab * pTran,char ** pBuffer,
	char * pInput,int iInput,char * pOutput)
{
	int i,j,k,t;
	long l;
	char * p1;
	char * p2;
	char * p3;
	int	outlen;
	int StrPosInSrc,LenInSrc,StrPosInDst,LenInDst,PgmVar,Fn;
	char tmpbuf[128];

	/*---------------------------------------
	 *检查是否正确调用
	 *--------------------------------------*/
	if((pTran->Body[0].StrPosInSrc != 8583) || 
		(pTran->Body[0].LenInSrc != 2))
	{
		err_msg("[%s:%d] Invalid call. Flag is[%d:%d](Expect [8583:2])",
			XFILE,__LINE__,pTran->Body[0].StrPosInSrc,pTran->Body[0].LenInSrc);
		return -1;
	}

	outlen=0;
	Binary_count=0;

	for(i=1;i<pTran->body_number;i++)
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
		 *输入串位置调整---绝对位置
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

		/*-----------------------------------
		 *检查所用8583字段是否正确
		 *----------------------------------*/
		if(((pTran->Body[i].StrPosInDst < 0)&&(pTran->Body[i].StrPosInDst != -2))
			||(pTran->Body[i].StrPosInDst > 128)||(pTran->Body[i].StrPosInDst == 1))
		{
			err_msg("[%s:%d] [%d/%s]-8583 Filed num is out of range[0,2-128]",
				XFILE,__LINE__,pTran->Body[i].StrPosInDst,pTran->Body[i].Rem);
			return -1;
		}

		if(pTran->Body[i].StrPosInDst != -2)
			p2=find_field(pTran->Body[i].StrPosInDst);
		else
			p2=NULL;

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
				p1=p1 + LenInSrc;	/*上次实际长度*/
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
		 *输入串长度调整
		 *-----------------------------*/
		if(pTran->Body[i].StrPosInDst > -2)
			LenInDst=pTran->Body[i].LenInDst;
		else
			LenInDst=0;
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
		StrPosInDst=pTran->Body[i].StrPosInDst;

/*printf("%d:%d==>pStrPosInSrc=%d,pStrPosInDst=%d,StrPosInDst=%d,%s\n",__LINE__,i,pTran->Body[i].StrPosInSrc,pTran->Body[i].StrPosInDst,StrPosInDst,pTran->Body[i].Rem);
*/
		/*----------------------------------
		 *从系统内部或常量赋值(不使用源串)
		 *---------------------------------*/
		if(pTran->Body[i].StrPosInSrc < -1)
		{
			if(pTran->Body[i].Type == 'C')	/*从常量取值*/
			{
				j=strlen(pTran->Body[i].Rem);
				if(LenInDst == -1)	/*与源长度相同*/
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
					err_msg("[%s:%d] at[%d] Fn[%d] failed",
						XFILE,__LINE__,i,Fn);
				if(t < -1)
					return -1;

				/*----------------------------
				 *构造目标串
				 *---------------------------*/
				if((StrPosInDst >= 0)&&(LenInDst > 0)&&(p2 != NULL))
				{
				    l_copy(p2,LenInDst,pTran->Body[i].Rem,j,
					pTran->Body[i].Align,
					pTran->Body[i].Type);
					set_bit(StrPosInDst);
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
					err_msg("[%s:%d] at[%d] Fn[%d] failed",
						XFILE,__LINE__,i,Fn);
				if(t < -1)
					return -1;

				/*----------------------------
				 *调整输出长度
				 *---------------------------*/
				if(LenInDst == -1)	/*与对应变量长度相同*/
					LenInDst=give_size(PgmVar);
				if(LenInDst > 10000)
				{
					t=LenInDst - 10000;
					LenInDst = *(int *)give_addr(t);
				}
				/*----------------------------
				 *输出
				 *---------------------------*/
				if((StrPosInDst >= 0)&&(give_size(PgmVar) > 0)
					&& (LenInDst > 0) && (p2 != NULL))
				{
					l=*(long *) give_addr(PgmVar);
					turnitoa(l,p2,LenInDst);
					set_bit(StrPosInDst);
				}
			}
			else/*从系统内部值取值--其它类型*/
			{
				/*----------------------------
				 *执行变换函数
				 *---------------------------*/
				t=(* routine[Fn].funname)();
				if(t != 0)
					err_msg("[%s:%d] at[%d] Fn[%d] failed",
						XFILE,__LINE__,i,Fn);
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
				if(pTran->Body[i].PgmVar > 10000)
					j=give_size(pTran->Body[i].PgmVar - 10000);
				else
					j=give_size(pTran->Body[i].PgmVar);
				if(LenInDst == -1)	/*与源长度相同*/
					LenInDst=j;
				/*----------------------------
				 *输出
				 *---------------------------*/
				if((StrPosInDst >= 0)&&(j>0)&&(LenInDst>0)&&(p2!=NULL))
				{
					p3=(char *)give_addr(PgmVar);
					l_copy(p2,LenInDst,p3,j,
						pTran->Body[i].Align,
						pTran->Body[i].Type);
					set_bit(StrPosInDst);
				}
			}
		}
		else/*从输入串中取值*/
		{
			/*---------------------------
			 *输入串长度调整
			 *--------------------------*/
			if(LenInSrc==-1)	/*源长度由对应变量决定*/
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
						err_msg("[%s:%d] ADSPAY[%s] position %d(%s),len=[%d] isn't digitals,the input is %s",XFILE,__LINE__,pTran->tx_code,l,pTran->Body[i].Rem,pTran->Body[i].LenInSrc,pInput);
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
				LenInDst=LenInSrc;	/*与源长度相同*/
			/*---------------------------
			 *构造输出串
			 *---------------------------*/
			if((PgmVar <= 0)&&(p2 != NULL))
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
					if(p2 != NULL)
						l_copy(p2,LenInDst,tmpbuf,
						strlen(tmpbuf),pTran->Body[i].Align,
							pTran->Body[i].Type);
				}
				else
				{
					if(p2 != NULL)
					l_copy(p2,LenInDst,(char *)give_addr(PgmVar),
						LenInSrc,pTran->Body[i].Align,
						pTran->Body[i].Type);
				}
			}
			if((StrPosInDst >= 0) && (LenInDst > 0))
				set_bit(StrPosInDst);
		}

		/*----------------------------------
		 *二进制字段记录
		 *--------------------------------*/
		if((pTran->Body[i].Type == 'B')||(pTran->Body[i].Type == 'b'))
		{
			if(Binary_count < 15)
			{
				Binary_list[Binary_count].PosInDst=pTran->Body[i].StrPosInDst;
				Binary_list[Binary_count].LenInDst=LenInDst;
				if(p2 != NULL)
					memcpy(Binary_list[Binary_count].xbuf,p2,LenInDst);
				else
					memcpy(Binary_list[Binary_count].xbuf,(char *)give_addr(PgmVar),LenInDst);
				Binary_list[Binary_count].PgmVar=PgmVar;
				Binary_count ++;
			}
		}
/*printf("[%s:%d] => %d\n",XFILE,__LINE__,LenInDst);*/
		if(LenInDst < 10000)
			outlen+=LenInDst;
		else
		{
			t=LenInDst - 10000;
			outlen+=*(int *)give_addr(t);
		}
	}
	pack8583(pOutput);
printf("outlen=%d\n",outlen);

	return outlen;
}

