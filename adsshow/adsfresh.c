/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2011,2012.
 *--------------------------------------------------------------------
 *
 * File Name: xsfresh.c
 *      Desc: 内存更新程序
 *      DATE: 2012/11/19
 *      Auth: JiaYeHui
 *      Modi: 
 *====================================================================*/
#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
#include <string.h>

#include "rsparameter.h"
#include "ipcdefine.h"

int    g_modu_type = MODU_ADSMEM;
int    DEVICE_AMOUNT;

int hsm_timeout;

int main(int argc,char ** argv)
{
    void    * p;
    char    buffer[64];

    /*------------------------------------------
     *用法提示
     *-----------------------------------------*/
    if(argc != 2)
    {
        printf("Usage: %s ALL|PARAM|TRAN\n",argv[0]);
        printf("\tPARAM: reload param.cfg\n");
        printf("\tTRAN: reload Packet.cfg\n");
        printf("\tALL: reload param.cfg and Packet.cfg\n");
        return (1);
    }
    memset(buffer,0,sizeof(buffer));
    /*------------------------------------------
     *加载参数部分
     *-----------------------------------------*/
    if((p=load_shm()) == NULL)
    {
        printf("[%s:%d] Can't load the share-memory of parameters\n",
            __FILE__,__LINE__);
        return 0;
    }
    DEVICE_AMOUNT=((RSPARAMETER *)p)->DEVICE_AMOUNT;
    /*-----------------------------------
     *更新参数内容
     *----------------------------------*/
    if((strcmp(argv[1],"ALL")==0)||(strcmp(argv[1],"PARAM")==0))
    {
        load_param(p);

        if(DEVICE_AMOUNT != ((RSPARAMETER *)p)->DEVICE_AMOUNT)
        {
            printf("\nWarning: The new DEVICE_AMOUNT is [%d]\n", ((RSPARAMETER *)p)->DEVICE_AMOUNT);
            printf("         The old DEVICE_AMOUNT is [%d]\n",DEVICE_AMOUNT);
            printf("         It's using the old still, if want to use new cfg, pleate reboot os\n");
        }
        ((RSPARAMETER *)p)->DEVICE_AMOUNT=DEVICE_AMOUNT;
    }

    /*-----------------------------------
     *更新交易定义内容
     *----------------------------------*/
    if((strcmp(argv[1],"ALL")==0)||(strcmp(argv[1],"TRAN")==0))
    {
        p=(char *)p + sizeof(RSPARAMETER);
        ads_read_trans(p);
        p=(char *)p - sizeof(RSPARAMETER);
    }

    shmdt(p);
}
