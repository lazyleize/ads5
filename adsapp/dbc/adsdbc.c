/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2012.02.
 *--------------------------------------------------------------------
 *
 * File Name: adsdbc.c
 *      Desc: 新的数据操作客户端
 *      Auth: JiaYeHui
 *	Date: 2003/12
 *====================================================================*/
#include "ads_head.h"

/*
struct X_DBMSG
{
	long	msgid;
	char	cmd[64];
	char	table[32];
    char    text[1940];
};
typedef struct X_DBMSG X_DBMSG;
*/

extern Exchange g_hostio;
extern long g_xmlhandle;
extern struct T_ADSP_CHN  g_adsp_chn;

extern int g_from_atm;
int dbmsgqi,dbmsgqo;
static void (*func)();

/*---------------------------------------------------------------------
 * Function Name: x_catch
 *	    Desc: 信号中断调用
 *--------------------------------------------------------------------*/
void x_catch()
{
}

/*---------------------------------------------------------------------
 * Function Name: x_db()
 *	    Desc: 发送数据到DB-Service并等待返回
 *--------------------------------------------------------------------*/
int x_db(X_DBMSG * snd,X_DBMSG *rcv,int text_len,int time_out)
{
	int rc;
	int t;

    /*---JiaYeHui---20120515---del---*/
	while(msgrcv(dbmsgqo,rcv,sizeof(X_DBMSG),snd->msgid,IPC_NOWAIT)>0);
	while(msgrcv(dbmsgqi,rcv,sizeof(X_DBMSG),snd->msgid,IPC_NOWAIT)>0);

	snd->msgid=g_from_atm;
	rc=xsndmsg(dbmsgqi,snd,sizeof(snd->msgid)+
		sizeof(snd->cmd)+sizeof(snd->table)+text_len);
	if(rc < 0)
	{
        /*
		sleep(1);
		while(msgrcv(dbmsgqo,rcv,sizeof(X_DBMSG),snd->msgid,IPC_NOWAIT)>0);
		while(msgrcv(dbmsgqi,rcv,sizeof(X_DBMSG),snd->msgid,IPC_NOWAIT)>0);
		rc=msgsnd(dbmsgqi,snd,sizeof(snd->msgid)+
			sizeof(snd->cmd)+sizeof(snd->table)+text_len,0);
        */
		if(rc < 0)
		{
			err_msg("[%s:%d] Send to DB-Service error[%d],%d,%d",
				__FILE__,__LINE__,errno,dbmsgqi,snd->msgid);
			return -1;
		}
	}

    errno=0;
	t=time_out;
	func=x_catch;
	ads_signal(SIGALRM,func);
	alarm(t);
	rc=msgrcv(dbmsgqo,rcv,sizeof(X_DBMSG),snd->msgid,MSG_NOERROR);
	t=alarm(0);
	signal(SIGALRM,SIG_IGN);
	if(rc>0)
		return 0;
	else
	{
		err_msg("[%s:%d] Reply from DB-Service timeout error! time_out[%d] errno=[%d] dbmsgqo=[%d] msgid=[%ld] g_from_atm=[%ld]", 
                 __FILE__,__LINE__,time_out,errno,dbmsgqo,snd->msgid,g_from_atm);
		return -1;
	}
}

/*---------------------------------------------------------------------
 * Function Name: inzdbmsgq
 *	    Desc: 初始化到RSDBSVC的msgq
 *--------------------------------------------------------------------*/
int inzdbmsgq(int * qi,int * qo)
{
	char keyfile[100];

	if((*qi=msgget((MSGKEY + DBIQ),IPC_CREAT|0666))<0 ||
	   (*qo=msgget((MSGKEY + DBOQ),IPC_CREAT|0666))<0)
                return(-1);

	return(0);
}

/*---------------------------------------------------------------------
 * Function Name: x_memcpy
 *	    Desc: 结构赋值
 *--------------------------------------------------------------------*/
x_memcpy(X_DBMSG * dst,char * cmd,char * table,char * text,int * len)
{
	memset(dst,0,sizeof(X_DBMSG));
	dst->msgid=g_from_atm;
	memcpy(dst->cmd,cmd,strlen(cmd));
	memcpy(dst->table,table,strlen(table));
    /*---JiaYeHui---20120412---add---*/
	if(memcmp(table,"T_ADSP_SYS",10) == 0)
	{
		*len=sizeof(struct T_ADSP_SYS);
	}
    /*---JiaYeHui---20120413---add---*/
	else if(memcmp(table,"T_ADSP_CHN",10) == 0)
	{
		*len=sizeof(struct T_ADSP_CHN);
	}
    /*---JiaYeHui---20120419---add---*/
	else if(memcmp(table,"T_ADSP_JRNL",11) == 0)
	{
		*len=sizeof(struct T_ADSP_JRNL);
	}
    /*---JiaYeHui---20120424---add---*/
	else if(memcmp(table,"T_ADSP_SEQ",10) == 0)
	{
		*len=sizeof(struct T_ADSP_SEQ);
	}
    /*---JiaYeHui---20120730---add---*/
	else if(memcmp(table,"T_ADSP_SYS",10) == 0)
	{
		*len=sizeof(struct T_ADSP_KEY);
	}
    /*---JiaYeHui---20121019---add---*/
	else if(memcmp(table,"T_ADSP_TRAN",11) == 0)
	{
		*len=sizeof(struct T_ADSP_TRAN);
	}
	else if(memcmp(table,"ATMP_EHB",8) == 0)
	{
		*len=sizeof(struct ATMP_EHB);
	}
	else if(memcmp(table,"HSM_STAT",8) == 0)
	{
		*len=sizeof(struct HSM_STAT);
	}

	memcpy(dst->text,text,*len);
}

/*---------------------------------------------------------------------
 * Function Name: set_lock_mode
 *	    Desc: set_lock_mode壳
 *--------------------------------------------------------------------*/
int c_set_lock_mode(short mode)
{
	return(0);
}

/*---------------------------------------------------------------------
 * Function Name: close_database_ADS
 *	    Desc: close_database_ADS壳
 *--------------------------------------------------------------------*/
int c_close_database_ADS()
{
	return 0;
}

/*---------------------------------------------------------------------
 * Function Name: open_database_ADS
 *	    Desc: open_database_ADS壳
 *--------------------------------------------------------------------*/
int c_open_database_ADS()
{
	return (inzdbmsgq(& dbmsgqi,& dbmsgqo));
}

/*---------------------------------------------------------------------
 * Function Name: begin_trans
 *	    Desc: begin_trans壳
 *--------------------------------------------------------------------*/
int c_begin_trans()
{
	return(0);
}

/*---------------------------------------------------------------------
 * Function Name: commit_trans
 *	    Desc: commit_trans壳
 *--------------------------------------------------------------------*/
int c_commit_trans()
{
	return(0);
}

/*---------------------------------------------------------------------
 * Function Name: rollback_trans
 *	    Desc: rollback_trans壳
 *--------------------------------------------------------------------*/
int c_rollback_trans()
{
	return(0);
}

/*---------------------------------------------------------------------
 * Function Name: add_rec
 *	    Desc: add_rec壳
 *--------------------------------------------------------------------*/
int add_rec(char * table_name,char *table_stru)
{
	X_DBMSG buffer1,buffer2;
	int i,len;

	memset(&buffer1,0,sizeof(buffer1));
	memset(&buffer2,0,sizeof(buffer2));

	x_memcpy(&buffer1,"add_rec",table_name,table_stru,&len);

	i=x_db(&buffer1,&buffer2,len,10);
	if(i==0)
	{
		memcpy(&i,buffer2.table,sizeof(int));
		/*memcpy(table_stru,buffer2.text,len);*/
	}
	return i;
}

/*---------------------------------------------------------------------
 * Function Name: del_rec
 *	    Desc: del_rec壳
 *--------------------------------------------------------------------*/
int del_rec(char * table_name,char *table_stru)
{
	X_DBMSG buffer1,buffer2;
	int i,len;

	memset(&buffer1,0,sizeof(buffer1));
	memset(&buffer2,0,sizeof(buffer2));

	x_memcpy(&buffer1,"del_rec",table_name,table_stru,&len);

	i=x_db(&buffer1,&buffer2,len,10);

	return i;
}

/*---------------------------------------------------------------------
 * Function Name: update_rec
 *	    Desc: update_rec壳
 *--------------------------------------------------------------------*/
int update_rec(char * table_name,char *table_stru)
{
	X_DBMSG buffer1,buffer2;
	int i,len;

	memset(&buffer1,0,sizeof(buffer1));
	memset(&buffer2,0,sizeof(buffer2));

	x_memcpy(&buffer1,"update_rec",table_name,table_stru,&len);
	i=x_db(&buffer1,&buffer2,len,10);

	if(i==0)
	{
		memcpy(&i,buffer2.table,sizeof(int));
		memcpy(table_stru,buffer2.text,len);
	}

	return i;
}

/*---------------------------------------------------------------------
 * Function Name: sel_uni_rec
 *	    Desc: sel_uni_rec壳
 *--------------------------------------------------------------------*/
int sel_uni_rec(char * table_name,char *table_stru)
{
	X_DBMSG buffer1,buffer2;
	int i,len;

	memset(&buffer1,0,sizeof(buffer1));
	memset(&buffer2,0,sizeof(buffer2));

	x_memcpy(&buffer1,"sel_uni_rec",table_name,table_stru,&len);
	i=x_db(&buffer1,&buffer2,len,10);
	if(i==0)
	{
		memcpy(&i,buffer2.table,sizeof(int));
		memcpy(table_stru,buffer2.text,len);
	}

	return i;
}

/*---------------------------------------------------------------------
 * Function Name: sel_param
 *	    Desc: sel_param壳
 *--------------------------------------------------------------------*/
int sel_param(char * table_name,char *table_stru)
{
	X_DBMSG buffer1,buffer2;
	int i,len;

	x_memcpy(&buffer1,"sel_param",table_name,table_stru,&len);
	i=x_db(&buffer1,&buffer2,len,10);
	if(i == 0)
		memcpy(&i,buffer2.table,sizeof(int));

	return i;
}

/*---------------------------------------------------------------------
 * Function Name: sel_uni_sign
 *	    Desc: sel_uni_sign 查询是否签约
 *--------------------------------------------------------------------*/
int sel_uni_sign(char * table_name,char *table_stru)
{
	X_DBMSG buffer1,buffer2;
	int i,len;

	memset(&buffer1,0,sizeof(buffer1));
	memset(&buffer2,0,sizeof(buffer2));

	x_memcpy(&buffer1,"sel_uni_sign",table_name,table_stru,&len);
	i=x_db(&buffer1,&buffer2,len,10);
	if(i==0)
	{
		memcpy(&i,buffer2.table,sizeof(int));
		memcpy(table_stru,buffer2.text,len);
	}

	return i;
}


