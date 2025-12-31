/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2011,2012
 *--------------------------------------------------------------------
 *
 * File Name: adsshow.c
 *      Desc: 内存显示程序
 *      DATE: 2012/04/11
 *      Auth: JiaYeHui
 *      Modi: 
 *====================================================================*/
/*
#include <stdio.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <signal.h>
#include <sys/times.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/shm.h>

#include "db_stru.h"
#include "ipcdefine.h"
#include "rsparameter.h"
#include "packet.h"
*/
#include "ads_head.h"

int    g_modu_type = MODU_ADSMEM;

char    keyfile[100];
int     DEVICE_AMOUNT;
long    DB_SHM_SIZE;

void getCheckValue(char * zmkValue,int des3,char * checkValue);

struct    HSMSTATUS      /*加密机配置与状态*/
{
    char ip[17];
    int  port;
    char link_mode; /*0-短连接,1-长连接,2-密码平台短连接,3-密码平台长连接*/
    int  retry;
    char idx[4];
    int  err_time_current;  /*当前连接不成功次数*/
    int  err_time_limit;    /*故障时出错次数*/
    int     normal_time;
    int     error_time;
};

int hsmcount=0;
int g_from_atm;

int main(int argc,char ** argv)
{
    int    i,j;
    X_MEM    * shmptr;
    char    buffer[128];
    void    * p;
    void    * xxp;/*Replace p*/
    TransTab *pp;
    char    tcb_bkno[64];
    char    tcb_atmno[64];
    char    Type[64];
    char    Txcd[64];
    char    Excd[64];
    char    zmkCheckValue[64];
    int        hsm_timeout;
    int        hsm_offset;
    char    hsm_tmk_default[128];
    struct    HSMSTATUS hsmstatus[20];
    char    tmpbuffer[128];

    /*------------------------------------------
     *提示用法
     *----------------------------------------*/
    if(argc == 1)
    {
        printf("Usage: %s PARAM|TRAN|SYS|SEQ|KEY|TRANCODE\n",argv[0]);
        printf("          PARAM:show the parameters except trans and tcb at runtime\n");
        printf("          TRAN:show the transactons defined at runtime\n");
        printf("          SYS:show the t_adsp_sys stat at runtime\n");
        printf("          SEQ:show the t_adsp_seq seq_no at runtime\n");
        printf("          KEY:show the t_adsp_key enkey at runtime\n");
        printf("          TRANCODE:show the t_adsp_tran tran_code at runtime\n");
        return 0;
    }

    memset(buffer,0,sizeof(buffer));
    memset(tcb_bkno,0,sizeof(tcb_bkno));
    memset(tcb_atmno,0,sizeof(tcb_atmno));
    memset(Type,0,sizeof(Type));
    memset(Txcd,0,sizeof(Txcd));
    memset(Excd,0,sizeof(Excd));
    ads_get_dttm(buffer,1);
    /*------------------------------------------
     *读取参数部分
     *-----------------------------------------*/
    if((xxp=load_shm()) == NULL)
    {
        printf("[%s:%d] Can't load the share-memory of parameters\n",
            __FILE__,__LINE__);
        return 0;
    }
    p=xxp;

    DEVICE_AMOUNT=((RSPARAMETER *)p)->DEVICE_AMOUNT;
    DB_SHM_SIZE=sizeof(X_MEM);

    /*-----------------------------------
     *显示参数内容
     *----------------------------------*/
    if((argc >= 2)&&((strcmp(argv[1],"*ALL")==0)||(strcmp(argv[1],"ALL")==0)||
        (strcmp(argv[1],"PARAM")==0)||(strcmp(argv[1],"HSM")==0)))
    {
        if(strcmp(argv[1],"HSM") == 0)
        {
            for(i=0;i<x_param->HSM_count;i++)
            {
                memcpy(&(hsmstatus[i]),&(x_param->HSMCFG[i]),
                    sizeof(hsmstatus[i]));
            }
            hsmcount=x_param->HSM_count;
            goto TRAN;
        }

        printf("#===============================================================\n");
        printf("# The Dump of ads runtime control parameters information       =\n");
        printf("# Copyright Dangda Ltd. 2012-2012...                            =\n");
        printf("# Time:%s                                          =\n",buffer);
        printf("#===============================================================\n");

        printf("CMD-PORT\t%d\n",x_param->CMD_PORT);
        printf("DB-SERVICE-AMOUNT\t%d\n",x_param->DB_SERVICE_AMOUNT);
        printf("LOG-SERVICE-AMOUNT\t%d\n",x_param->LOG_SERVICE_AMOUNT);
        printf("DEVICE_AMOUNT\t%d\n",x_param->DEVICE_AMOUNT);
        printf("BK_WORK_KEY_LEN\t%d\n",x_param->BK_WORK_KEY_LEN);

        printf("ADS_ID\t%s %s %c\n",x_param->ADS_ID.id, x_param->ADS_ID.ver,x_param->ADS_ID.level);

        printf("HOST-ADDR\t%s %d %d/%d\n",x_param->HOST_ADDR.ip,
                x_param->HOST_ADDR.port,
                x_param->HOST_ADDR.err_time_current,
                x_param->HOST_ADDR.err_time_limit);

        printf("MON\t%s %d\n",x_param->MON.ip,x_param->MON.port);

        printf("#DEBUG amount=[%d]\n",x_param->DEBUG_count);
        for(i=0;i<x_param->DEBUG_count;i++)
            printf("%s\t%s\n",x_param->DEBUG[i].ID,x_param->DEBUG[i].VALUE);

        printf("#HSMIP amount=[%d]\n",x_param->HSM_count);
        for(i=0;i<x_param->HSM_count;i++)
        {
            printf("HSMIP\t%s\t%d\t%c\t%d\t%s\t%d/%d\n",
                    x_param->HSMCFG[i].ip,
                    x_param->HSMCFG[i].port,
                    x_param->HSMCFG[i].link_mode,
                    x_param->HSMCFG[i].retry,
                    x_param->HSMCFG[i].idx,
                    x_param->HSMCFG[i].err_time_limit,
                    x_param->HSMCFG[i].err_time_current);
            memcpy(&(hsmstatus[i]),&(x_param->HSMCFG[i]),sizeof(hsmstatus[i]));
        }
        hsmcount=x_param->HSM_count;

        printf("#ADSCLI_ADDR amount=[%d]\n",x_param->ADSCLI_count);
        for(i=0;i<x_param->ADSCLI_count;i++)
        {
            printf("ADSCLI_ADDR\t%s\t%s\t%d\t%d\t%c\t%d\t%d\t%c\n",
                    x_param->ADSCLI_ADDR[i].id,
                    x_param->ADSCLI_ADDR[i].ip,
                    x_param->ADSCLI_ADDR[i].port,
                    x_param->ADSCLI_ADDR[i].timeout,
                    x_param->ADSCLI_ADDR[i].link_mode,
                    x_param->ADSCLI_ADDR[i].err_time_current,
                    x_param->ADSCLI_ADDR[i].err_time_limit,
                    x_param->ADSCLI_ADDR[i].status);
        }

        printf("#ADSSVR_ADDR amount=[%d]\n",x_param->ADSSVR_count);
        for(i=0;i<x_param->ADSSVR_count;i++)
        {
            printf("ADSSVR_ADDR\t%s\t%s\t%d\t%d\t%d\t%d\n",
                    x_param->ADSSVR_ADDR[i].id,
                    x_param->ADSSVR_ADDR[i].ip,
                    x_param->ADSSVR_ADDR[i].port,
                    x_param->ADSSVR_ADDR[i].pro_limit,
                    x_param->ADSSVR_ADDR[i].alive_second,
                    x_param->ADSSVR_ADDR[i].repeat_time);
        }
    }

TRAN:
    /*-----------------------------------
     *显示交易定义内容
     *----------------------------------*/
    if((argc >= 2)&&((strcmp(argv[1],"*ALL")==0)||
        (strcmp(argv[1],"ALL")==0)||(strcmp(argv[1],"TRAN")==0)))
    {
        printf("#===============================================================\n");
        printf("# The Dump of ads tran control parameters                      =\n");
        printf("# Copyright Dangda Ltd. 2011-2012...                            =\n");
        printf("# Time:%s                                          =\n",buffer);
        printf("#===============================================================\n");
        sprintf(Type,"ALL");
        sprintf(Txcd,"ALL");
        sprintf(Excd,"ALL");

        if(argc == 3)
            strcpy(Type,argv[2]);
        else
        {
            sprintf(Txcd,"ALL");
            sprintf(Excd,"ALL");
        }

        if(argc >= 4)
        {
            strcpy(Type,argv[2]);
            strcpy(Txcd,argv[3]);
        }
        else
            sprintf(Excd,"ALL");

        if(argc >= 5)
        {
            strcpy(Type,argv[2]);
            strcpy(Txcd,argv[3]);
            strcpy(Excd,argv[4]);
        }

        p=(char *)p + sizeof(RSPARAMETER);
        memcpy(&i,p,sizeof(i));
        pp=(TransTab *)p + sizeof(int);
        p=(char *)p - sizeof(RSPARAMETER);
        printf("#Total of Transaction is:%d\n",i);
        for(j=0;j<i;j++)
        {
            if((strcmp(Type,"ALL") != 0)&&
                (strncmp(Type,pp->device,strlen(Type)) != 0))
            {
                pp=pp+1;
                continue;
            }
            if((strcmp(Txcd,"ALL") != 0)&&
                (strncmp(Txcd,pp->tx_code,strlen(Txcd)) != 0))
            {
                pp=pp+1;
                continue;
            }
            if((strcmp(Excd,"ALL") != 0)&&
                (strncmp(Excd,pp->ex_code,strlen(Excd)) != 0))
            {
                pp=pp+1;
                continue;
            }

            printf("#==>%d\n",j+1);
            printf("Trans_Code:\t%s\n",pp->tx_code);
            if(strlen(pp->ex_code) > 1)
            printf("Ex_Code:\t%s\n",pp->ex_code);
            printf("Return_Code:\t%s\n",pp->ret_code);
            printf("Device:\t\t%s\n",pp->device);
            printf("Body:\t\t%s\n",(pp->Body_file)+strlen(getenv("WORKDIR"))+10);
            printf("#Body number:\t%d\n",pp->body_number);
            printf("Rrans_chk:\t%d\n",pp->trans_chk);
            printf("From_or_To:\t%s\n",pp->from_or_to);
            printf("Return_Fun:\t%d\n",pp->return_func);
            printf("Time_out:\t%d\n\n",pp->timeout);
            pp=pp+1;
        }
        printf("#===================== E N D of T R A N ========================\n\n");
    }
    shmdt(xxp);

    /*---------------------------------
     *读取数据库部分
     *---------------------------------*/
    errno=0;
    if((i=shmget((SHMKEY + DB_SHM),0,0)) < 0)
    {
        printf("[%s:%d] Can't get the DB_SHM[%d].\n", __FILE__,__LINE__,errno);
        exit(0);
    }
    if((shmptr=(X_MEM *) shmat(i,(void *)0,0)) == NULL)
    {
        printf("[%s:%d] Can't attach the DB_SHM[%d].\n", __FILE__,__LINE__,errno);
        exit(0);
    }

    hsm_timeout=shmptr->HSM_TIMEOUT;
    hsm_offset=shmptr->HSM_OFFSET;
    memcpy(hsm_tmk_default,shmptr->HSM_TMK_DEFAULT,sizeof(hsm_tmk_default));

    if((argc >= 2)&&
        ((strcmp(argv[1],"*ALL")==0)||
         (strcmp(argv[1],"ALL")==0)||
         (strcmp(argv[1],"HSM")==0)))
    {
        if((strcmp(argv[1],"HSM") == 0) ||
           (strcmp(argv[1],"*ALL") == 0)||
           (strcmp(argv[1],"ALL") == 0))
        {
            for(i=0;i<hsmcount;i++)
            {
                hsmstatus[i].normal_time=shmptr->x_hsm[i].normal_time;
                hsmstatus[i].error_time=shmptr->x_hsm[i].error_time;
            }

            if((argc == 3) && (strcmp(argv[2],"RESET") == 0))
            {
                for(i=0;i<hsmcount;i++)
                {
                    shmptr->x_hsm[i].normal_time=0;
                    shmptr->x_hsm[i].error_time=0;
                }
            }
        }

        printf("System status is:%c [1-正常状态]\n",(shmptr->x_adsp_sys.adsp_stat)[0]);
        printf("====================== E N D of H S M ==========================\n");
    }
    
    /*---JiaYeHui---20120412---add--beg--*/
    memset(buffer,0,sizeof(buffer));
    ads_get_dttm(buffer,1);
    if((argc == 2)&&
        ((strcmp(argv[1],"*ALL")==0)||(strcmp(argv[1],"SYS")==0)))
    {
        printf("================================================================\n");
        printf("= The Dump of adsp runtime SYS information                     =\n");
        printf("= Copyright Dangda Ltd. 2012-2012...                            =\n");
        printf("= Time:%s                                          =\n",buffer);
        printf("================================================================\n");

        printf("adsp_no=%s,adsp_name=%s,adsp_stat=%s,adsp_date=%s,clear_date=%s,act_date=%s,dayend_flag=%d,"
               "dayend_date=%s,dayend_time=%s,dayend_sec=%d,file_len=%d,chk_keep=%d,rmrk=%s\n",
            shmptr->x_adsp_sys.adsp_no,
            shmptr->x_adsp_sys.adsp_name,
            shmptr->x_adsp_sys.adsp_stat,
            shmptr->x_adsp_sys.adsp_date,
            shmptr->x_adsp_sys.clear_date,
            shmptr->x_adsp_sys.act_date,
            shmptr->x_adsp_sys.dayend_flag,
            shmptr->x_adsp_sys.dayend_date,
            shmptr->x_adsp_sys.dayend_time,
            shmptr->x_adsp_sys.dayend_sec,
            shmptr->x_adsp_sys.file_len,
            shmptr->x_adsp_sys.chk_keep,
            shmptr->x_adsp_sys.rmrk);
        printf("====================== E N D of S Y S ==========================\n");
    }
    /*---JiaYeHui---20120412---add--end--*/

    if((argc >= 2) && ((strcmp(argv[1],"*ALL")==0) || (strcmp(argv[1],"ALL") == 0) || (strcmp(argv[1],"HSM")==0)))
    {
        ads_get_dttm(buffer,1);
        printf("==========================================================================\n");
        printf("= The Dump of ads runtime HSM  information                               =\n");
        printf("= Copyright Dangda Ltd. 2011-2012...                                      =\n");
        printf("= Time:%s                                                    =\n",buffer);
        printf("==========================================================================\n");
        printf("IP             Port    Type    Index       SuccessTimes     FailedTimes\n");
        for(i=0;i<hsmcount;i++)
        {
            if(hsmstatus[i].link_mode == '2' || hsmstatus[i].link_mode == '3' ||
                hsmstatus[i].link_mode == '4' || hsmstatus[i].link_mode == '5')
            printf("%s\t%d\t%c\t%s\t\t%ld\t\t%ld\n",
                hsmstatus[i].ip,
                hsmstatus[i].port,
                hsmstatus[i].link_mode,
                hsmstatus[i].idx,
                hsmstatus[i].normal_time,
                hsmstatus[i].error_time);
        }
        printf("============================= E N D of H S M =============================\n");

        if((argc == 3) && (strcmp(argv[2],"RESET") == 0))
        {
            printf("\nHSM Statics reset OK\n");
        }
    }

    if((argc >= 2)&&((strcmp(argv[1],"*ALL")==0)||(strcmp(argv[1],"ALL")==0)||
        (strcmp(argv[1],"PARAM")==0)||(strcmp(argv[1],"HSM")==0)))
    {
        printf("HSM_TIMEOUT\t%d\n",hsm_timeout);
        printf("HSM_OFFSET\t%d\n",hsm_offset);
        printf("HSM_TMK_DEFAULT\t%s\n",hsm_tmk_default);
        printf("#===================== E N D of C O N T R O L===================\n\n");
    }
/*---JiaYeHui---20120424---add---*/
SEQ:
    memset(buffer,0,sizeof(buffer));
    ads_get_dttm(buffer,1);
    if((argc == 2)&&
        ((strcmp(argv[1],"*ALL")==0)||(strcmp(argv[1],"SEQ")==0)))
    {
        printf("================================================================\n");
        printf("= The Dump of ads runtime SEQ information                      =\n");
        printf("= Copyright Dangda Ltd. 2011-2012...                            =\n");
        printf("= Time:%s                                          =\n",buffer);
        printf("================================================================\n");
        for(i=1;i<=shmptr->t_seq;i++)
        {
            strcpy(tmpbuffer,shmptr->x_adsp_seq[i].id_name);
            /*rtrim(tmpbuffer,strlen(tmpbuffer));*/
            printf("id=%2d, id_name=%s, seq_date=%s, seq_no=%d\n",
            shmptr->x_adsp_seq[i].id,
            tmpbuffer, /*shmptr->x_adsp_seq[i].id_name,*/
            shmptr->x_adsp_seq[i].seq_date,shmptr->x_adsp_seq[i].seq_no
            );
        }
        printf("====================== E N D of S E Q ==========================\n");
    }

/*---JiaYeHui---20120730---add---*/
KEY:
    memset(buffer,0,sizeof(buffer));
    ads_get_dttm(buffer,1);
    if((argc == 2)&&((strcmp(argv[1],"*ALL")==0)||(strcmp(argv[1],"KEY")==0)))
    {
        printf("================================================================\n");
        printf("= The Dump of ads runtime KEY information                      =\n");
        printf("= Copyright Dangda Ltd. 2011-2012...                            =\n");
        printf("= Time:%s                                          =\n",buffer);
        printf("================================================================\n");
        for(i=1;i<=shmptr->t_key;i++)
        {
            printf("key_code=[%s] key_name=[%s] key_maste[%s] "
                   "key1_id=[%s] key1=[%s] "
                   "key2_id=[%s] key2=[%s] "
                   "key3_id=[%s] key3=[%s] "
                   "key4_id=[%s] key4=[%s] "
                   "key5_id=[%s] key5=[%s] "
                   "key6_id=[%s] key6=[%s] \n",
               shmptr->x_adsp_key[i].key_code,
               shmptr->x_adsp_key[i].key_name,
               shmptr->x_adsp_key[i].key_master,
               shmptr->x_adsp_key[i].key1_id,
               shmptr->x_adsp_key[i].key1,
               shmptr->x_adsp_key[i].key2_id,
               shmptr->x_adsp_key[i].key2,
               shmptr->x_adsp_key[i].key3_id,
               shmptr->x_adsp_key[i].key3,
               shmptr->x_adsp_key[i].key4_id,
               shmptr->x_adsp_key[i].key4,
               shmptr->x_adsp_key[i].key5_id,
               shmptr->x_adsp_key[i].key5,
               shmptr->x_adsp_key[i].key6_id,
               shmptr->x_adsp_key[i].key6
            );
        }
        printf("====================== E N D of K E Y ==========================\n");
    }

/*---JiaYeHui---20120813---add---*/
CHN:
    memset(buffer,0,sizeof(buffer));
    ads_get_dttm(buffer,1);
    if((argc == 2)&&((strcmp(argv[1],"*ALL")==0)||(strcmp(argv[1],"CHN")==0)))
    {
        printf("================================================================\n");
        printf("= The Dump of ads runtime CHN information                      =\n");
        printf("= Copyright Dangda Ltd. 2011-2012...                            =\n");
        printf("= Time:%s                                          =\n",buffer);
        printf("================================================================\n");
        for(i=1;i<=shmptr->t_chn;i++)
        {
            printf("[%d] chn_no=[%s] chn_name=[%s] chn_stat[%s] mng_brch[%s] vteller[%s] vterm[%s] beg_time[%s] end_time[%s] "
                   "tx_off[%d] tx_len[%d] ex_tx_off[%d] ex_tx_len[%d] act_no1[%s] act_no2[%s] act_no3[%s] rmrk[%s]\n",i,
               shmptr->x_adsp_chn[i].chn_no,
               shmptr->x_adsp_chn[i].chn_name,
               shmptr->x_adsp_chn[i].chn_stat,
               shmptr->x_adsp_chn[i].mng_brch,
               shmptr->x_adsp_chn[i].vteller,
               shmptr->x_adsp_chn[i].vterm,
               shmptr->x_adsp_chn[i].beg_time,
               shmptr->x_adsp_chn[i].end_time,
               shmptr->x_adsp_chn[i].tx_off,
               shmptr->x_adsp_chn[i].tx_len,
               shmptr->x_adsp_chn[i].ex_tx_off,
               shmptr->x_adsp_chn[i].ex_tx_len,
               shmptr->x_adsp_chn[i].act_no1,
               shmptr->x_adsp_chn[i].act_no2,
               shmptr->x_adsp_chn[i].act_no3,
               shmptr->x_adsp_chn[i].rmrk
            );
        }
        printf("====================== E N D of C H N ==========================\n");
    }

/*---JiaYeHui---20121019---add---*/
TRANCODE:
    memset(buffer,0,sizeof(buffer));
    ads_get_dttm(buffer,1);
    if((argc == 2)&&((strcmp(argv[1],"*ALL")==0)||(strcmp(argv[1],"TRANCODE")==0)))
    {
        printf("================================================================\n");
        printf("= The Dump of ads runtime TRAN information                      =\n");
        printf("= Copyright Dangda Ltd. 2011-2012...                            =\n");
        printf("= Time:%s                                          =\n",buffer);
        printf("================================================================\n");
        for(i=1;i<=shmptr->t_tran;i++)
        {
            printf("[%d] chn_no=[%s] tran_code=[%s] tran_type=[%s] tran_stat[%s] tran_name[%s] tran_num[%ld] "
                   "tran_oth[%s] tran_hx[%s] ins_jrnl[%s] flag1[%s] flag2[%s] rmrk[%s] \n",i,
               shmptr->x_adsp_tran[i].chn_no,
               shmptr->x_adsp_tran[i].tran_code,
               shmptr->x_adsp_tran[i].tran_type,
               shmptr->x_adsp_tran[i].tran_stat,
               shmptr->x_adsp_tran[i].tran_name,
               shmptr->x_adsp_tran[i].tran_num,
               shmptr->x_adsp_tran[i].tran_oth,
               shmptr->x_adsp_tran[i].tran_hx,
               shmptr->x_adsp_tran[i].ins_jrnl,
               shmptr->x_adsp_tran[i].flag1,
               shmptr->x_adsp_tran[i].flag2,
               shmptr->x_adsp_tran[i].rmrk
            );
        }
        printf("====================== E N D of C H N ==========================\n");
    }

    shmdt(shmptr);
}

void getCheckValue(char * zmkValue,int des3,char * checkValue)
{
    char buf1[256];
    char buf2[256];
    char * p;
    void * xxp;
    int  hsm_offset;
    int  i,j,sd;

    memset(buf1,0,sizeof(buf1));
    memset(buf2,0,sizeof(buf2));
    hsm_offset=get_hsm_offset();
    p=buf1 + 2;

    if(hsm_offset > 0)
    {
        memset(p,'H',hsm_offset);
        p=p + hsm_offset;
    }

    sprintf(p,"BU");    p=p + 2;
    sprintf(p,"00");    p=p + 2;

    if(des3 == 1)
        sprintf(p,"1");
    else
        sprintf(p,"0");
    p++;

    if(des3 == 1)
    {
        sprintf(p,"X");            p++;
        memcpy(p,zmkValue,32);    p=p + 32;
    }
    else
    {
        sprintf(p,zmkValue,16);    p=p + 16;
    }
    sprintf(p,";100");        p=p + 4;

    buf1[0]=strlen(buf1 + 2) / 256;
    buf1[1]=strlen(buf1 + 2) % 256;

    xxp=load_shm();
    for(j=0;j<x_param->HSM_count;j++)
    {
        if((x_param->HSMCFG[j].link_mode == '4') ||
            (x_param->HSMCFG[j].link_mode == '5'))
        break;
    }
    if(j >= x_param->HSM_count)
    {
        sprintf(checkValue,"RACAL");
        shmdt(xxp);
        return;
    }

    if(ads_xconnect(x_param->HSMCFG[j].ip,x_param->HSMCFG[j].port,&sd))
    {
        sprintf(checkValue,"RACAL C");
        shmdt(xxp);
        return;
    }

    i=strlen(buf1 + 2) + 2;
    if(send(sd,buf1,i,0) != i)
    {
        sprintf(checkValue,"RACAL S");
        close(sd);
        shmdt(xxp);
        return;
    }

    memset(buf2,0,sizeof(buf2));
    if(read(sd,buf2,2) != 2)
    {
        sprintf(checkValue,"RACAL R1");
        close(sd);
        shmdt(xxp);
        return;
    }
    i=buf2[0] * 256 + buf2[1];
    if(read(sd,buf2+2,i) != i)
    {
        sprintf(checkValue,"RACAL R2");
        close(sd);
        shmdt(xxp);
        return;
    }
    close(sd);
    shmdt(xxp);

    if(memcmp(buf2 + 2 + hsm_offset + 2,"00",2) != 0)
    {
        sprintf(checkValue,"RACAL %c%c",buf2[2 + hsm_offset + 2],buf2[2 + hsm_offset + 2 + 1]);
        return;
    }

    memcpy(checkValue,buf2 + 2 + hsm_offset + 2 + 2,6);
}
