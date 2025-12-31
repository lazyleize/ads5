/*
 * adssem.c - ADS信号量模块
 */

#include "adstcp.h"
#include <sys/sem.h>
#include <sys/ipc.h>
#include <sys/types.h>

int ads_mksem(key_t a_key)
{
    return semget(a_key, 1, IPC_CREAT | 0666);
}

int ads_P(int sid)
{
    struct sembuf sb;
    sb.sem_num = 0;
    sb.sem_op = -1;
    sb.sem_flg = 0;
    
    return semop(sid, &sb, 1);
}

int ads_V(int sid)
{
    struct sembuf sb;
    sb.sem_num = 0;
    sb.sem_op = 1;
    sb.sem_flg = 0;
    
    return semop(sid, &sb, 1);
}
