/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2011,2012.
 *--------------------------------------------------------------------
 *
 * File Name: sndmid.c
 *      Desc: ADS交易处理KNL模块统计预处理模块
 *      Auth: JiaYeHui
 *      Modi: 
 *
 *====================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include "adsstruct.h"
#include "adsmon.h"
#include "db_stru.h"
#include "ipcdefine.h"
#include <string.h>

#define XFILE	"SNDMID"

extern Exchange g_hostio;

/*
extern int new_LineTest;
extern int new_OEX;
*/

/*-----------------------------------------------------------------------
 * Function Name: write_newLineTest_pipe
 *		Desc: 送新版线路测试
 *-----------------------------------------------------------------------*/
write_newLineTest_pipe(int pd,char * mxtime)
{
	int i;

	struct TMSG
	{
		long mtype;
		char buf[PIPE_LEN];
	}msg_buf;
 
	memset(msg_buf.buf,' ',sizeof(msg_buf.buf)); 

	/*---------------------------------
	 *填写数据内容
	 *---------------------------------*/
    /*---JiaYeHui---20120414---upd---*/
      sprintf(msg_buf.buf,"%10.10s0800070000%20.20s%456.456s",
		g_hostio.device,
		mxtime,
		g_hostio.packet_content);

	i=strlen(msg_buf.buf);
	if(i < PIPE_LEN)
		msg_buf.buf[i] = ' ';

	/*--------------------------------
	 *发送至监控
	 *--------------------------------*/
	msg_buf.mtype=getpid();
	i=xsndmsg(pd,&msg_buf,sizeof(msg_buf));
}

/*-----------------------------------------------------------------------
 * Function Name: write_trans_pipe
 *	    Desc: 送流水至MID
 *-----------------------------------------------------------------------*/
write_trans_pipe(int pd,char *p_buf_mon,int i_buf_mon)
{
	int i;
	struct TMSG
	{
		long mtype;
		char buf[PIPE_LEN];
	}msg_buf;

	if(i_buf_mon > PIPE_LEN)
       i = PIPE_LEN-8;
    else
       i = i_buf_mon;

	msg_buf.mtype=getpid();
    memcpy(msg_buf.buf,p_buf_mon,i);
    msg_buf.buf[i]=0x00;
	//xsndmsg(pd,&msg_buf,sizeof(msg_buf));
	xsndmsg(pd,&msg_buf,i+sizeof(long));
    //xsndmsg(pd,p_buf_in,i_buf_out+sizeof(long));
}

/*-----------------------------------------------------------------------
 * Function Name: write_ex_trans_pipe
 *	    Desc: 送例外流水至监控
 *-----------------------------------------------------------------------*/
write_ex_trans_pipe(int pd)
{
	int i;

	struct TMSG
	{
		long mtype;
		char buf[PIPE_LEN];
	}msg_buf;
 
	memset(msg_buf.buf,' ',sizeof(msg_buf.buf)); 

	/*---------------------------------
	 *流水记录中退卡标志(不退卡)
	 *---------------------------------*/
    /*---JiaYeHui---20120414---upd---*/

	/*---------------------------------
	 *填写数据内容
	 *---------------------------------*/

	i=strlen(msg_buf.buf);
	if(i < PIPE_LEN)
		msg_buf.buf[i] = ' ';

	/*--------------------------------
	 *发送至监控
	 *--------------------------------*/
	msg_buf.mtype=getpid();
	i=xsndmsg(pd,&msg_buf,sizeof(msg_buf));
}
