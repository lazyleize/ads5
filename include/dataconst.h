#ifndef _dataconst_h
#define _dataconst_h

#ifdef EXTERN
#undef EXTERN
#endif
#define EXTERN extern

#define SP_HOST      "LINK_400"
#define SP_BRANCH    "000000"

#define TRANS_SUCC    '0'
#define TRANS_FAIL    '1'
#define TRANS_SUS     '2'
#define LOCAL_BANK    '0'
#define OTHER_BANK    '1'

#define SNI        '0' 
#define OLI        '1'
#define IBM        '2' 
#define NCR        '3'

#define RMB        '2'
#define HKD        '1'

#define RMB_CODE    "156"
#define MSG_LEN     512
#define SOURCE_LEN  3

#define ENCRYLEN         8
#define MASTERKEY_LEN    16
#define PINKEY_LEN       16
#define MACKEY_LEN       16
#define ATMNO_LEN        8
#define DEVICE_TYPE_LEN  3
#define BRHNO_LEN        10 
#define ATMLOC_LEN       30
#define MAC_LEN          20
#define TRANSKEY_LEN     16 
#define CURRNO_LEN       3
#define ADSPAYCODE_LEN       10
#define ACCNO_LEN        25
#define CARDNO_LEN       25 
#define SERNO_LEN        4
#define FIT_LEN          20
#define BANKNAME_LEN     80
#define USERID_LEN       10 
             
#define SEL_UNI_REC      10001
#define UPDATE_REC       10002
#define DEL_REC          10003
#define ADD_REC          10004

#define SEL_UNI_REC_ARG  10005
#define UPDATE_REC_ARG   10006
#define DEL_REC_ARG      10007
#define ADD_REC_ARG      10008

#define MON_SEL_UNI_TSB       10027  
#define MON_SEL_UNI_TSB_EXIT  10028  

#define UPDATE_CASSETTE       10009
#define SEL_MULTI_EJ          10010  
#define SEL_MULTI_EJ_EXIT     10026  
#define SEL_MULTI_REJ         10011  
#define SEL_MULTI_FSB         10012
#define GET_ALL_CWD_TOT_1     10013
#define GET_ALL_CWD_TOT_2     10014
#define GET_AVG_CWD           10015
#define SEL_MULTI_CWD         10016
#define SEL_EJ_TOT            10017
#define SEL_ALL_TSB           10018

#define CLR_MACH_EJ           10019
#define CLR_EHB_DIS           10020
#define SEL_COUNT_TCB         10021
#define SEL_ALL_FIT           10023
#define SEL_ALL_USERID        10024
#define SEL_ALL_ATMLIST       10025

#define BAT_ENDDAY_PROC       10022

#define INIT_ATMNO_LIST       10099
#define INIT_TCP_DATA         10100
#define CONF_TCP_INQ          10101
#define CONF_TCP_ADD          10102
#define CONF_TCP_MOD          10103
#define CONF_TCP_DEL          10104

#define CONF_TCPHOST_INQ      10108
#define CONF_TCPHOST_MOD      10109

#define CONF_X25_INQ          10111
#define CONF_X25_ADD          10112
#define CONF_X25_MOD          10113
#define CONF_X25_DEL          10114

#define LOCK_CHECK            10115
#define CONF_ATM_PASSWD       10116

#define NOTUSR        -1
#define SUPMAN        1
#define COMMAN        2

/* Add for 2000 year */
#define YYYYMMDDHHMMSS    1
#define YYDDD             2 
#define YYMMDDHHMM        3
#define TRANKEY_LEN       8 

/*-------------------------
 *第一个变长域定义，由9号函数(proc_packetcontent_len)处理?
 *-------------------------*/
#define VAR_F1_NO          164    /*第一个变长域存储域号*/
#define VAR_F1_LEN_F_IN    175    /*对应VAR_F1_NO的域长度值in_unpack时的来源域*/
#define VAR_F1_LEN_F_OU    163    /*对应VAR_F1_NO的域长度值out_pack时的来源域*/
#endif
