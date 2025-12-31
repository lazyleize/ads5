/*====================================================================
 * (C) Copyright XinSu science and technology co. Ltd. 2012.03
 *--------------------------------------------------------------------
 *
 * File Name: adsmem.ec
 *      Desc: 数据库服务调用进程
 *      DATE: 2012/03/02
 *      Auth: JiaYeHui
 *      Modi: 
 *====================================================================*/

#include "ads_head.h"
#include "dbini.h"
#include "adsdb.h"

int    g_modu_type = MODU_ADSMEM;

int    debug_db;
char   keyfile[100];
int    DEVICE_AMOUNT;
long   DB_SHM_SIZE;
char   LEVEL;

int  X_HSM_TIMEOUT;
int  X_HSM_OFFSET;
char X_HSM_TMK_DEFAULT[128];

int inicfg();

int main(int argc,char ** argv)
{
    int     i,pcount,xpcount;
    X_MEM   * shmptr;
    int     qi,qo;
    char    buffer[2048];

    /*------------------------------------------
     *读取进程数
     *-----------------------------------------*/
    readcfg(&xpcount);

    /*------------------------------------------
     *建立SESSION环境
     *------------------------------------------*/
    signal(SIGCLD,SIG_IGN);
    signal(SIGINT,SIG_IGN);
    sigset(SIGALRM,SIG_IGN);
    if (fork() != 0)
        exit(0);
    setsid();
    if(fork() !=0)
        exit(0);

    /*------------------------------------------
     *初始化对外服务的MSGQ
     *------------------------------------------*/
    if((qi=msgget((MSGKEY + DBIQ),IPC_CREAT|0666))<0 ||
       (qo=msgget((MSGKEY + DBOQ),IPC_CREAT|0666))<0)
    {
        err_msg("[%s:%d] Init the MSGQ error!",__FILE__,__LINE__);
        return (-1);
    }
    while(msgrcv(qi,buffer,sizeof(buffer),0,IPC_NOWAIT) !=-1);
    while(msgrcv(qo,buffer,sizeof(buffer),0,IPC_NOWAIT) !=-1);
    if(debug_db)
        err_msg("[%s:%d] Init DBIQ:%d DBOQ:%d OK",__FILE__,__LINE__,qi,qo);

    /*---------------------------------
     * 加载数据库到内存
     *--------------------------------*/
    if(fork() == 0)
    {
        /*仅进行初始化*/
        if(argc == 2 && strcmp(argv[1],"INIT") == 0)
        {
            inidb("INIT");
            exit(0);
        }
        else
        {
            inidb("0");
            exit(0);
        }
    }

    /*------------------------------------------
     *仅进行初始化
     *------------------------------------------*/
    if(argc == 2 && strcmp(argv[1],"INIT") == 0)
    {
        printf("INIT ....\n");
        return 0;
    }

    sleep(3);

    /*---------------------------------
     * 检查加载是否成功
     *---------------------------------*/
    if((i=shmget((SHMKEY + DB_SHM),DB_SHM_SIZE,0)) < 0)
    {
        err_msg("[%s:%d] Can't get the DB_SHM[%d].", __FILE__,__LINE__,errno);
        exit(0);
    }
    if((shmptr=(X_MEM *) shmat(i,(void *)0,0)) == NULL)
    {
        err_msg("[%s:%d] Can't attach the DB_SHM[%d].", __FILE__,__LINE__,errno);
        exit(0);
    }
    /*err_msg("[%s:%d] attach the DB_SHM[%d] success shmptr=[%0X].", __FILE__,__LINE__,errno,shmptr);*/

    if(((shmptr->x_adsp_sys.adsp_stat)[0]!='0')&&((shmptr->x_adsp_sys.adsp_stat)[0]!='1'))
    {
        err_msg("[%s:%d] The system status is [%c]",__FILE__,__LINE__,(shmptr->x_adsp_sys.adsp_stat)[0]);
        shmdt(shmptr);
        exit(0);
    }

    shmdt(shmptr);

    /*------------------------------------
     *检查子进程数并启动子进程
     *-----------------------------------*/
    while(1)
    {
        pcount=ads_rtvjob("adsmem");
        if(pcount < 0)
        {
            err_msg("[%s:%d] Can't retrive the count of process!", __FILE__,__LINE__);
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
                    strdb();
                    exit(0);
                    break;
                case    -1:
                    err_msg("[%s:%d] Can't start the db-serice",__FILE__,__LINE__);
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
 * Function Name: strdb()
 *        Desc: Provide the DataBase service
 *---------------------------------------------------------------*/
int strdb()
{
    int     i,j,rc,t1,t2,t3;
    int     qi,qo;
    char    * sp1;
    X_MEM   * shmptr;
    X_DBMSG buffer;
    struct  HSM_STAT hsm_stat;

    /*-------------------------------
     * Load the Cache
     *-------------------------------*/
    if((i=shmget((SHMKEY + DB_SHM),DB_SHM_SIZE,0666|IPC_CREAT)) < 0)
    {
        err_msg("[%s:%d] Can't get the DB_SHM[%d].", __FILE__,__LINE__,errno);
        exit(-1);
    }

    if((shmptr=(X_MEM *) shmat(i,(void *)0,0)) == NULL)
    {
        err_msg("[%s:%d] Load the DB-Cache error[%d].", __FILE__,__LINE__,errno);
        exit(-1);
    }

    /*------------------------------------------
     *获取对外服务的MSGQ
     *------------------------------------------*/
    if((qi=msgget((MSGKEY + DBIQ),IPC_CREAT|0666))<0 ||
       (qo=msgget((MSGKEY + DBOQ),IPC_CREAT|0666))<0)
    {
        err_msg("[%s:%d] Init the MSGQ error!",__FILE__,__LINE__);
        return (-1);
    }

    /*------------------------------------------
     * Open the DataBase
     *------------------------------------------*/
    if(debug_db)
    {
        err_msg("[%s:%d] Dangda DataBase service start ...",__FILE__,__LINE__);
    }

    /*-------------------------------------------
     *JiaYeHui 20170331 取消数据库连接
     *-------------------------------------------*/
    /*
    if((i=open_database("192.168.1.25","ads5","mmads5",60,3306)))
    {
        err_msg("[%s:%d] Open DataBase error:%d!",__FILE__,__LINE__,i);
        exit(-1);
    }
    */

    /*    set_lock_mode(1);*/

    /*-------------------------------------------
     *开始对外服务
     *-------------------------------------------*/
    i=1000;
    while(i>0)
    {
LOOP:
         
        /*------------------------------
         *JiaYeHui 20170331 取消commit_trans
         *-----------------------------*/
        //commit_trans();
        rc=msgrcv(qi,&buffer,sizeof(buffer),0,0);
if(debug_db)
err_msg("[%s:%d] CMD:%s at %s",__FILE__,__LINE__,buffer.cmd,buffer.table);

        /*------------------------------
         *读取参数
         *-----------------------------*/
        if(memcmp(buffer.cmd,"sel_param",9) == 0)
        {
            rc=0;
            if(memcmp(buffer.table,"HSM_TIMEOUT",11) == 0)
                sprintf(buffer.text,"%d",shmptr->HSM_TIMEOUT);
            else if(memcmp(buffer.table,"HSM_OFFSET",10) == 0)
                sprintf(buffer.text,"%d",shmptr->HSM_OFFSET);
            else if(memcmp(buffer.table,"HSM_TMK_DEFAULT",15) == 0)
                sprintf(buffer.text,"%s",shmptr->HSM_TMK_DEFAULT);
            else    rc=-1;
        }
        /*------------------------------
         *添加记录
         *-----------------------------*/
        else if(memcmp(buffer.cmd,"add_rec",7) == 0)
        {
            //rc=add_rec(buffer.table,buffer.text);
            rc=0;
            if(rc != 0)
                err_msg("[%s:%d] CMD:%s at %s --ERR[sqlca.sqlcode=%d]",__FILE__,__LINE__,buffer.cmd,buffer.table,rc);

            /*---JiaYeHui---20120626---del---*/
            /*goto LOOP;*/
        }
        /*------------------------------
         *删除记录
         *-----------------------------*/
        else if(memcmp(buffer.cmd,"del_rec",7) == 0)
        {
            rc=0;
            //rc=del_rec(buffer.table,buffer.text);

            /*---JiaYeHui---20120626---del---*/
            /*goto LOOP;*/
        }
        else if(memcmp(buffer.cmd,"update_rec",10) == 0)
        {
            if(memcmp(buffer.table,"HSM_STAT",8)==0)
            {
                memcpy(&hsm_stat,buffer.text,sizeof(hsm_stat));
                for(j=0;j<20;j++)
                {
                    if(hsm_stat.index == j)
                    {
                        shmptr->x_hsm[j].normal_time = shmptr->x_hsm[j].normal_time + hsm_stat.normal_time;
                        shmptr->x_hsm[j].error_time = shmptr->x_hsm[j].error_time + hsm_stat.error_time;
                        break;
                    }
                }
            }
            else
                rc=0;
               // rc=update_rec(buffer.table,buffer.text);
        }
        else if(memcmp(buffer.cmd,"sel_uni_rec",11) == 0)
        {
            if(memcmp(buffer.table,"T_ADSP_SYS",10)==0)
            {
                memcpy(buffer.text,&(shmptr->x_adsp_sys),sizeof(shmptr->x_adsp_sys));
                rc=0;
            }
            else if(memcmp(buffer.table,"T_ADSP_CHN",10)==0)
            {
                memcpy(&t_adsp_chn,buffer.text,sizeof(t_adsp_chn));
                rc=-1;
                for(j=1;j<=(shmptr->t_chn);j++)
                {
                    if(memcmp(shmptr->x_adsp_chn[j].chn_no,t_adsp_chn.chn_no,6)==0) 
                    {
                        rc=0;
                        /*--JiaYeHui--20120814---upd---*/
                        /*memcpy(buffer.text,&(shmptr->x_adsp_chn[j]),sizeof(t_adsp_chn)+1);*/
                        memcpy(buffer.text,&(shmptr->x_adsp_chn[j]),sizeof(t_adsp_chn));
                        break;
                    }
                }
            }
            else if(memcmp(buffer.table,"T_ADSP_TRAN",11)==0)
            {
                memcpy(&t_adsp_tran,buffer.text,sizeof(t_adsp_tran));
                rc=-1;
                for(j=1;j<=(shmptr->t_tran);j++)
                {
                    rtrim((char *)&(t_adsp_tran.tran_code),15);
                    if((memcmp(shmptr->x_adsp_tran[j].chn_no,t_adsp_tran.chn_no,6)==0) &&
                       (strcmp(shmptr->x_adsp_tran[j].tran_code,t_adsp_tran.tran_code)==0))
                    {
                        rc=0;
                        memcpy(buffer.text,&(shmptr->x_adsp_tran[j]),sizeof(t_adsp_tran));
                        break;
                    }
                }
            }
            else
                rc=0;
                //rc=sel_uni_rec(buffer.table,buffer.text);
        }

        err_msg("[%s:%d] [%d] [%s]", __FILE__,__LINE__,rc,buffer.table);
        memcpy(&buffer.table,&rc,sizeof(int));
        rc=xsndmsg(qo,&buffer,sizeof(buffer));
    }

    sleep(20);
    shmdt(shmptr);
    exit(0);
}

/*---------------------------------------------------------------
 * Function Name: inidb(char *)
 *        Desc: Initialize the Database-Cache
 *---------------------------------------------------------------*/
int inidb( char *soni)
{
    int   i,j;
    X_MEM * shmptr;

    char  sql[4096];
    MYSQL_ROW sql_row;
    unsigned long *lengths;
    MYSQL_RES* pRes;
    int sql_num;

    /*------------------------------------------
     *初始化数据库缓存:1-建立共享内存
     *------------------------------------------*/
    if((i=shmget((SHMKEY + DB_SHM),DB_SHM_SIZE,0666|IPC_CREAT)) < 0)
    {
        err_msg("[%s:%d] Can't get the DB_SHM[%d].", __FILE__,__LINE__,errno);
        exit(-1);
    }

    if((shmptr=(X_MEM *) shmat(i,(void *)0,0)) == NULL)
    {
        err_msg("[%s:%d] Can't attach the DB_SHM[%d].", __FILE__,__LINE__,errno);
        exit(-1);
    }

    /*memset((char *)shmptr,0,sizeof(DB_SHM_SIZE));*/
    if(strcmp(soni,"0") == 0)
    {
        memset((char *)shmptr,0,DB_SHM_SIZE);
    }

    /*------------------------------------------
     *初始化数据库缓存:2-打开数据库
     *------------------------------------------*/
    err_msg("[%s:%d] 2-打开数据库 !",__FILE__,__LINE__);
	if((i=open_database("127.0.0.1","ads5","mmads5",15,3306)))
    {
        err_msg("[%s:%d] Open DataBase error[%d]!",__FILE__,__LINE__,i);
        return (-1);
    }

    /*------------------------------------------
     *初始化数据库缓存:3-读入T_ADSP_SYS
     *------------------------------------------*/
    err_msg("[%s:%d] 3-读入T_ADSP_SYS !",__FILE__,__LINE__);
    i=sel_uni_rec("T_ADSP_SYS",(char *)&(shmptr->x_adsp_sys));
    if(i)
    {
        err_msg("[%s:%d] Load SYS error![%d]",__FILE__,__LINE__,i);
        close_database();
        return (-1);
    }

    /*------------------------------------------
     *初始化数据库缓存:3-读入T_ADSP_CHN
     *------------------------------------------*/
    err_msg("[%s:%d] 3-读入T_ADSP_CHN !",__FILE__,__LINE__);
    strcpy(sql,"select chn_no, chn_name, chn_stat, mng_brch, vteller, vterm, beg_time, end_time,"
               " tx_off, tx_len, ex_tx_off, ex_tx_len, act_no1, act_no2, act_no3, rmrk from adsdb5.t_adsp_chn");
    CHECK(adssql_query(sql, strlen(sql)));

    //检索完整的结果集至客户端
    pRes = mysql_store_result(g_sqlhandle);
    if (pRes == NULL)
    {   
        err_msg("[%s:%d] Load CHN error![%s]",__FILE__,__LINE__,"查询结果没数据");
        close_database();
        return(0);
    }   

    //返回结果集中的行数
    sql_num = mysql_num_rows(pRes);
    if (sql_num < 1)
    {   
        mysql_free_result(pRes);
        err_msg("[%s:%d] Load CHN error![%d][%s]",__FILE__,__LINE__,sql_num,"取查询结果行数不对");
        close_database();
        return(0);
    }  

    shmptr->t_chn=0;

    //从结果集中获取下一行
    while(sql_row = mysql_fetch_row(pRes))
    {
        //取字段长度
        lengths = mysql_fetch_lengths(pRes);
        memset(&t_adsp_chn,0,sizeof(t_adsp_chn));

        strncpy(t_adsp_chn.chn_no, sql_row[0], lengths[0]);
        strncpy(t_adsp_chn.chn_name, sql_row[1], lengths[1]);
        strncpy(t_adsp_chn.chn_stat, sql_row[2], lengths[2]);
        strncpy(t_adsp_chn.mng_brch, sql_row[3], lengths[3]);
        strncpy(t_adsp_chn.vteller, sql_row[4], lengths[4]);
        strncpy(t_adsp_chn.vterm, sql_row[5], lengths[5]);
        strncpy(t_adsp_chn.beg_time, sql_row[6], lengths[6]);
        strncpy(t_adsp_chn.end_time, sql_row[7], lengths[7]);
        t_adsp_chn.tx_off=atoi(sql_row[8]);
        t_adsp_chn.tx_len=atoi(sql_row[9]);
        t_adsp_chn.ex_tx_off=atoi(sql_row[10]);
        t_adsp_chn.ex_tx_len=atoi(sql_row[11]);
        strncpy(t_adsp_chn.act_no1, sql_row[12], lengths[12]);
        strncpy(t_adsp_chn.act_no2, sql_row[13], lengths[13]);
        strncpy(t_adsp_chn.act_no3, sql_row[14], lengths[14]);
        strncpy(t_adsp_chn.rmrk, sql_row[15], lengths[15]);

        shmptr->t_chn++;
        i=shmptr->t_chn;
        memcpy((char *)&(shmptr->x_adsp_chn[i]),&t_adsp_chn,sizeof(t_adsp_chn));
    }

    //释放结果集使用的内存 
    mysql_free_result(pRes);

    /*------------------------------------------
     *初始化数据库缓存:3-读入T_ADSP_KEY
     *------------------------------------------*/
    err_msg("[%s:%d] 3-读入T_ADSP_KEY !",__FILE__,__LINE__);
    strcpy(sql,"select key_code,key_name,key_master, key1_id,key1, key2_id,key2, key3_id,key3,"
               " key4_id,key4, key5_id,key5, key6_id,key6 from adsdb5.t_adsp_key");
    CHECK(adssql_query(sql, strlen(sql)));

    //检索完整的结果集至客户端
    pRes = mysql_store_result(g_sqlhandle);
    if (pRes == NULL)
    {   
        err_msg("[%s:%d] Load KEY error![%s]",__FILE__,__LINE__,"查询结果没数据");
        close_database();
        return(0);
    }   

    //返回结果集中的行数
    sql_num = mysql_num_rows(pRes);
    if (sql_num < 1)
    {   
        mysql_free_result(pRes);
        err_msg("[%s:%d] Load KEY error![%d][%s]",__FILE__,__LINE__,sql_num,"取查询结果行数不对");
        close_database();
        return(0);
    }  

    shmptr->t_key=0;

    //从结果集中获取下一行
    while(sql_row = mysql_fetch_row(pRes))
    {
        //取字段长度
        lengths = mysql_fetch_lengths(pRes);
        memset(&t_adsp_key,0,sizeof(t_adsp_key));

        strncpy(t_adsp_key.key_code, sql_row[0], lengths[0]);
        strncpy(t_adsp_key.key_name, sql_row[1], lengths[1]);
        strncpy(t_adsp_key.key_master, sql_row[2], lengths[2]);
        strncpy(t_adsp_key.key1_id, sql_row[3], lengths[3]);
        strncpy(t_adsp_key.key1, sql_row[4], lengths[4]);
        strncpy(t_adsp_key.key2_id, sql_row[5], lengths[5]);
        strncpy(t_adsp_key.key2, sql_row[6], lengths[6]);
        strncpy(t_adsp_key.key3_id, sql_row[7], lengths[7]);
        strncpy(t_adsp_key.key3, sql_row[8], lengths[8]);
        strncpy(t_adsp_key.key4_id, sql_row[9], lengths[9]);
        strncpy(t_adsp_key.key4, sql_row[10], lengths[10]);
        strncpy(t_adsp_key.key5_id, sql_row[11], lengths[11]);
        strncpy(t_adsp_key.key5, sql_row[12], lengths[12]);
        strncpy(t_adsp_key.key6_id, sql_row[13], lengths[13]);
        strncpy(t_adsp_key.key6, sql_row[14], lengths[14]);

        shmptr->t_key++;
        i=shmptr->t_key;
        memcpy((char *)&(shmptr->x_adsp_key[i]),&t_adsp_key,sizeof(t_adsp_key));
    }

    //释放结果集使用的内存 
    mysql_free_result(pRes);

    /*---JiaYeHui---20121019---add---*/
    /*------------------------------------------
     *初始化数据库缓存:3-读入T_ADSP_TRAN
     *------------------------------------------*/
    err_msg("[%s:%d] 3-读入T_ADSP_TRAN !",__FILE__,__LINE__);
    strcpy(sql,"select chn_no,tran_code,tran_type,tran_stat,tran_name,tran_num,tran_oth,"
               "tran_hx,ins_jrnl,flag1,flag2,rmrk from adsdb5.t_adsp_tran");
    CHECK(adssql_query(sql, strlen(sql)));

    //检索完整的结果集至客户端
    pRes = mysql_store_result(g_sqlhandle);
    if (pRes == NULL)
    {   
        err_msg("[%s:%d] Load TRAN error![%s]",__FILE__,__LINE__,"查询结果没数据");
        close_database();
        return(0);
    }   

    //返回结果集中的行数
    sql_num = mysql_num_rows(pRes);
    if (sql_num < 1)
    {   
        mysql_free_result(pRes);
        err_msg("[%s:%d] Load TRAN error![%d][%s]",__FILE__,__LINE__,sql_num,"取查询结果行数不对");
        close_database();
        return(0);
    }  

    shmptr->t_tran=0;

    //从结果集中获取下一行
    while(sql_row = mysql_fetch_row(pRes))
    {
        //取字段长度
        lengths = mysql_fetch_lengths(pRes);
        memset(&t_adsp_tran,0,sizeof(t_adsp_tran));

        strncpy(t_adsp_tran.chn_no, sql_row[0], lengths[0]);
        strncpy(t_adsp_tran.tran_code, sql_row[1], lengths[1]);
        strncpy(t_adsp_tran.tran_type, sql_row[2], lengths[2]);
        strncpy(t_adsp_tran.tran_stat, sql_row[3], lengths[3]);
        strncpy(t_adsp_tran.tran_name, sql_row[4], lengths[4]);
        t_adsp_tran.tran_num=atoi(sql_row[5]);
        strncpy(t_adsp_tran.tran_oth, sql_row[6], lengths[6]);
        strncpy(t_adsp_tran.tran_hx, sql_row[7], lengths[7]);
        strncpy(t_adsp_tran.ins_jrnl, sql_row[8], lengths[8]);
        strncpy(t_adsp_tran.flag1, sql_row[9], lengths[9]);
        strncpy(t_adsp_tran.flag2, sql_row[10], lengths[10]);
        strncpy(t_adsp_tran.rmrk, sql_row[11], lengths[11]);

        shmptr->t_tran++;
        i=shmptr->t_tran;
        memcpy((char *)&(shmptr->x_adsp_tran[i]),&t_adsp_tran,sizeof(t_adsp_tran));
    }

    /*------------------------------------------
     *初始化数据库缓存:8-设置加密机统计数据
     *------------------------------------------*/
    for(i=0;i<20;i++)
    {
        shmptr->x_hsm[i].index=i;
        shmptr->x_hsm[i].normal_time=0;
        shmptr->x_hsm[i].error_time=0;
    }

    /*-------------------------------------------
     *初始化数据库缓存:9-读入其它文本参数
     *------------------------------------------*/
    inicfg();
    shmptr->HSM_TIMEOUT=X_HSM_TIMEOUT;
    shmptr->HSM_OFFSET=X_HSM_OFFSET;
    memcpy(shmptr->HSM_TMK_DEFAULT,X_HSM_TMK_DEFAULT,sizeof(X_HSM_TMK_DEFAULT));
    /*-----------------------------------------
     * end
     *----------------------------------------*/
    shmdt(shmptr);
    err_msg("[%s:%d] 4-关闭数据库 !",__FILE__,__LINE__);
    close_database();
    if(debug_db)
		err_msg("[%s:%d] Load memory OK",__FILE__,__LINE__);
    return (0);
}

/*---------------------------------------------------------------
 * Function Name: readcfg()
 *        Desc: Retrieve the amount of services 
 *---------------------------------------------------------------*/
int readcfg(int * xpcount)
{
    void * p;
	int nRet;
    if((p=load_shm()) == NULL)
    {
        *xpcount=2;
        err_msg("[%s:%d] Can't load the share-memory of parameters",__FILE__,__LINE__);
        return 0;
    }
    nRet = load_param(p);
    LEVEL=x_param->ADS_ID.level;

    p=(char*)p+sizeof(RSPARAMETER);
    ads_read_trans(p);
    p=(char*)p-sizeof(RSPARAMETER);

    *xpcount=((RSPARAMETER *)p)->DB_SERVICE_AMOUNT;

    if((*xpcount > 160) || (*xpcount < 1))
        *xpcount=40;

    DEVICE_AMOUNT=((RSPARAMETER *)p)->DEVICE_AMOUNT;
    DB_SHM_SIZE=sizeof(X_MEM);
    debug_db=IsDebug("DEBUG_ADSMEM");

    /*---JiaYeHui---20120716---Del-*/
    shmdt(p);
}

/*----------------------------------------------------------------------------
 * Function Name: inicfg()
 *            Desc: 读入其它文本参数
 *---------------------------------------------------------------------------*/
int inicfg()
{
    FILE * fp;
    char buffer1[512];

    /*------------------------------------------
     *etc/param.cfg
     *------------------------------------------*/
    memset(buffer1,0,sizeof(buffer1));
    sprintf(buffer1,"%s/etc/param.cfg",getenv("WORKDIR"));

    /*----------------------------
     *打开参数文件
     *--------------------------*/
    if((fp=fopen(buffer1,"r")) == NULL)
    {
        err_msg("[%s:%d] Cann't open the %s!\n",__FILE__,__LINE__,buffer1);
        return -1;
    }

    /*---------------------------
     *读入参数
     *--------------------------*/
    X_HSM_TIMEOUT=5;
    X_HSM_OFFSET=40;
    memset(X_HSM_TMK_DEFAULT,'0',sizeof(X_HSM_TMK_DEFAULT));

    while(fgets(buffer1,512,fp) != NULL)
    {
        if(buffer1[0]=='#'||buffer1[0]==' '||buffer1[0]=='\n')
            continue;

        if(memcmp(buffer1,"HSM_TIMEOUT",11) == 0)
        {
            sscanf(buffer1,"%*s %d",&(X_HSM_TIMEOUT));
            if(X_HSM_TIMEOUT < 5)    X_HSM_TIMEOUT=5;
            if(X_HSM_TIMEOUT > 30)    X_HSM_TIMEOUT=5;
        }

        if(memcmp(buffer1,"HSM_RACAL_OFFSET",16) == 0)
        {
            sscanf(buffer1,"%*s %d",&(X_HSM_OFFSET));
            if(X_HSM_OFFSET < 0)    X_HSM_OFFSET=40;
            if(X_HSM_OFFSET > 90)    X_HSM_OFFSET=40;
        }

        if(memcmp(buffer1,"HSM_TMK_DEFAULT",15) == 0)
        {
            sscanf(buffer1,"%*s %s",X_HSM_TMK_DEFAULT);
        }
    }
    fclose(fp);
}

