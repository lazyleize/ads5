/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2011,2012.
 *--------------------------------------------------------------------
 *
 * File Name: xssys.c
 *      Desc: 手工启动/关闭系统
 *      DATE: 2012/11/19
 *      Auth: JiaYeHui
 *      Modi: 
 *====================================================================*/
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

int    g_modu_type = MODU_ADSMEM;
long   DB_SHM_SIZE;

int main(int argc,char ** argv)
{
    int     i,j;
    X_MEM   * shmptr;
    char    buffer[128];
    void    * p;

    /*------------------------------------------
     *提示用法
     *----------------------------------------*/
    if(argc == 1)
    {
        printf("Usage: %s SHOW|START|DOWN\n",argv[0]);
        printf("          SHOW:show the system's status at current\n");
        printf("          START:set the system's status to START\n");
        printf("          DOWN:set the system's status to DOWN\n");
        return 0;
    }

    memset(buffer,0,sizeof(buffer));
    ads_get_dttm(buffer,1);
    /*------------------------------------------
     *读取参数部分
     *-----------------------------------------*/
    if((p=load_shm()) == NULL)
    {
        printf("[%s:%d] Can't load the share-memory of parameters\n", __FILE__,__LINE__);
        return 0;
    }

    DB_SHM_SIZE=sizeof(X_MEM);
    shmdt(p);

    /*---------------------------------
     *读取数据库部分
     *---------------------------------*/
    if((i=shmget((SHMKEY + DB_SHM),0,0)) < 0)
    {
        printf("[%s:%d] Can't get the DB_SHM[%d].\n", __FILE__,__LINE__,errno);
        exit(0);
    }
    if((shmptr=(X_MEM *)shmat(i,(void *)0,0)) == NULL)
    {
        printf("[%s:%d] Can't attach the DB_SHM[%d].\n", __FILE__,__LINE__,errno);
        exit(0);
    }

    if(strcmp(argv[1],"SHOW") == 0)
    {
        printf("================================================================\n");
        printf("= The Dump of mcenter runtime system status                    =\n");
        printf("= Copyright Dangda Ltd. 2011-2012...                            =\n");
        printf("= Time:%s                                          =\n",buffer);
        printf("================================================================\n");

        printf("System status is:%s [1-正常;2-正在日切;3-日切失败]\n", shmptr->x_adsp_sys.adsp_stat);
    }

    if((strcmp(argv[1],"START") == 0) || (strcmp(argv[1],"DOWN") == 0))
    {
        printf("================================================================\n");
        printf("= Set the mcenter runtime system status                        =\n");
        printf("= Copyright Dangda Ltd. 2011-2012...                            =\n");
        printf("= Time:%s                                          =\n",buffer);
        printf("================================================================\n");

        printf("System status is:%s [1-正常;2-正在日切;3-日切失败]\n", shmptr->x_adsp_sys.adsp_stat);
        if(strcmp(argv[1],"START") == 0)
            strcpy(shmptr->x_adsp_sys.adsp_stat,"1");
        else
            strcpy(shmptr->x_adsp_sys.adsp_stat,"2");
        printf("System status is:%s [1-正常;2-正在日切;3-日切失败]\n", shmptr->x_adsp_sys.adsp_stat);
    }

    shmdt(shmptr);
}
