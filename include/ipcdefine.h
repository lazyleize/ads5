#ifndef    _ipcdefine_h
#define    _ipcdefine_h

#define SHMKEY 0x33500
#define MSGKEY 0x33500
#define SEMKEY 0x33500

#define PIPE_LEN 800

#define IPC_BASE_FILE  "/etc/param.cfg"
#define PARAM_SHM   100
#define DB_SHM      101

#define DBIQ        10
#define DBOQ        11
#define LOGQ        12
#define MIDQ        13
#define ADSPAYQ     14

#define HSMI1       20
#define HSMO1       21
#define HSMI2       22
#define HSMO2       23
#define HSMI3       24
#define HSMO3       25

#define CMN1        30
#define CMN2        31

#define MODU_COMQUERY  1
#define MODU_ADSMSVR   2
#define MODU_ADSMEM    3
#define MODU_AUTHSVR   4
#define MODU_IDENTSVR  5
#define MODU_MIDSVR    6

#define SEQ_SEM     200

#define  MSG_MAX_LEN   10240
#endif

