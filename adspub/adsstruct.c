/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2012.03
 *--------------------------------------------------------------------
 *
 * File Name: adsstruct.c
 *      Desc: 报文结构模块
 *      Auth: JiaYeHui
 *      Modi: 
 *
 *====================================================================*/
#include <string.h>
#include <stdio.h>
#include "packet.h"
#include "rsparameter.h"
#include <stdlib.h>

#include "adsstruct.h"
#include "fn.h"
#include "db_stru.h"
#include "tcp/adsresp.h"

extern Exchange g_hostio;

/*---------------------------------------------------------------------
 *Function Name : give_addr
 *       Desc : 取在交换输出域中指定号的域的地址
 *---------------------------------------------------------------------*/
void * give_addr(int serial)
{
    long l;
    int i;

    switch(serial)
    {
    case 0:   return(NULL);
    case 1:   return(g_hostio.device);
    case 2:   return(g_hostio.tx_code);
    case 3:   return(g_hostio.trn_id);
    case 4:   return(g_hostio.return_code);
    case 5:   return(g_hostio.trn_date);
    case 6:   return(g_hostio.trn_time);
    case 7:   return(g_hostio.tx_seqno);
    case 8:   return(g_hostio.corr_seqno);
    case 9:   return(g_hostio.err_code);
    case 10:  return(g_hostio.mac);

    case 11:  return(g_hostio.card_no);
    case 12:  return(g_hostio.cardseq);
    case 13:  return(g_hostio.tx_acn);
    case 14:  return(&g_hostio.card_trn_type);
    case 15:  return(g_hostio.trk3i);
    case 16:  return(g_hostio.trk2i);
    case 17:  return(g_hostio.tx_amt);
    case 18:  return(g_hostio.money_type);
    case 19:  return(g_hostio.tfr_ac1);
    case 20:  return(g_hostio.tfr_ac2);

    case 21:  return(g_hostio.tfr_ac3);
    case 22:  return(g_hostio.tfr_ac4);
    case 23:  return(g_hostio.req_info);
    case 24:  return(&g_hostio.f_end);
    case 25:  return(g_hostio.rej_cod);
    case 26:  return(g_hostio.packet_content);
    case 27:  return(&g_hostio.var_packet_len);
    case 28:  return(&g_hostio.comm_st);
    case 29:  return(g_hostio.payment_no);
    case 30:  return(g_hostio.payment_date);

    case 31:  return(g_hostio.agency_seqno);
    case 32:  return(g_hostio.s_ip);
    case 33:  
           ads_get_dttm(g_hostio.local_date,1);
           return(g_hostio.local_date);
    case 34: 
           ads_get_dttm(g_hostio.local_date+1,1);/*从local_date开始!*/
           return(g_hostio.local_time);
    case 35:  return(g_hostio.jiatmp1);
    case 36:  return(g_hostio.jiatmp2);
    case 37:  return(&g_hostio.key_len);
    case 38:  return(g_hostio.oldpin_off);
    case 39:  return(g_hostio.oldpin);
    case 40:  return(g_hostio.newpin);
    case 41:  return(g_hostio.newpin_off);
    case 42:  return(&g_hostio.result);
    case 43:  return(g_hostio.flow_flag);
    case 44:  return(g_hostio.xml_headbuf);         /* xml报文头 */
    case 45:  return(g_hostio.hx_trancode);         /* hx交易码 */
    case 46:  return(g_hostio.hx_returncode);       /* hx返回交易码 */
    case 47:  return(&g_hostio.http_headlen);       /* http头长度 */
    case 48:  return(&g_hostio.http_bodylen);       /* http体长度 */
    case 49:  return(g_hostio.http_headbuf);        /* http报文头 */
    case 50:  return(&g_hostio.pub_seqlen);         /* 主流水号 */
    case 51:  return(&g_hostio.pub_inlen);          /* 输入串长度 */
    case 52:  return(&g_hostio.pub_outlen);         /* 输出串长度 */
    case 53:  return(&g_hostio.pub_baklen);         /* 备用长度变量 */
    case 54:  return(g_hostio.pub_charseq1);        /* 流水号1 */
    case 55:  return(g_hostio.pub_charseq2);        /* 流水号2 */
    case 56:  return(g_hostio.pub_errcode);         /* 返回错误码 */
    case 57:  return(g_hostio.pub_errmsg);          /* 返回错误描述 */
    case 58:  return(g_hostio.pub_trancode);        /* 交易码 */
    case 59:  return(g_hostio.pub_returncode);      /* 返回交易码 */


    /*----------------------------------------
     *以下是参数配置在共享内存中映像---ADS-ID
     *----------------------------------------*/
    case 500: return(x_param->ADS_ID.id);
    case 501: return(x_param->ADS_ID.id+3);
    case 502: return(x_param->ADS_ID.ver);
    case 503: return(&(x_param->ADS_ID.level));
    case 504:
        /*
        l=atol(x_param->SEQ) + 1;
        l=l % 1000000;
        sprintf(x_param->SEQ,"%06ld",l);
        memcpy(SEQ,x_param->SEQ,sizeof(SEQ));
        return(SEQ);
        */
        return(0);
    case 505:
        /*
        return(SEQ);
        */
        return(0);
    case 506:
        return(&(x_param->BK_WORK_KEY_LEN));
   }

    err_msg("[%s:%d] give_addr() [%d] outof [0-800]",__FILE__,__LINE__,serial);
    return NULL;
}

/*---------------------------------------------------------------------
 *Function Name : give_size
 *       Desc : 取在交换输出域中指定号的域的大小
 *---------------------------------------------------------------------*/
int give_size(int serial)
{
    switch(serial)
    {
    case 0:   return(0);
    case 1:   return(sizeof(g_hostio.device));
    case 2:   return(sizeof(g_hostio.tx_code));
    case 3:   return(sizeof(g_hostio.trn_id));
    case 4:   return(sizeof(g_hostio.return_code));
    case 5:   return(sizeof(g_hostio.trn_date));
    case 6:   return(sizeof(g_hostio.trn_time));
    case 7:   return(sizeof(g_hostio.tx_seqno));
    case 8:   return(sizeof(g_hostio.corr_seqno));
    case 9:   return(sizeof(g_hostio.err_code));
    case 10:  return(sizeof(g_hostio.mac));

    case 11:  return(sizeof(g_hostio.card_no));
    case 12:  return(sizeof(g_hostio.cardseq));
    case 13:  return(sizeof(g_hostio.tx_acn));
    case 14:  return(sizeof(g_hostio.card_trn_type));
    case 15:  return(sizeof(g_hostio.trk3i));
    case 16:  return(sizeof(g_hostio.trk2i));
    case 17:  return(sizeof(g_hostio.tx_amt));
    case 18:  return(sizeof(g_hostio.money_type));
    case 19:  return(sizeof(g_hostio.tfr_ac1));
    case 20:  return(sizeof(g_hostio.tfr_ac2));

    case 21:  return(sizeof(g_hostio.tfr_ac3));
    case 22:  return(sizeof(g_hostio.tfr_ac4));
    case 23:  return(sizeof(g_hostio.req_info));
    case 24:  return(sizeof(g_hostio.f_end));
    case 25:  return(sizeof(g_hostio.rej_cod));
    case 26:  return(sizeof(g_hostio.packet_content));
    case 27:  return(sizeof(g_hostio.var_packet_len));
    case 28:  return(sizeof(g_hostio.comm_st));
    case 29:  return(sizeof(g_hostio.payment_no));
    case 30:  return(sizeof(g_hostio.payment_date));

    case 31:  return(sizeof(g_hostio.agency_seqno));
    case 32:  return(sizeof(g_hostio.s_ip));
    case 33:  return(sizeof(g_hostio.local_date));
    case 34:  return(sizeof(g_hostio.local_time));
    case 35:  return(sizeof(g_hostio.jiatmp1));
    case 36:  return(sizeof(g_hostio.jiatmp2));
    case 37:  return(sizeof(g_hostio.key_len));
    case 38:  return(sizeof(g_hostio.oldpin_off));
    case 39:  return(sizeof(g_hostio.oldpin));
    case 40:  return(sizeof(g_hostio.newpin));
    case 41:  return(sizeof(g_hostio.newpin_off));
    case 42:  return(sizeof(g_hostio.result));
    case 43:  return(sizeof(g_hostio.flow_flag));
    case 44:  return(sizeof(g_hostio.xml_headbuf));         /* xml报文头 */
    case 45:  return(sizeof(g_hostio.hx_trancode));         /* hx交易码 */
    case 46:  return(sizeof(g_hostio.hx_returncode));       /* hx返回交易码 */
    case 47:  return(sizeof(g_hostio.http_headlen));        /* http头长度 */
    case 48:  return(sizeof(g_hostio.http_bodylen));        /* http体长度 */
    case 49:  return(sizeof(g_hostio.http_headbuf));        /* http报文头 */
    case 50:  return(sizeof(g_hostio.pub_seqlen));          /* 主流水号 */
    case 51:  return(sizeof(g_hostio.pub_inlen));           /* 输入串长度 */
    case 52:  return(sizeof(g_hostio.pub_outlen));          /* 输出串长度 */
    case 53:  return(sizeof(g_hostio.pub_baklen));          /* 备用长度变量 */
    case 54:  return(sizeof(g_hostio.pub_charseq1));        /* 流水号1 */
    case 55:  return(sizeof(g_hostio.pub_charseq2));        /* 流水号2 */
    case 56:  return(sizeof(g_hostio.pub_errcode));         /* 返回错误码 */
    case 57:  return(sizeof(g_hostio.pub_errmsg));          /* 返回错误描述 */
    case 58:  return(sizeof(g_hostio.pub_trancode));        /* 交易码 */
    case 59:  return(sizeof(g_hostio.pub_returncode));      /* 返回交易码 */


    /*----------------------------------------
     *以下是参数配置在共享内存中映像---ADS-ID
     *----------------------------------------*/
    case 500: return(6);
    case 501: return(3);
    case 502: return(3);
    case 503: return(1);
    case 504: return(6);
    case 505: return(6);
    case 506: return(1);
    }
    err_msg("[%s:%d] give_size() [%d] outof [0-800]",__FILE__,__LINE__,serial);
    return -1;
}




