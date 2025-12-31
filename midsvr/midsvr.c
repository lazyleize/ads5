/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2012.02.
 *--------------------------------------------------------------------
 *
 * File Name: midsvr.c
 *      Desc: MIDSVR监控转发处理程序
 *      Auth: JiaYeHui
 *      Date: 2017/02/22
 *      Modi:
 *====================================================================*/
#include "ads_head.h"
#include "adsdbc.h"
#include "dbini.h"

/* 定义全局变量 */
int     g_modu_type = MODU_MIDSVR;
int     g_sockfd;

char    g_mview_server_ip[17];
int     g_mview_server_port;
int     g_mview_server_timeout;
int     g_mview_server_keeplink;
int     g_mview_server_errcount;
int     g_mview_server_repcount;
int     g_mview_server_procount;

/* 函数声明 */
static  void ( *func ) ();
static  void catch();

/*-----------------------------------------------------------------------
 * M A I N 
 *----------------------------------------------------------------------*/
main(int argc,char * argv[])
{
    int  i;
    int  rc;
    char long_link_status;
    int  errcount,t,zeros,repcount;
    char errflag;
    int  qi;

    struct TMSG
    {
        long mtype;
        char buff[1024];
    }buffer;
    
    sigset(SIGCLD,SIG_IGN);
    sigset(SIGINT,SIG_IGN);
    sigset(SIGALRM,SIG_IGN);

    /* 启动进程 */
    ads_daemon_start();

    //读取参数文件
    midsvr_get_values();
    
    /*---------------------------------
      *创建到midsvr的MSGQ
      *--------------------------------*/
    if((qi=msgget(MSGKEY + MIDQ,IPC_CREAT|0666)) < 0)
    {
        err_msg("[%s:%d Init MID-Q error,resource may be low!",__FILE__,__LINE__);
        exit(-1);
    }
    err_msg("[%s:%d] OK MID-Q=%d",__FILE__,__LINE__,qi);

    zeros=0;

    /*循环开始*/
    while(1)
    {
        i=ads_rtvjob("midsvr");
        if(i < 0)
        {
            ads_usleep(10000000);
            continue;
        }
        if(i > g_mview_server_procount)
        {
            ads_usleep(20000000);
            continue;
        }

        memset(&buffer,0,sizeof(buffer));
        rc=msgrcv(qi,&buffer,sizeof(buffer),0,0);
        //rc=rc-sizeof(long);
        if(rc > PIPE_LEN)
            rc=PIPE_LEN;
        if(rc < 0)
        {
            err_msg("[%s:%d] RCV MSGQ fail",__FILE__,__LINE__);
            sleep(3);
            continue;
        }
        buffer.buff[rc]=0x00;

        /*---------------------------------
        *长连接处理
        *--------------------------------*/
        if(g_mview_server_keeplink == 1)
        {
            if(fork()==0)
            {
                /*同一进程内允许出错次数*/
                errcount=g_mview_server_errcount;
                repcount=g_mview_server_repcount;
                errflag=1;
                long_link_status = 0;
                /*------------------------------
                 *遁环开始
                 *-----------------------------*/
                while(errcount >= 0)
                {
                    /*---------------------
                     *首次建立socket
                     *--------------------*/
                    if(long_link_status == 0)
                    if(ads_xconnect(g_mview_server_ip,g_mview_server_port,&g_sockfd) < 0)
                    {
                        err_msg("[%s:%d] sock[%s:%d] error!", __FILE__,__LINE__, g_mview_server_ip,g_mview_server_port);
                        if(errflag)
                        {
                            errflag=0;
                            errcount=g_mview_server_errcount;
                        }
                        sleep(10);
                        errcount--;
                        continue;
                    }
LONG_NEXT:
                    /*--------------------
                     *发送
                     *-------------------*/
                    long_link_status = 1;
                    err_msg("[%s:%d] send[%d][%s]",__FILE__,__LINE__,rc,buffer.buff+2);
                    if(write(g_sockfd,buffer.buff,rc)<0)
                    {
                        err_msg("[%s:%d] write mview sockfd err!", __FILE__,__LINE__);
                        close(g_sockfd);
                        long_link_status = 0;
                        if(errflag)
                        {
                            errflag=0;
                            errcount=g_mview_server_errcount;
                        }
                        errcount--;
                        continue;
                    }

                    repcount--;
                    if(repcount < 0)
                        break;

                    //sleep(1);
                    /*--------------------------
                     *设定进程有效期,读取下一条记录
                     *--------------------------*/
                    memset(&buffer,0,sizeof(buffer));
                    func = catch;  
                    signal(SIGALRM,func);
                    t = 300;
                    alarm(t);
                    rc=msgrcv(qi,&buffer,sizeof(buffer),0,0);
                    t = alarm(0);
                    if(t <= 0)/*超时结束*/
                    {
                        signal(SIGALRM,SIG_IGN);
                        close(g_sockfd);
                        exit(0);
                        break;
                    }
                    if(rc > PIPE_LEN)
                        rc=PIPE_LEN;
                    if(rc < 0)
                    {
                        err_msg("[%s:%d] RCV MSGQ fail",__FILE__,__LINE__);
                        sleep(3);
                        continue;
                    }
                    buffer.buff[rc]=0x00;
                    goto LONG_NEXT;
                }
                exit(0);
            }
        }
        /*------------------------------------------
         *短连接处理
         *------------------------------------------*/
        else
        {
             err_msg("[%s:%d] 短连接不处理",__FILE__,__LINE__);
        }

        if(zeros >= 8)
        {
            zeros=0;
            sleep(60);
        }
        else
        {
            sleep(2);
            zeros++;
        }
    } //while
}

/*------------------------------------------------------------------------
 * Function Name: catch()
 *        Desc: 空函数
 *-----------------------------------------------------------------------*/
void catch()
{
}

/*---------------------------------------------------------------
 * Function Name: midsvr_get_values()
 *          Desc: 取参数配置
 *--------------------------------------------------------------*/
int midsvr_get_values()
{
    FILE * fp;
    char buffer[256];

    sprintf(buffer,"%s/etc/value/midsvr.cfg",getenv("WORKDIR"));

    memset(g_mview_server_ip,0,sizeof(g_mview_server_ip));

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

        if(memcmp(buffer,"MVIEW_SERVER_IP",15) == 0)
            sscanf(buffer,"%*s %s",g_mview_server_ip);
        if(memcmp(buffer,"MVIEW_SERVER_PORT",17) == 0)
            sscanf(buffer,"%*s %d",&g_mview_server_port);
        if(memcmp(buffer,"MVIEW_SERVER_TIMEOUT",20) == 0)
            sscanf(buffer,"%*s %d",&g_mview_server_timeout);
        if(memcmp(buffer,"MVIEW_SERVER_KEEPLINK",21) == 0)
            sscanf(buffer,"%*s %d",&g_mview_server_keeplink);
        if(memcmp(buffer,"MVIEW_SERVER_ERRCOUNT",21) == 0)
            sscanf(buffer,"%*s %d",&g_mview_server_errcount);
        if(memcmp(buffer,"MVIEW_SERVER_REPCOUNT",21) == 0)
            sscanf(buffer,"%*s %d",&g_mview_server_repcount);
        if(memcmp(buffer,"MVIEW_SERVER_PROCOUNT",21) == 0)
            sscanf(buffer,"%*s %d",&g_mview_server_procount);
    }
    fclose(fp);

    return 0;
}
