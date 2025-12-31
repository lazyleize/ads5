/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2012.03.03.
 *--------------------------------------------------------------------
 *
 * File Name: adslog.c
 *      Desc: 日志输出服务进程
 *      DATE: 2012/03/02
 *      Auth: JiaYeHui
 *      Modi: 
 *====================================================================*/
#include "ads_head.h"

typedef struct X_LOG X_LOG;

int xerr_doit(char debug,int modu,char *filename,char *buf);
int g_modu_type=9;

int main(int argc,char ** argv)
{
    char buffer[1024];
    int  i,pcount,xpcount;
    char keyfile[120];
    int  qi;

     /* 读取进程数 */
    readcfg(&xpcount);

    /* 建立SESSION环境 */
    signal(SIGCLD,SIG_IGN);
    signal(SIGINT,SIG_IGN);
    sigset(SIGALRM,SIG_IGN);

    /* 启动进程 */
    ads_daemon_start();

    /* 初始化对外服务的MSGQ */
    if((qi=msgget((MSGKEY + LOGQ),IPC_CREAT|0666))<0)
    {
        fprintf(stderr,"[%s:%d] Init the LOG-MSGQ error!\n", __FILE__,__LINE__);
        return (-1);
    }

    i=0;

    /* 检查子进程数并启动子进程 */
    while(1)
    {
        pcount=ads_rtvjob("adslog");
        if(pcount < 0)
        {
            fprintf(stderr,"[%s:%d] Can't retrive the count oflogservice!",__FILE__,__LINE__);
            sleep(60);
        }
        else
        {
            pcount=xpcount-pcount+1;
            if(pcount > 0)
            for(i=1;i<=pcount;i++)
            {
                switch(fork())
                {
                  case    0:
                    strlog();
                    exit(0);
                    break;
                  case    -1:
                    fprintf(stderr,"[%s:%d] Can't start logserice",__FILE__,__LINE__);
                    break;
                  default:
                    break;
                }
                sleep(1);
            }
        }
        sleep(30);
    }
}

/*---------------------------------------------------------------
 * Function Name: strlog()
 *        Desc: Provide the LOG service
 *---------------------------------------------------------------*/
int strlog()
{
    int     i,rc,qi;
    X_LOG   log;
    char    buffer[1024];
    char    keyfile[120];

    /* 初始化对外服务的MSGQ */
    if((qi=msgget((MSGKEY + LOGQ),IPC_CREAT|0666))<0)
    {
        fprintf(stderr,"[%s:%d] Init the LOG-MSGQ error!\n", __FILE__,__LINE__);
        return (-1);
    }

    i=0;
    /*---20111025-----JiaYeHui------del-------
    while(msgrcv(qi,buffer,sizeof(buffer),0,IPC_NOWAIT) !=-1)
        i++ ;
    */
    /* 开始对外服务 */
    i=1000;
    while(i>0)
    {
        errno = 0;
        memset(&log,0,sizeof(X_LOG));

        rc=msgrcv(qi,&log,sizeof(X_LOG)-sizeof(long),0,0);

        /* xerr_msg */
        if(memcmp(log.cmd,"xerr_doit",9) == 0)
        {
            memset(buffer,0,sizeof(buffer));
            if(log.len > 1023)    log.len=1023;
            memcpy(buffer,log.msg,log.len);
            xerr_doit(log.debug,log.modu,log.name,buffer);
            continue;
        }
        /* xtrace */
        else if(memcmp(log.cmd,"xtrace",6) == 0)
        {
            xtrace(log);
            continue;
        }
        /* ctrace */
        else if(memcmp(log.cmd,"ctrace",5) == 0)
        {
            ctrace(log);
            continue;
        }
        /* stat_msg */
        else if(memcmp(log.cmd,"stat_",5) == 0)
        {
            xstat(log);
            continue;
        }
    }
    exit(0);
}

/*---------------------------------------------------------------
 * Function Name: readcfg()
 *        Desc: Retrieve the amount of services 
 *---------------------------------------------------------------*/
int readcfg(int * xpcount)
{
    void * p;

    if((p=load_shm()) == NULL)
    {
        *xpcount=4;
        fprintf(stderr,"[%s:%d] Can't load the share-memory of parameters",__FILE__,__LINE__);
        return 0;
    }
    load_param(p);

    *xpcount=((RSPARAMETER *)p)->LOG_SERVICE_AMOUNT;
    if((*xpcount > 60) || (*xpcount < 1))
        *xpcount=20;

    shmdt(p);
}

/*------------------------------------------------
 * Function Name: xerr_doit
 *          Desc: 信息输出主处理
 *------------------------------------------------*/
int xerr_doit(char debug,int modu,char *filename,char *buf)
{
    int    len;
    char   datetime[20];
    FILE   *fp;
    char   date[10];
    char   logdir[128];
    char   bakname[256];

    /* 确认输出目录存在 */
    memset(date,0,sizeof(date));
    memset(logdir,0,sizeof(logdir));
    get_date(date);
    if(ConfirmLogDirExist(date,logdir)<0)
        return 0;

    /* 确定运行模块，并确定相应输出文件名 */
    if(debug != 'Y')
    switch(modu)
    {
    case MODU_COMQUERY :
        memset(filename, 0, sizeof(filename));
        sprintf(filename, "%s/comquery.err", logdir); 
        break;
    case MODU_ADSMSVR :
        memset(filename, 0, sizeof(filename));
        sprintf(filename, "%s/adsmsvr.err", logdir);
        break;
    case MODU_ADSMEM :
        memset(filename, 0, sizeof(filename));
        sprintf(filename, "%s/adsmem.err", logdir);
        break;
    case MODU_AUTHSVR:
        memset(filename, 0, sizeof(filename));
        sprintf(filename, "%s/authsvr.err", logdir); 
        break;
    case MODU_IDENTSVR:
        memset(filename, 0, sizeof(filename));
        sprintf(filename, "%s/identsvr.err", logdir); 
        break;
    case MODU_MIDSVR:
        memset(filename, 0, sizeof(filename));
        sprintf(filename, "%s/midsvr.err", logdir); 
        break;
    }
    if ((fp = fopen(filename, "a+")) == NULL)
    {
        fprintf(stderr,"can't open log file=[%s]\n",filename);
        fclose(fp);
        return 0;
    }

    /*------------------------
     *输出信息到指定文件
     *------------------------*/
    fprintf(fp, "%s\n", buf);
    fclose(fp);

    if(ads_getfilesize(filename) > LOG_FILE_SIZE)
    {
        ads_get_date_time("%y%m%d-%h%n%s.%u", logdir);
        sprintf(bakname, "%s-bak-%s", filename,logdir);

        if(rename(filename, bakname ) == -1)  
            fprintf(stderr,"[%s:%d] rename[%s] to [%s] error!\n", __FILE__,__LINE__,filename,bakname);
    }

    return 0;
}

/*------------------------------------------------
 * Function Name: ConfirmLogDirExit
 *          Desc: 判断是否存在LOG目录，如不存在则试创建之
 *------------------------------------------------*/
int ConfirmLogDirExist(char *date,char *logdir)
{
    
    char *p_env;

    /*---------------------------------------
     * Get file name
     *---------------------------------------*/
    if((p_env=(char *)getenv("WORKDIR"))==NULL)
    {
        fprintf(stderr,"can't get the WORKDIR\n");
        return -1;
    }
    strcpy(logdir,p_env);
    strcat(logdir,"/log/");
    strcat(logdir,date);
    if(access(logdir,W_OK|R_OK)<0)
    {
        if(mkdir(logdir,0755)!=0)
        {
            fprintf(stderr,"Can't create the dir %s\n",logdir);
            return -1;
        }
    }
    
    return 0;
}

/*-----------------------------------------------------------------
 * Function Name: xtrace
 *          Desc: 十六进制跟踪输出处理
 *-----------------------------------------------------------------*/
int xtrace(X_LOG log)
{
    long    i, j;
    char    szString[20];
    char    filename[50];
    FILE    *fp;
    char    date[10];
    char    logdir[128];
    char    bakname[256];

    /*------------------------------
     *初始化
     *------------------------------*/
    memset(date,0,sizeof(date));
    memset(logdir,0,sizeof(logdir));
    memset(filename,0,sizeof(filename));

    /*------------------------------
     *取目录路径
     *------------------------------*/
    get_date(date);
    if(ConfirmLogDirExist(date,logdir)<0)
        return 1;

    /*------------------------------
     *取跟踪控制参数确定文件名
     *------------------------------*/
    if(log.debug=='1')
        sprintf(filename,"%s/trace_%s",logdir,log.cmd+7);
    else
        sprintf(filename,"%s/trace",logdir);

    if ((fp = fopen(filename, "a+")) == NULL )
        return 1;

    /*-------------------------------
     *输出
     *-------------------------------*/
    fprintf(fp,"-----------------------------------------------------------------------------\n");
    fprintf(fp,"%s\n",log.name);
    memset(log.name,0,sizeof(log.name));
    memcpy(log.name,log.msg,80);
    fprintf(fp,"          %s\n",log.name);
    fprintf(fp,"-----------------------------------------------------------------------------\n");

    for(i = 80;i < log.len; i += 16)
    {
        fprintf(fp, "%08X  ",i-80);
        memset(szString,'.',16);
        for(j=0;j < 16;j ++)
        {
            int C = 0x00000020;
            if(i + j < log.len)
            {
                C = ((int)(*(log.msg + i + j)))&0x000000FF;
                fprintf(fp, "%02X ",C );
            }
            else
                fprintf(fp, "   " );

            if(j == 7)
                fprintf(fp, "- " );

            /*---20120525---JiaYeHui---upd---乱码也打印-----*/
            /*
            if(C >= 0x20 && C < 0x7f)
            */
            if(C != 0x0A)
                szString[j] = C;
        }
        szString[16] = 0;
        /*fprintf(fp," %4.4s %4.4s %4.4s %4.4s\n", szString,szString+4,szString + 8,szString + 12);*/
        fprintf(fp," %16.16s\n", szString);

        /*------------------------------
         *提前退出
         *------------------------------*/
        if((log.msg[i]==0)&&(log.msg[i-1]==0))
            i=log.len+16;
    }
    fprintf(fp,"\n");

    fclose(fp);

    if(ads_getfilesize(filename) > LOG_FILE_SIZE)
    {
        ads_get_date_time("%y%m%d-%h%n%s.%u", logdir);
        sprintf(bakname, "%s-bak-%s", filename,logdir);

        if(rename(filename, bakname ) == -1)  
            fprintf(stderr,"[%s:%d] rename[%s] to [%s] error!\n", __FILE__,__LINE__,filename,bakname);
    }

    return 0;
}

/*-----------------------------------------------------------------
 * Function Name: ctrace
 *          Desc: 非十六进制跟踪输出处理
 *-----------------------------------------------------------------*/
int ctrace(X_LOG log)
{
    long    i, j;
    char    szString[20];
    char    filename[50];
    FILE    *fp;
    char    date[10];
    char    logdir[128];
    char    bakname[256];

    /*------------------------------
     *初始化
     *------------------------------*/
    memset(date,0,sizeof(date));
    memset(logdir,0,sizeof(logdir));
    memset(filename,0,sizeof(filename));

    /*------------------------------
     *取目录路径
     *------------------------------*/
    get_date(date);
    if(ConfirmLogDirExist(date,logdir)<0)
        return 1;

    /*------------------------------
     *取跟踪控制参数确定文件名
     *------------------------------*/
    if(log.debug=='1')
        sprintf(filename,"%s/trace_%s",logdir,log.cmd+7);
    else
        sprintf(filename,"%s/trace",logdir);

    if ((fp = fopen(filename, "a+")) == NULL )
        return 1;

    /*-------------------------------
     *输出
     *-------------------------------*/
    fprintf(fp,"-----------------------------------------------------------------------------\n");
    fprintf(fp,"%s\n",log.name);
    memset(log.name,0,sizeof(log.name));
    memcpy(log.name,log.msg,80);
    fprintf(fp,"          %s\n",log.name);
    fprintf(fp,"-----------------------------------------------------------------------------\n");

    fprintf(fp,"%s\n\n",log.msg+80);

    fclose(fp);

    if(ads_getfilesize(filename) > LOG_FILE_SIZE)
    {
        ads_get_date_time("%y%m%d-%h%n%s.%u", logdir);
        sprintf(bakname, "%s-bak-%s", filename,logdir);

        if(rename(filename, bakname ) == -1)  
            fprintf(stderr,"[%s:%d] rename[%s] to [%s] error!\n", __FILE__,__LINE__,filename,bakname);
    }

    return 0;
}
/*-----------------------------------------------------------------
 * Function Name: xstat
 *          Desc: 交易统计输出
 *-----------------------------------------------------------------*/
int xstat(X_LOG log)
{
    char    filename[256];
    FILE    *fp;
    char    date[10];
    char    logdir[128];

    /*------------------------------
     *初始化
     *------------------------------*/
    memset(date,0,sizeof(date));
    memset(logdir,0,sizeof(logdir));
    memset(filename,0,sizeof(filename));

    /*------------------------------
     *取目录路径
     *------------------------------*/
    get_date(date);
    if(ConfirmLogDirExist(date,logdir)<0)
        return 1;

    /*------------------------------
     *取文件名
     *------------------------------*/
    sprintf(filename,"%s/%s",logdir,log.cmd);

    if ((fp = fopen(filename, "a+")) == NULL )
        return 1;

    /*-------------------------------
     *输出
     *-------------------------------*/
    fprintf(fp,"%s\n",log.msg);

    /*-------------------------------
     *关闭文件并退出
     *-------------------------------*/
    fclose(fp);
    return 0;
}
