/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2012.02.
 *--------------------------------------------------------------------
 *
 * File Name: identsvr.c
 *      Desc: IDENTSVR交易处理程序主控模块
 *      Auth: LeiZe
 *      Date: 2022/05/29
 *      Modi:
 *====================================================================*/
#include "ads_head.h"
#include "adsdbc.h"
#include "dbini.h"

#define XCHN_NO "010004"
#define HXCHN_NO "000000"
#define MSGLEN 6  //报文头长度

/* 定义全局变量 */
int     g_modu_type = MODU_IDENTSVR;
int     g_from_atm;
int     g_sockfd;
int     g_mid_q;

int     i_buf_in,i_buf_out;
char    p_buf_in[10240],p_buf_out[10240]; 
char    dName[64],tmMsg[128];

void    * shmptr;
struct  sockaddr_in cli_addr;

/*本机服务配置ADSSVR_ADDR ID,最大为1000*/
int     id_svr=1000;  

/* 统计交易时间*/
char    ST_T1[24],ST_T2[24],ST_OTH1[24],ST_OTH2[24];
char    ST_HX1[24],ST_HX2[24],ST_GYPAYSVRCODE[16];

char    g_db_ip[17];
char    g_db_user[64];
char    g_db_passwd[64];
int     g_db_overtime;
int     g_db_port;

int     i_buf_mon;
char    p_buf_mon[255];

/* 变量声明 */
extern  Binary_List Binary_list[16];
extern  int Binary_count;
extern  Exchange g_hostio;
extern  long g_xmlhandle;
extern  struct T_ADSP_SYS g_adsp_sys;
extern  struct T_ADSP_CHN g_adsp_chn;
extern  struct T_ADSP_JRNL g_adsp_jrnl;
extern  struct T_ADSP_TRAN g_adsp_tran;

extern  struct STRU_COMM_MON  g_stru_comm_mon;
 
/* 函数声明 */
static  void ( *func ) ();
static  void catch();

int ads_get_seq(int id,int seq);

/*-----------------------------------------------------------------------
 * M A I N 
 *----------------------------------------------------------------------*/
main(int argc,char * argv[])
{
    int  i;
    int  newsd;
    long pid;
    long l;
    int  id_limit;
    
    sigset(SIGCLD,SIG_IGN);
    sigset(SIGINT,SIG_IGN);
    sigset(SIGALRM,SIG_IGN);

    /* 启动进程 */
    ads_daemon_start();

    /* 初始化与加载各参数 */
    if((shmptr=load_shm()) == NULL)
    {
        err_msg("[%s:%d Can't load the parameter",__FILE__,__LINE__);
        exit(-1);
    }

    /* 打开数据库通讯队列 */
    if(c_open_database_ADS())
    {
        err_msg("[%s:%d] Open database error!",__FILE__,__LINE__);
        exit(-1);
    }

    /* IDENTSVR监听端口号 */
    id_limit=x_param->ADSSVR_count;
    for(i=0;i<id_limit;i++)
    {
        if(strcmp(x_param->ADSSVR_ADDR[i].id,"ADSSVR_IDENTSVR") == 0) 
        {
            id_svr=i;
            break;
        }
    }
	err_msg("[%s:%d] id_limit = %d",__FILE__,__LINE__,id_limit);
    if(i==id_limit)
    {
        err_msg("[%s:%d] Sel ADSSVR_ADDR error!",__FILE__,__LINE__);
        exit(-1);
    }

    if(ads_xbind(x_param->ADSSVR_ADDR[id_svr].port,&g_sockfd))
    {
        err_msg("[%s:%d] Init the TRN listen port faile[%d]", __FILE__,__LINE__,errno);
        exit(-1);
    }
    err_msg("[%s:%d] Listening port is %d--%d g_sockfd[%d]",__FILE__,__LINE__, 
             ntohs(x_param->ADSSVR_ADDR[id_svr].port), x_param->ADSSVR_ADDR[id_svr].port,g_sockfd);

	/*---------------------------------
     *创建到MIDService的MSGQ
     *--------------------------------*/
	if((g_mid_q=msgget((MSGKEY + MIDQ),IPC_CREAT|0666)) < 0)
	{
		err_msg("[%s:%d] Init MID-Q error!", __FILE__,__LINE__);
	}
	err_msg("[%s:%d] Init MID-Q OK",__FILE__,__LINE__);

    memset(dName,0,sizeof(dName));
    memset(ST_T1,0,sizeof(ST_T1));
    memset(ST_T2,0,sizeof(ST_T2));
    memset(ST_GYPAYSVRCODE,0,sizeof(ST_GYPAYSVRCODE));

    /*用于trace日志输出控制 */
    strcpy(dName,"identsvr");

    /* 处理交易 */
    l=0;
    for(;;l++)
    {
        i=ads_rtvjob("identsvr");
        if(i > x_param->ADSSVR_ADDR[id_svr].pro_limit)
        {
            ads_usleep(2000000);
            continue;
        }

        i=sizeof(struct sockaddr_in);

        errno=0;
        newsd=accept(g_sockfd,(struct sockaddr *)&cli_addr,(unsigned int *)&i);

        if(newsd < 0)
        {
            err_msg("[%s:%d] accept failed:%d", __FILE__,__LINE__,errno);
            close(newsd);
            continue;
        }

        /* 创建新进程处理交易 */
        if((pid=fork()) == -1)
        {
            err_msg("[%s:%d] 1st fork err:%d",__FILE__,__LINE__,errno);
            sleep(2);
            if((pid=fork()) == -1)
            {
                err_msg("[%s:%d] 2se fork err:%d",__FILE__,__LINE__,errno);
                close(newsd);
            }
            else if(pid == 0)
            {
                handle_message(newsd);
                err_msg("[%s:%d] sub process end.",__FILE__,__LINE__);
                close(g_sockfd);
                shmdt(shmptr);
                exit(0);
            }
        }
        else if(pid == 0)
        {
            handle_message(newsd);
            err_msg("[%s:%d] sub process end.",__FILE__,__LINE__);
            close(g_sockfd);
            shmdt(shmptr);
            exit(0);
        }
        ads_usleep(100000);
        close(newsd);
    }
    close(g_sockfd);
}

/*-----------------------------------------------------------------------
 * Function Name: handle_message
 *        Desc: 新进程:处理交易请求
 *----------------------------------------------------------------------*/
int handle_message(int sd)
{
    int  i,j;   
    long pid;
    int  headLen,bodyLen;   
    char sbuf[20];   

    //读取参数文件
    identsvr_get_values();
  
    /*------------------------------------------
     * Open the DataBase
     *------------------------------------------*/
    if((i=open_database(g_db_ip,g_db_user,g_db_passwd,g_db_overtime,g_db_port)))
    {
        err_msg("[%s:%d] Open DataBase error:%d!",__FILE__,__LINE__,i);
        exit(-1);
    }
    
FIRST:
    /* 系统检查 */
    i=identsvr_check_system();
    if(i == -1)
    {
        close(sd);
        return 0;
    }
    memset(ST_OTH1,0,sizeof(ST_OTH1)); 
    memset(ST_OTH2,0,sizeof(ST_OTH2));
    memset(ST_HX1,0,sizeof(ST_HX1));   
    memset(ST_HX2,0,sizeof(ST_HX2));

LOOP:
    /* 读取报文 */
    if((i_buf_in=ads_xreadlensrc(sd,p_buf_in,sizeof(p_buf_in),15,MSGLEN)) > 0)
    {
        get_nowtime(ST_T1);
        err_msg("[%s:%d] 3 ",__FILE__,__LINE__);
        TraceDump(p_buf_in,i_buf_in,"Receive From IDENTSVR-Term",g_hostio.s_ip,__FILE__,__LINE__,'1',dName,'0');

        /* 系统流水号 */
        /* 取消系统流水表记录，同时取消系统流水号 --- JiaYeHui --- 20170209 */
        /*
        g_hostio.pub_seqlen=ads_get_seq(1,1);
        g_adsp_jrnl.seq_no=g_hostio.pub_seqlen;
        */
        g_hostio.pub_seqlen=0;
        strcpy(g_hostio.pub_charseq1,"0000000000000000");

        memset(&g_stru_comm_mon,0x00,sizeof(g_stru_comm_mon));
        /* 处理部分 */
        i=proc_message(sd);
        
        if(i >= 0)
        {
            /* 交易统计 */
            get_nowtime(ST_T2);
            /*
            stat_msg_oth(dName,ST_GYPAYSVRCODE,strlen(ST_GYPAYSVRCODE),g_hostio.pub_seqlen,ST_T1+11,ST_OTH1+11,
            ST_OTH2+11,ST_HX1+11,ST_HX2+11,ST_T2+11);
            */
            stat_msg_oth_char(dName,ST_GYPAYSVRCODE,strlen(ST_GYPAYSVRCODE),g_hostio.pub_charseq1,ST_T1+11,ST_OTH1+11,
            ST_OTH2+11,ST_HX1+11,ST_HX2+11,ST_T2+11);

            strcpy(g_stru_comm_mon.chn_no,g_adsp_chn.chn_no);
            strcpy(g_stru_comm_mon.chn_name,g_adsp_chn.chn_name);
            strcpy(g_stru_comm_mon.tran_code,g_adsp_tran.tran_code);
            strcpy(g_stru_comm_mon.tran_name,g_adsp_tran.tran_name);
            memcpy(g_stru_comm_mon.trans_id,g_hostio.pub_charseq1,16);
            memcpy(g_stru_comm_mon.trans_t1,ST_T1,19);
            memcpy(g_stru_comm_mon.trans_t2,ST_T2,19);

            /* 打印监控日志 */
            //identsvr_print_mon();

            /* 监控内容赋值 */
            memset(p_buf_mon,0x00,sizeof(p_buf_mon));
            i_buf_mon= snprintf(p_buf_mon+8,sizeof(p_buf_mon)-8,"%s|%s|%s|%s|%s|%d|%d|%ld|%s|%s|%d|%s|%s|",
                                    g_stru_comm_mon.tran_code,
                                    g_stru_comm_mon.tran_name,
                                    g_stru_comm_mon.trans_id,
                                    g_stru_comm_mon.uid,
                                    g_stru_comm_mon.uid_name,
                                    g_stru_comm_mon.channel,
                                    g_stru_comm_mon.pay_mode,
                                    g_stru_comm_mon.amount,
                                    g_stru_comm_mon.trans_t1,
                                    g_stru_comm_mon.trans_t2,
                                    g_stru_comm_mon.state,
                                    g_hostio.pub_errcode,
                                    g_hostio.pub_errmsg);
            /*err_msg("[%s:%d] i_buf_mon=[%d] p_buf_mon=[%s] ",__FILE__,__LINE__,i_buf_mon,p_buf_mon+8);*/

            /* 监控内容发送 */
            p_buf_mon[0]='\x09';
            p_buf_mon[1]='\x07';
            memset(sbuf,0x00,sizeof(sbuf));   
            sprintf(sbuf,"%06d",i_buf_mon);
            memcpy(p_buf_mon+2,sbuf,6);
            i_buf_mon=i_buf_mon+8;
            //write_trans_pipe(g_mid_q,p_buf_mon,i_buf_mon);
        }

        /* 提交事务 */
        commit_trans();

        /* 关闭链接 */
        ads_usleep(100000);
        errno=0;
        close(sd);

        sd=ads_xac_count(g_sockfd,(struct sockaddr *)&cli_addr,x_param->ADSSVR_ADDR[id_svr].alive_second,x_param->ADSSVR_ADDR[id_svr].repeat_time);
        if(sd < 0)
            err_msg("[%s:%d] ads_xac_count failed: %d",__FILE__,__LINE__,sd);
        else
            goto FIRST;
    }
    else if(0 == i_buf_in)
    {
        err_msg("[%s:%d] After ads_xread no data, IP:%s PORT:%d",__FILE__,__LINE__,(char *)inet_ntoa(cli_addr.sin_addr),ntohs(cli_addr.sin_port));
        ads_usleep(10000);
        close(sd);

        sd=ads_xac_count(g_sockfd,(struct sockaddr *)&cli_addr,x_param->ADSSVR_ADDR[id_svr].alive_second,x_param->ADSSVR_ADDR[id_svr].repeat_time);
        if(sd < 0)
            err_msg("[%s:%d] ads_xac_count failed, sub process end",__FILE__,__LINE__);
        else
            goto FIRST;    
    }
    else
    {
        close(sd);
        err_msg("[%s:%d] After ads_xread failed, IP:%s ",__FILE__,__LINE__, (char *)inet_ntoa(cli_addr.sin_addr));
    }

    return 1;
}

/*--------------------------------------------------------------------------
 * Function Name: proc_message
 *          Desc: 交易处理
 *--------------------------------------------------------------------------*/
int proc_message(int i_sockfd)
{
    int  i;
    char xmlpath[256];

    /*初始化为成功*/
    strcpy(g_hostio.pub_errcode,"0000");
    strcpy(g_hostio.pub_errmsg,"交易成功");

    /* 导入xml结构 */
    if((g_xmlhandle=adsxml_Create("root"))== -1) 
    {
        err_msg("[%s:%d] [%s]'s message 初始化XML句柄失败, Chn_no[%s] ",__FILE__,__LINE__,g_hostio.s_ip,g_adsp_chn.chn_no);
        return(-1);
    }

    i=proc_message_sub(i_sockfd);
    if(i == -2)
    {
        adsxml_Destroy(g_xmlhandle);
        return(i);
    }

    /* 错误处理 */
    if(memcmp(g_hostio.pub_errcode,"0000",4) != 0)
    {
        i=identsvr_deal_err();
        if(i == -1)
        {
            adsxml_Destroy(g_xmlhandle);
            return(i);
        }
    }
    else
    {
        /* 组织报文 */
        //sprintf(xmlpath,"/outbuf/root/%s/errorcode",g_hostio.pub_trancode);
        strcpy(xmlpath,"/outbuf/root/errorcode");
        if(adsxml_SetElement(g_xmlhandle,xmlpath,g_hostio.pub_errcode) == -1)
        {
            err_msg("[%s:%d] 设置XML数据失败 [%s] ", __FILE__,__LINE__,g_hostio.pub_trancode);
            return (-1);
        }
    
        strcpy(xmlpath,"/outbuf/root/errormessage");
        if(adsxml_SetElement(g_xmlhandle,xmlpath,g_hostio.pub_errmsg) == -1)
        {
            err_msg("[%s:%d] 设置XML数据失败 [%s] ", __FILE__,__LINE__,g_hostio.pub_trancode);
            return (-1);
        }
    }

    /* 记流水 */
    /* 不记流水 --- JiaYeHui --- 20170209 */
    /*
    if(g_adsp_tran.ins_jrnl[0] == 'Y')
    {
        memcpy(g_adsp_jrnl.ret_code,g_hostio.rej_cod,4);
        if(add_rec("T_ADSP_JRNL",(char *)&g_adsp_jrnl))
        {
            err_msg("[%s:%d] Add T_ADSP_JRNL error",__FILE__,__LINE__);
            adsxml_Destroy(g_xmlhandle);
            return (-1);
        }
    }
    */

    /* 生成返回报文 */
    memset(p_buf_out,0x00,sizeof(p_buf_out));
    i_buf_out=adsxml_ExportXMLString_Encode_Nhead(g_xmlhandle,p_buf_out+MSGLEN,sizeof(p_buf_out)-MSGLEN,"/outbuf/root",1,"GB2312");
    if(i_buf_in == -1)
    {
        adsxml_Destroy(g_xmlhandle);
        err_msg("[%s:%d] [%s]'s message 导出XML数据失败, Chn_no[%s] ",__FILE__,__LINE__,g_hostio.s_ip,g_adsp_chn.chn_no);
        return (-1);
    }
    adsxml_Destroy(g_xmlhandle);
    sprintf(xmlpath,"%06d",i_buf_out);
    memcpy(p_buf_out,xmlpath,MSGLEN);
    i_buf_out += MSGLEN;


    /* 记TRACE */
    sprintf(xmlpath,"IDENTSVR-CODE=%s",g_hostio.pub_errcode);
    TraceDump(p_buf_out,i_buf_out,"Send To IDENTSVR-Term",xmlpath,__FILE__,__LINE__,'1',dName,'0');

    if(send(i_sockfd,p_buf_out,i_buf_out,0)!=i_buf_out)
    {
        err_msg("[%s:%d] Send back to %s error[%d]",__FILE__,__LINE__,g_hostio.s_ip,errno);
    }
    //err_msg("[%s:%d] 9 %s-%s",__FILE__,__LINE__, XCHN_NO,g_hostio.pub_trancode);
    /*err_msg("[%s:%d] 9-交易码[%s][%s] 返回报文 ",__FILE__,__LINE__,XCHN_NO,g_hostio.pub_trancode);*/

    return 0;
}
/*--------------------------------------------------------------------------
 * Function Name: proc_message_sub
 *          Desc: 交易子处理
 *--------------------------------------------------------------------------*/
int proc_message_sub(int i_sockfd)
{
    int  i;
    char tmtxcd[64];
    char tmexcd[64];
    char * p2;
    char * p1;
    char * p;
    char tmpbuf[256];

    memset(tmexcd,0,sizeof(tmexcd));
    /* 初始化数据检查 */
    memset(p_buf_out,0,sizeof(p_buf_out));
    p_buf_in[i_buf_in] = '\0';

    if( p_buf_in[0] != '<' )
    {
        err_msg("[%s:%d] [%s]'s 验证XML数据失败 ", __FILE__,__LINE__,g_hostio.s_ip);
        return(-2);
    }

    strcpy(tmpbuf,"/inbuf");
    if( adsxml_ImportXMLString_Encode(g_xmlhandle,p_buf_in,i_buf_in,"/inbuf","GB2312") == -1)
    {
        err_msg("[%s:%d] [%s]'s 导入XML数据失败 ", __FILE__,__LINE__,g_hostio.s_ip);
        return(-2);
    }
    
    /* 取交易码 */
    if(adsxml_GetElement(g_xmlhandle,"/inbuf/root/transcode",tmpbuf,sizeof(tmpbuf)) == -1)
    {
        err_msg("[%s:%d] [%s]'s 取XML交易码失败 ", __FILE__,__LINE__,g_hostio.s_ip);
        return(-2);
    }
    memcpy(tmtxcd,tmpbuf,sizeof(tmtxcd)-1);
    sprintf(ST_GYPAYSVRCODE,"%s",tmtxcd);

    /* 内部变量赋值 */
    strcpy(g_hostio.pub_trancode,tmtxcd);
    strcpy(g_hostio.tx_code,tmtxcd);
    strcpy(g_hostio.device,XCHN_NO);

    /* 返回交易码 --与上送相同 */
    strcpy(tmpbuf,"/outbuf/root/transcode");
    if(adsxml_SetElement(g_xmlhandle,tmpbuf,g_hostio.pub_trancode) == -1)
    {
        err_msg("[%s:%d] [%s]'s 设置XML数据失败 [%s] ", __FILE__,__LINE__,g_hostio.s_ip,g_hostio.pub_returncode);
        return (-2);
    }

    /* 检查交易码信息 */
    memset(&g_adsp_tran,0,sizeof(g_adsp_tran));
    strcpy(g_adsp_tran.chn_no,XCHN_NO);
    strcpy(g_adsp_tran.tran_code,g_hostio.tx_code);
    strcpy(g_adsp_jrnl.tx_code,g_hostio.tx_code);

    err_msg("[%s:%d] 4-交易码[%s][%s] 检查交易码信息 ",__FILE__,__LINE__,XCHN_NO,g_hostio.tx_code);

    if(sel_uni_rec("T_ADSP_TRAN",(char *)&g_adsp_tran) < 0)
    {
        sprintf(g_hostio.pub_errcode,"%s",E_APP_NO_TRANCODE);
        strcpy(g_hostio.pub_errmsg,"交易码未定义");
        err_msg("[%s:%d] Ip[%s] Err[%s][%s] ",__FILE__,__LINE__,g_hostio.s_ip,g_hostio.pub_errcode,g_hostio.pub_errmsg);
        return (-1);
    }

    /* 检查交易是否开通 */
    if(g_adsp_tran.tran_stat[0] != 'Y')
    {
        sprintf(g_hostio.pub_errcode,"%s",E_APP_NOSTART_TRAN);
        strcpy(g_hostio.pub_errmsg,"交易未启动");
        err_msg("[%s:%d] Ip[%s] Err[%s][%s] ",__FILE__,__LINE__,g_hostio.s_ip,g_hostio.pub_errcode,g_hostio.pub_errmsg);
        return (-1);
    }

	
    /* 交易码配置地址 */
    p=(char *)shmptr + sizeof(RSPARAMETER);
    /* 定位交易 */
    err_msg("[%s:%d] 5-交易码[%s][%s] 交易业务逻辑处理 ",__FILE__,__LINE__,XCHN_NO,g_hostio.tx_code);
    p1=p;
    i_buf_out=proc_transtab_done(&p1,g_adsp_chn.chn_no,tmtxcd,tmexcd,p_buf_in,i_buf_in,p_buf_out);
    if(i_buf_out < 0)
    {
        err_msg("[%s:%d] 交易码[%s][%s] 交易业务逻辑处理失败[proc_transtab_done failed]",__FILE__,__LINE__,g_adsp_chn.chn_no,tmtxcd);
		return(-1);
    }
    else if(strcmp(g_hostio.flow_flag,"1") == 0)
    {
        err_msg("[%s:%d] 交易码[%s][%s] 函数返回标志 ",__FILE__,__LINE__,XCHN_NO,g_hostio.tx_code);
        return 0;
    }
    /* 交易返回码 */
    strcpy(g_hostio.pub_returncode,((TransTab*)p1)->ret_code);

    /* 转换报文到核心 */
    err_msg("[%s:%d] 6-[%s-%s] 交易发到核心标志[%c] ",__FILE__,__LINE__,XCHN_NO,g_hostio.tx_code,g_adsp_tran.tran_hx[0]);
    if(g_adsp_tran.tran_hx[0] == 'Y')
    {
        err_msg("[%s:%d] 6-[%s-%s] 交易发到核心标志[%c] ",__FILE__,__LINE__,XCHN_NO,g_hostio.tx_code,g_adsp_tran.tran_hx[0]);
        i=proc_tran_hx(g_hostio.hx_trancode);
        if(i < 0)
            return (-1);
    }

    /* 转换从ADS返回到CFT */
    strcpy(tmtxcd,((TransTab*)p1)->ret_code);
    sprintf(g_hostio.tx_code,"%s",tmtxcd);

    /* 定位交易 */
    err_msg("[%s:%d] 7-交易码[%s][%s] 交易业务逻辑处理 ",__FILE__,__LINE__,XCHN_NO,g_hostio.tx_code);
    p2=p;
    i_buf_out=proc_transtab_done(&p2,g_adsp_chn.chn_no,tmtxcd,tmexcd,p_buf_in,i_buf_in,p_buf_out);
    if(i_buf_out < 0)
    {
        err_msg("[%s:%d] 交易码[%s][%s] 交易业务逻辑处理失败[proc_transtab_done failed]",__FILE__,__LINE__,g_adsp_chn.chn_no,tmtxcd);
        return(-1);
    }

    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: proc_tran_hx
 *        Desc: 核心报文应用处理
 *-----------------------------------------------------------------------*/
int proc_tran_hx(char *trancode)
{
    int  i;
    char tmtxcd[64];
    char tmexcd[64];
    char * p;
    char * p1;
    char * p2;
    char tmpbuf[12];
    char chn_no_hx[7];

    p1=(char *)shmptr + sizeof(RSPARAMETER);
    memset(p_buf_out,0,sizeof(p_buf_out));

    memset(tmexcd,0,sizeof(tmexcd));
    strcpy(tmtxcd,trancode);

    strcpy(g_hostio.flow_flag,"0");
    strcpy(chn_no_hx,"000000");

    /* 定位交易 */
    p=(char *)shmptr + sizeof(RSPARAMETER);
    p1=p;
    i=tran_xlate_select(&p1,chn_no_hx,tmtxcd,tmexcd);
    if(i < 0)
    {
        sprintf(g_hostio.pub_errcode,"%s",E_APP_PACK_TRANCODE);
        strcpy(g_hostio.pub_errmsg,"服务没有配置开通");
        err_msg("[%s:%d] 服务[%s]未配置 ", __FILE__,__LINE__,tmtxcd);
        return (-1);
    }

    /* 执行trans_chk */
    i=(* routine[((TransTab *)p1)->trans_chk].funname)();
    if(i < 0)
    {
        err_msg("[%s:%d] %s trans_chk[%d] failed",__FILE__,__LINE__,tmtxcd,((TransTab *)p1)->trans_chk);
        return(-1);
    }

    /* 解析报文 */
    i_buf_out=tran_pck((TransTab *)p1,&p,p_buf_in,i_buf_in,p_buf_out);
    if(i_buf_out < 0)
    {
        sprintf(g_hostio.pub_errcode,"%s",E_APP_ITEM_FALSE);
        strcpy(g_hostio.pub_errmsg,"解析报文失败");
        err_msg("[%s:%d] 报文转换错误 %s failed", __FILE__,__LINE__,tmtxcd);
        return(-1);
    }

    sprintf(tmpbuf,"%06d",i_buf_out-6);
    memcpy(p_buf_out,tmpbuf,6);
    p_buf_out[i_buf_out]=0;

    /*strcpy(dName,chn_no_hx);*/
    sprintf(tmMsg,"[%s] [%s]",dName,tmtxcd);

    /* 执行return_fun */
    i=(* routine[((TransTab *)p1)->return_func].funname)();
    if(i < 0)
    {
        err_msg("[%s:%d] %s return_fun[%d] failed",__FILE__,__LINE__,tmtxcd,((TransTab *)p1)->return_func);
        return(-1);
    }

    /* flow_flag流程标识判断 */
    if(strncmp(g_hostio.flow_flag,"1",1)==0)
    {
        /*goto XXEND;*/
        err_msg("[%s:%d] 交易码[%s][%s] 函数[%d] 返回标志 ",__FILE__,__LINE__,XCHN_NO,g_hostio.tx_code,((TransTab *)p1)->return_func);
        return(-1);
    }

    /* 发送核心 */
    if(SndAndRcv(((TransTab *)p1)->timeout) < 0)
    {
        err_msg("[%s:%d] %s 核心服务器异常",__FILE__,__LINE__,tmtxcd);
        return(-1);
    }

    /* 转换从核心返回到终端 */
    strcpy(tmtxcd,((TransTab*)p1)->ret_code);
    sprintf(g_hostio.tx_code,"%s",tmtxcd);

    /* 定位交易 */
    err_msg("[%s:%d] 8-[%s][%s] 交易业务逻辑处理 ",__FILE__,__LINE__,chn_no_hx,g_hostio.tx_code);
    p2=p;
    i_buf_out=proc_transtab_done(&p2,chn_no_hx,tmtxcd,tmexcd,p_buf_in,i_buf_in,p_buf_out);
    if(i_buf_out < 0)
    {
        err_msg("[%s:%d] [%s-%s] 交易业务逻辑处理失败[proc_transtab_done failed]",__FILE__,__LINE__,chn_no_hx,tmtxcd);
        return(-1);
    }

    /* 判断核心交易是否成功 */
    if(memcmp(g_hostio.err_code,"0000",4) != 0)
    {
        sprintf(g_hostio.pub_errcode,"%s",E_APP_TRANS_FALSE);
        strcpy(g_hostio.pub_errmsg,"银行交易失败");
        err_msg("[%s:%d] %s HX返回[%s][%s] ",__FILE__,__LINE__,tmtxcd,g_hostio.err_code,g_hostio.pub_errmsg);
        return(-1);
    }

    return 0;
}

/*---------------------------------------------------------
 * Function Name: SndAndRcv
 *        Desc: 向核心发送数据并读取返回
 *---------------------------------------------------------*/
int SndAndRcv(int timeout)
{
    int   sd;
    char  sHead2[80];

    /* 连接主机 */
    get_nowtime(ST_HX1);
    if(ads_xconnect(x_param->HOST_ADDR.ip,x_param->HOST_ADDR.port,&sd) < 0)
    {
        sprintf(g_hostio.pub_errcode,"%d",E_SOCKET_CONN);
        strcpy(g_hostio.pub_errmsg,"连接核心系统失败");
        err_msg("[%s:%d] Can't connect to[%s:%d]",__FILE__,__LINE__,x_param->HOST_ADDR.ip,x_param->HOST_ADDR.port);
        return -1;
    }

    /* 发送到HX */
    sprintf(sHead2,"IDENTSVR-CODE=%s",g_hostio.tx_code);
    TraceDump(p_buf_out,i_buf_out,"Send To Host",sHead2,__FILE__,__LINE__,'1',dName,'0');
    if(send(sd,p_buf_out,i_buf_out,0) < i_buf_out)
    {
        sprintf(g_hostio.pub_errcode,"%d",E_SOCKET_SEND);
        strcpy(g_hostio.pub_errmsg,"发送核心报文失败");
        err_msg("[%s:%d] Send to HOST error[%d]!",__FILE__,__LINE__,errno);
        close(sd);
        return -1;
    }

    /* 接收HX报文 */
    memset(p_buf_in,0,sizeof(p_buf_in));
    i_buf_in=ads_xreadlensrc(sd, p_buf_in, sizeof(p_buf_in), timeout, 6);
    if(i_buf_in < 1)
    {
        sprintf(g_hostio.pub_errcode,"%d",E_SOCKET_RECV);
        strcpy(g_hostio.pub_errmsg,"接收核心报文失败");
        err_msg("[%s:%d] Receive from HX error[%d]!",__FILE__,__LINE__,errno);
        return -1;
    }
    get_nowtime(ST_HX2);
    TraceDump(p_buf_in,i_buf_in,"Receive From HX",sHead2,__FILE__,__LINE__,'1',dName,'0');

    close(sd);
    return 0;
}

/*------------------------------------------------------------------------
 * Function Name: catch()
 *        Desc: 空函数
 *-----------------------------------------------------------------------*/
void catch()
{
}

/*---------------------------------------------------------------
 * Function Name: identsvr_deal_err()
 *          Desc: 错误处理返回报文
 *--------------------------------------------------------------*/
int identsvr_deal_err()
{
    char xmlpath[256];

    /* 组织报文 */
    strcpy(xmlpath,"/outbuf/root/errorcode");
    if(adsxml_SetElement(g_xmlhandle,xmlpath,g_hostio.pub_errcode) == -1)
    {
        err_msg("[%s:%d] 设置XML数据失败 [%s] ", __FILE__,__LINE__,g_hostio.pub_trancode);
        return (-1);
    }

    strcpy(xmlpath,"/outbuf/root/errormessage");
    if(adsxml_SetElement(g_xmlhandle,xmlpath,g_hostio.pub_errmsg) == -1)
    {
        err_msg("[%s:%d] 设置XML数据失败 [%s] ", __FILE__,__LINE__,g_hostio.pub_trancode);
        return (-1);
    }

    return 0;
}

/*---------------------------------------------------------------
 * Function Name: identsvr_check_system()
 *          Desc: 检查系统状态
 *--------------------------------------------------------------*/
int identsvr_check_system()
{
    /* 初始化 */
    memset(&g_hostio,0,sizeof(g_hostio));
    g_from_atm=getpid();

    /* 检查IP */
    memset(g_hostio.s_ip,0,sizeof(g_hostio.s_ip));
    strcpy(g_hostio.s_ip,(char *)inet_ntoa(cli_addr.sin_addr));
    
    /* 检查系统状态 */
    err_msg("[%s:%d] 1-检查系统状态 ",__FILE__,__LINE__);
    memset(&g_adsp_sys,0,sizeof(g_adsp_sys));
    if(sel_uni_rec("T_ADSP_SYS",(char *)&g_adsp_sys) < 0)
    {
        err_msg("[%s:%d] Can't load the system status!", __FILE__,__LINE__);
        return -1;
    }

    if(g_adsp_sys.adsp_stat[0] != '1')
    {
        err_msg("[%s:%d] System is Downed!",__FILE__,__LINE__);
        return -1;
    }

    /* 日期时间初始化 */
    memset(&g_adsp_jrnl,0,sizeof(g_adsp_jrnl));
    strcpy(g_adsp_jrnl.chn_no,XCHN_NO);

    /*平台时间*/
    strcpy(g_hostio.trn_date,g_adsp_sys.adsp_date);
    strcpy(g_adsp_jrnl.adsp_date,g_adsp_sys.adsp_date);

    /*本地时间*/
    ads_getdate(g_hostio.local_date);
    ads_gettime(g_hostio.local_time);
    strcpy(g_adsp_jrnl.tx_date,g_hostio.local_date);
    strcpy(g_adsp_jrnl.tx_time,g_hostio.local_time);

    /* 检查渠道信息 */
    err_msg("[%s:%d] 2-检查渠道信息[%s] ",__FILE__,__LINE__,XCHN_NO);
    memset(&g_adsp_chn,0,sizeof(g_adsp_chn));
    strcpy(g_adsp_chn.chn_no,XCHN_NO);
    if(sel_uni_rec("T_ADSP_CHN",(char *)&g_adsp_chn) < 0)
    {
        err_msg("[%s:%d] Can't load the adsp_chn status!", __FILE__,__LINE__);
        return -1;
    }

    if(g_adsp_chn.chn_stat[0] != '1')
    {
        err_msg("[%s:%d] 服务渠道[%s]未开通!",__FILE__,__LINE__,XCHN_NO);
        return -1;
    }

    /*strcpy(dName,XCHN_NO); */
    /* log.cmd-->xtrace CRS00010100000001 ----> 只用到xtrace */

    return 0;
}

/*---------------------------------------------------------------
 * Function Name: identsvr_get_values()
 *          Desc: 取参数配置
 *--------------------------------------------------------------*/
int identsvr_get_values()
{
    FILE * fp;
    char buffer[256];

    sprintf(buffer,"%s/etc/value/identsvr.cfg",getenv("WORKDIR"));

    memset(g_db_ip,0,sizeof(g_db_ip));
    memset(g_db_user,0,sizeof(g_db_user));
    memset(g_db_passwd,0,sizeof(g_db_passwd));

     /* 打开参数文件 */
    if((fp=fopen(buffer,"r")) == NULL)
    {
        fprintf(stderr,"[%s:%d] Cann't open the %s!\n",__FILE__,__LINE__,buffer);
        return -1;
    }

    /* 读入参数 */
    while(fgets(buffer,256,fp) != NULL)
    {
        if(buffer[0]=='#'||buffer[0]==' '||buffer[0]=='\n')
            continue;

        if(memcmp(buffer,"ADSNO_SERVER_IP",15) == 0)
            sscanf(buffer,"%*s %s",g_adsno_server_ip);
        if(memcmp(buffer,"ADSNO_SERVER_PORT",17) == 0)
            sscanf(buffer,"%*s %d",&g_adsno_server_port);
        if(memcmp(buffer,"ADSNO_SERVER_TIMEOUT",20) == 0)
            sscanf(buffer,"%*s %d",&g_adsno_server_timeout);
        if(memcmp(buffer,"DB_IP",5) == 0)
            sscanf(buffer,"%*s %s",g_db_ip);
        if(memcmp(buffer,"DB_USER",7) == 0)
            sscanf(buffer,"%*s %s",g_db_user);
        if(memcmp(buffer,"DB_PASSWD",9) == 0)
            sscanf(buffer,"%*s %s",g_db_passwd);
        if(memcmp(buffer,"DB_OVERTIME",11) == 0)
            sscanf(buffer,"%*s %d",&g_db_overtime);
        if(memcmp(buffer,"DB_PORT",7) == 0)
            sscanf(buffer,"%*s %d",&g_db_port);

        if(memcmp(buffer,"ADS_SMS_IP",10) == 0)
            sscanf(buffer,"%*s %s",g_ads_sms_ip);
        if(memcmp(buffer,"ADS_SMS_PORT",12) == 0)
            sscanf(buffer,"%*s %d",&g_ads_sms_port);
        if(memcmp(buffer,"ADS_SMS_TIMEOUT",15) == 0)
            sscanf(buffer,"%*s %d",&g_ads_sms_timeout);

        if(memcmp(buffer,"ADS_MEM_IP",10) == 0)
            sscanf(buffer,"%*s %s",g_ads_mem_ip);
        if(memcmp(buffer,"ADS_MEM_PORT",12) == 0)
            sscanf(buffer,"%*s %d",&g_ads_mem_port);
        if(memcmp(buffer,"ADS_MEM_TIMEOUT",15) == 0)
            sscanf(buffer,"%*s %d",&g_ads_mem_timeout);
    }
    fclose(fp);

    return 0;
}

/*---------------------------------------------------------------
 * Function Name: identsvr_print_mon()
 *          Desc: 打印监控日志
 *--------------------------------------------------------------*/
int identsvr_print_mon()
{
    err_msg("[%s:%d] chn_no=[%s] ",__FILE__,__LINE__,g_stru_comm_mon.chn_no);
    err_msg("[%s:%d] chn_name=[%s] ",__FILE__,__LINE__,g_stru_comm_mon.chn_name);
    err_msg("[%s:%d] tran_code=[%s] ",__FILE__,__LINE__,g_stru_comm_mon.tran_code);
    err_msg("[%s:%d] tran_name=[%s] ",__FILE__,__LINE__,g_stru_comm_mon.tran_name);
    err_msg("[%s:%d] trans_id=[%s] ",__FILE__,__LINE__,g_stru_comm_mon.trans_id);
    err_msg("[%s:%d] uid=[%s] ",__FILE__,__LINE__,g_stru_comm_mon.uid);
    err_msg("[%s:%d] uid_name=[%s] ",__FILE__,__LINE__,g_stru_comm_mon.uid_name);
    err_msg("[%s:%d] channel=[%d] ",__FILE__,__LINE__,g_stru_comm_mon.channel);
    err_msg("[%s:%d] pay_mode=[%d] ",__FILE__,__LINE__,g_stru_comm_mon.pay_mode);
    err_msg("[%s:%d] amount=[%ld] ",__FILE__,__LINE__,g_stru_comm_mon.amount);
    err_msg("[%s:%d] trans_t1=[%s] ",__FILE__,__LINE__,g_stru_comm_mon.trans_t1);
    err_msg("[%s:%d] trans_t2=[%s] ",__FILE__,__LINE__,g_stru_comm_mon.trans_t2);
    err_msg("[%s:%d] trans_time=[%s] ",__FILE__,__LINE__,g_stru_comm_mon.trans_time);
    err_msg("[%s:%d] state=[%d] ",__FILE__,__LINE__,g_stru_comm_mon.state);
    return 0;
}
