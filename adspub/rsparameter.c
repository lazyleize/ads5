/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2011,2012.
 *--------------------------------------------------------------------
 *
 * File Name: rsparameter.c
 *      Desc: 提供非数据库参数
 *      Auth: JiaYeHui
 *    Date: 2011-09-28
 *====================================================================*/
/*
#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

#include "ipcdefine.h"
#include "rsparameter.h"
#include "packet.h"
extern struct T_ADSP_SEQ g_adsp_seq;
*/
#include "ads_head.h"

/*---------------------------------------------------------------
 * Function Name: load_shm()
 *        Desc: 加载参数到共享内存
 *--------------------------------------------------------------*/
void * load_shm()
{
    char keyfile[64];
    int shmid;
    size_t totalsize;
    void * p;

    totalsize=sizeof(RSPARAMETER) + 512*sizeof(TransTab);
    if((shmid=shmget((SHMKEY + PARAM_SHM),totalsize,0666|IPC_CREAT)) < 0)
    {
        fprintf(stderr,"[%s:%d] shmget failed!\n",__FILE__,__LINE__);
        return;
    }

    if((p=shmat(shmid,(void *)0,0))==NULL)
    {
        fprintf(stderr,"[%s:%d] shmat failed!\n",__FILE__,__LINE__);
        return;
    }
    x_param=(RSPARAMETER *)p;
    return p;
}

/*---------------------------------------------------------------
 * Function Name: get_log_time()
 *          Desc: 取输出日志时间控制
 *--------------------------------------------------------------*/
int get_log_time(char * lt1,char * lt2)
{
    FILE * fp;
    char buffer[512];
    int t;

    memset(buffer,0,sizeof(buffer));
    sprintf(buffer,"%s/etc/param.cfg",getenv("WORKDIR"));

    sprintf(lt1,"00:10:00");
    sprintf(lt2,"23:59:00");

    /*----------------------------
     *打开参数文件
     *--------------------------*/
    if((fp=fopen(buffer,"r")) == NULL)
    {
        fprintf(stderr,"[%s:%d] Cann't open the %s!\n",__FILE__,__LINE__,buffer);
        return -1;
    }

    /*---------------------------
     *读入参数
     *--------------------------*/
    while(fgets(buffer,512,fp) != NULL)
    {
        if(buffer[0]=='#'||buffer[0]==' '||buffer[0]=='\n')
            continue;

        if(memcmp(buffer,"LOG_TIME_CONTROL_1",18) == 0)
            sscanf(buffer,"%*s %s",lt1);
        if(memcmp(buffer,"LOG_TIME_CONTROL_2",18) == 0)
            sscanf(buffer,"%*s %s",lt2);
    }

    fclose(fp);
    return t;
}

/*---------------------------------------------------------------
 * Function Name: get_hsm_timeout()
 *            Desc: 取加密调用超时时间
 *--------------------------------------------------------------*/
int get_hsm_timeout()
{
    FILE * fp;
    char buffer[512];
    int t;

    memset(buffer,0,sizeof(buffer));
    sprintf(buffer,"%s/etc/param.cfg",getenv("WORKDIR"));

    /*----------------------------
     *打开参数文件
     *--------------------------*/
    if((fp=fopen(buffer,"r")) == NULL)
    {
        fprintf(stderr,"[%s:%d] Cann't open the %s!\n",__FILE__,__LINE__,buffer);
        return -1;
    }

    /*---------------------------
     *读入参数
     *--------------------------*/
    t=5;
    while(fgets(buffer,512,fp) != NULL)
    {
        if(buffer[0]=='#'||buffer[0]==' '||buffer[0]=='\n')
            continue;

        if(memcmp(buffer,"HSM_TIMEOUT",11) == 0)
        {
            sscanf(buffer,"%*s %d",&t);
            if(t < 5)    t=5;
            if(t > 30)    t=5;
            break;
        }
        if(t < 5)    t=5;
        if(t > 30)    t=5;
    }

    fclose(fp);
    return t;
}

/*---------------------------------------------------------------
 * Function Name: load_param()
 *        Desc: 加载参数到共享内存,不管是否已经加载
 *--------------------------------------------------------------*/
int load_param(void *p)
{
    FILE * fp;
    char buffer[512];
    int  i;
    RSPARAMETER * pp;

    pp=(RSPARAMETER *)p;
    pp->HSM_count=0;
    pp->DEBUG_count=0;
    pp->ADSCLI_count=0;
    pp->ADSSVR_count=0;

    memset(buffer,0,sizeof(buffer));
    sprintf(buffer,"%s/etc/param.cfg",getenv("WORKDIR"));

    /*----------------------------
     *打开参数文件
     *--------------------------*/
    if((fp=fopen(buffer,"r")) == NULL)
    {
        fprintf(stderr,"[%s:%d] Cann't open the %s!\n",__FILE__,__LINE__,buffer);
        return -1;
    }
    /*---------------------------
     *读入参数
     *--------------------------*/
    while(fgets(buffer,512,fp) != NULL)
    {
        if(buffer[0]=='#'||buffer[0]==' '||buffer[0]=='\n')
            continue;
        if(memcmp(buffer,"CMD-PORT",8) == 0)
        {
            if(sscanf(buffer,"%*s %d",&(pp->CMD_PORT)) != 1)
            {
                fclose(fp);
                fprintf(stderr,"[%s:%d] CMD-PORT bad-cfg\n", __FILE__,__LINE__);
                return -1;
            }
        }

        if(memcmp(buffer,"MON",3) == 0)
        {
            if(sscanf(buffer,"%*s %s %d",pp->MON.ip,&(pp->MON.port)) != 2)
            {
                fclose(fp);
                fprintf(stderr,"[%s:%d] MON bad-cfg\n", __FILE__,__LINE__);
                return -1;
            }
        }

        if(memcmp(buffer,"ADS-ID",10) == 0)
        {
            if(sscanf(buffer,"%*s %s %s %s",pp->ADS_ID.id, pp->ADS_ID.ver, &(pp->ADS_ID.level)) != 3)
            {
                fclose(fp);
                fprintf(stderr,"[%s:%d] ADS-ID bad-cfg\n", __FILE__,__LINE__);
                return -1;
            }
        }

        if(memcmp(buffer,"HOST-ADDR",9) == 0)
        {
            i=sscanf(buffer,"%*s %s %d %d",pp->HOST_ADDR.ip,
                &(pp->HOST_ADDR.port),&(pp->HOST_ADDR.err_time_limit));
            if(i == 2)
                pp->HOST_ADDR.err_time_limit = 50;
            if(i < 2)
            {
                fclose(fp);
                fprintf(stderr,"[%s:%d] HOST-ADDR bad-cfg\n", __FILE__,__LINE__);
                return -1;
            }
        }

        if(memcmp(buffer,"DB-SERVICE-AMOUNT",17) == 0)
        {
            if(sscanf(buffer,"%*s %d", &(pp->DB_SERVICE_AMOUNT)) != 1)
            {
                fclose(fp);
                fprintf(stderr,"[%s:%d] DB-SERVICE-AMT bad-cfg\n",__FILE__,__LINE__);
                return -1;
            }
        }

        if(memcmp(buffer,"LOG-SERVICE-AMOUNT",18) == 0)
        {
            if(sscanf(buffer,"%*s %d", &(pp->LOG_SERVICE_AMOUNT)) != 1)
            {
                fclose(fp);
                fprintf(stderr,"[%s:%d] LOG-SERVICE-AMT bad-cfg\n",__FILE__,__LINE__);
                return -1;
            }
        }

        if(memcmp(buffer,"DEVICE_AMOUNT",13) == 0)
        {
            if(sscanf(buffer,"%*s %d",&(pp->DEVICE_AMOUNT)) != 1)
            {
                fclose(fp);
                fprintf(stderr,"[%s:%d] DEVICE_AMOUNT bad-cfg\n",__FILE__,__LINE__);
                return -1;
            }
        }

        if(memcmp(buffer,"DEBUG",5) == 0)
        {
            if(sscanf(buffer,"%s %s", 
                pp->DEBUG[pp->DEBUG_count].ID, 
                pp->DEBUG[pp->DEBUG_count].VALUE)==2)
                pp->DEBUG_count ++;
        }

        if(memcmp(buffer,"HSMIP",5) == 0)
        {
            i=pp->HSM_count;
            if(sscanf(buffer,"%*s %s %d %c %d %s %d",
                pp->HSMCFG[i].ip,
                &(pp->HSMCFG[i].port),
                &(pp->HSMCFG[i].link_mode),
                &(pp->HSMCFG[i].retry),
                pp->HSMCFG[i].idx,
                &(pp->HSMCFG[i].err_time_limit)) != 6)
            {
                fclose(fp);
                fprintf(stderr,"[%s:%d] HSMIP bad-cfg\n",__FILE__,__LINE__);
                return -1;
            }
            pp->HSMCFG[i].err_time_current = 0;
            pp->HSM_count ++;
        }

        if(memcmp(buffer,"BK_WORK_KEY_LEN",15) == 0)
        {
            if(sscanf(buffer,"%*s %d",&(pp->BK_WORK_KEY_LEN)) != 1)
            {
                fclose(fp);
                fprintf(stderr,"[%s:%d] BK_WORK_KEY_LEN bad-cfg\n",__FILE__,__LINE__);
                pp->BK_WORK_KEY_LEN=32;
            }
        }

        if(memcmp(buffer,"ADSCLI",5) == 0)
        {
            if(sscanf(buffer,"%s %s %d %d %c %d %d %c", 
                pp->ADSCLI_ADDR[pp->ADSCLI_count].id, 
                pp->ADSCLI_ADDR[pp->ADSCLI_count].ip, 
                &(pp->ADSCLI_ADDR[pp->ADSCLI_count].port), 
                &(pp->ADSCLI_ADDR[pp->ADSCLI_count].timeout), 
                &(pp->ADSCLI_ADDR[pp->ADSCLI_count].link_mode), 
                &(pp->ADSCLI_ADDR[pp->ADSCLI_count].err_time_current), 
                &(pp->ADSCLI_ADDR[pp->ADSCLI_count].err_time_limit), 
                &(pp->ADSCLI_ADDR[pp->ADSCLI_count].status)) == 8) 
                pp->ADSCLI_count ++;
        }

        if(memcmp(buffer,"ADSSVR",5) == 0)
        {
            if(sscanf(buffer,"%s %s %d %d %d %d", 
                pp->ADSSVR_ADDR[pp->ADSSVR_count].id, 
                pp->ADSSVR_ADDR[pp->ADSSVR_count].ip, 
                &(pp->ADSSVR_ADDR[pp->ADSSVR_count].port), 
                &(pp->ADSSVR_ADDR[pp->ADSSVR_count].pro_limit), 
                &(pp->ADSSVR_ADDR[pp->ADSSVR_count].alive_second), 
                &(pp->ADSSVR_ADDR[pp->ADSSVR_count].repeat_time)) == 6) 
                pp->ADSSVR_count ++;
        }

		if(memcmp(buffer,"SAFE",4) == 0)
        {
            if(sscanf(buffer,"%s %s %d %d %c %d", 
                pp->SAFE_ADDR[pp->SAFE_count].id, 
                pp->SAFE_ADDR[pp->SAFE_count].ip, 
                &(pp->SAFE_ADDR[pp->SAFE_count].port), 
                &(pp->SAFE_ADDR[pp->SAFE_count].timeout), 
                &(pp->SAFE_ADDR[pp->SAFE_count].link_mode),  
                &(pp->SAFE_ADDR[pp->SAFE_count].repeat_time)) == 6) 
                pp->SAFE_count ++;
        }
        memset(buffer,0,sizeof(buffer));
    }

    fclose(fp);

    /*----------------------------
     * Set the default
     *---------------------------*/
    pp->HOST_ADDR.err_time_current=0;
    if(pp->DEVICE_AMOUNT < 1000)
        pp->DEVICE_AMOUNT=4000;
    if(pp->DB_SERVICE_AMOUNT == 0)
        pp->DB_SERVICE_AMOUNT=20;
    if(pp->LOG_SERVICE_AMOUNT == 0)
        pp->LOG_SERVICE_AMOUNT=20;
    /*
    if((pp->BK_WORK_KEY_LEN != 32) || 
        (pp->BK_WORK_KEY_LEN != 48) || (pp->BK_WORK_KEY_LEN != 48))
        pp->BK_WORK_KEY_LEN=16;
    */
    if(pp->HSM_count == 0)
    {
        fprintf(stderr,"[%s:%d] HSM-define not found!\n", __FILE__,__LINE__);
        return -1;
    }
}

/*---------------------------------------------------------------
 * Function Name: get_hsm_offset()
 *            Desc: 取RACAL加密报文起始的偏移位置
 *--------------------------------------------------------------*/
int get_hsm_offset()
{
    FILE * fp;
    char buffer[512];
    int t;

    memset(buffer,0,sizeof(buffer));
    sprintf(buffer,"%s/etc/param.cfg",getenv("WORKDIR"));

    /*----------------------------
     *打开参数文件
     *--------------------------*/
    if((fp=fopen(buffer,"r")) == NULL)
    {
        fprintf(stderr,"[%s:%d] Cann't open the %s!\n",__FILE__,__LINE__,buffer);
        return -1;
    }

    /*---------------------------
     *读入参数
     *--------------------------*/
    t=40;
    while(fgets(buffer,512,fp) != NULL)
    {
        if(buffer[0]=='#'||buffer[0]==' '||buffer[0]=='\n')
            continue;

        if(memcmp(buffer,"HSM_RACAL_OFFSET",16) == 0)
        {
            sscanf(buffer,"%*s %d",&t);
                break;
        }
    }

    fclose(fp);
    return t;
}

/*
void main()
{
    int i;
    void * p;
    RSPARAMETER * x_param;

    if((p=load_shm())==NULL)
    {
        printf("Error\n");
        return;
    }
    load_param(p);
    x_param=(RSPARAMETER *)p;

    printf("CMD-PORT=%d\n",x_param->CMD_PORT);
    printf("MON=%s %d\n",x_param->MON.ip,x_param->MON.port);
    printf("ADS_ID=%s %s %c\n",x_param->ADS_ID.id,
            x_param->ADS_ID.ver,x_param->ADS_ID.level);
    printf("HOST-ADDR=%s %d\n",x_param->HOST_ADDR.ip,
            x_param->HOST_ADDR.port);
    printf("DB-SERVICE=%d\n",x_param->DB_SERVICE_AMOUNT);
    printf("DEBUG=[%d]\n",x_param->DEBUG_count);
        for(i=0;i<x_param->DEBUG_count;i++)
        printf("\t%s=%s\n",x_param->DEBUG[i].ID,x_param->DEBUG[i].VALUE);
    printf("HSMIP=[%d]\n",x_param->HSM_count);
        for(i=0;i<x_param->HSM_count;i++)
        printf("\t%s %d %d %d %s\n",x_param->HSMCFG[i].ip,
            x_param->HSMCFG[i].port,x_param->HSMCFG[i].link_mode,
            x_param->HSMCFG[i].retry,x_param->HSMCFG[i].idx);
    printf("DEVICE_AMOUNT=[%d]\n",x_param->DEVICE_AMOUNT);
    shmdt(p);
}
*/
