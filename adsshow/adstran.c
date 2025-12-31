/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2001,2004.
 *--------------------------------------------------------------------
 *
 * File Name: xstran.c
 *      Desc: 显示交易定义
 *      Auth: JiaYeHui
 *      Modi: 2012-11-21
 *
 *====================================================================*/
#include "ads_head.h"

int    g_modu_type = MODU_ADSMEM;

void main(int argc,char ** argv)
{
    char * p;
    char filename[100];
    int i,j,k;
    TransTab * pp;
    char buffer1[128];
    char flag;

    if(argc != 2)
    {
        printf("Usage: %s txname/filename\n",argv[0]);
        printf("        exam: %s 010002CSReq\n",argv[0]);
        return;
    }
    memset(buffer1,0,sizeof(buffer1));
    sprintf(buffer1,"%s/etc/conf/%s",getenv("WORKDIR"),argv[1]);

    if((p=load_shm()) == NULL)
    {
        printf("load_shm\n");
        return;
    }
    load_param(p);
    p=p+sizeof(RSPARAMETER);

    memcpy(&i,p,sizeof(i));
    pp=(TransTab *)p+sizeof(int);
    flag=0;
    for(j=0;j<i;j++)
    {
        if(memcmp(pp->Body_file,buffer1,strlen(buffer1)) == 0)
        {
            if(flag == 0)
            {
                printf("\n#BODY Define\n");
                printf("#SrcPos SrcLen  Type    Fn      PgmVar  DstPos  DstLen  Align   Rem\n");
                for(k=0;k<pp->body_number;k++)
                {
                    printf("%d\t%d\t%c\t%d\t%d\t%d\t%d\t%c\t%s\n",
                        pp->Body[k].StrPosInSrc,
                        pp->Body[k].LenInSrc,
                        pp->Body[k].Type,
                        pp->Body[k].Fn,
                        pp->Body[k].PgmVar,
                        pp->Body[k].StrPosInDst,
                        pp->Body[k].LenInDst,
                        pp->Body[k].Align,
                        pp->Body[k].Rem);
                }
                printf("#End of BODY Define\n");
                flag = 1;
            }
            printf("\n-->%d\tTX_CODE:%s %s\tRET_CODE:%s",j,pp->device,pp->tx_code,pp->ret_code);
        }
        pp=pp+1;
    }

    p=p-sizeof(RSPARAMETER);
    shmdt(p);
    printf("\n");
}
