#include "ads_head.h"
#include "fn_auth.h"
#include "fn_all.h"
#include "err_auth.h"
#include "comm_adsm.h"

short auth_ty_add_recommend()
{
    char days[10+1]  = {"\0"};
    char contact_phone[30+1] = {"\0"};
    char tmpbuf[128] = {"\0"};
    int  iRet;
    char trade_date[10] = {"\0"};
    char trade_date_mode[15] = {"\0"};
    
    int total_trans_num = 0;
    int trans_num_xxx = 0;
    int total_count_num = 0;

    int offset = 0;
    int limit = 25;
    int trans_index = 0; 
    char xml_path[1024] = {"\0"};
    char uid_pcid[128] = {"\0"};

    char super_uid[12]={"\0"};
    char refer_mobile[20]={"\0"};

    char refer_uid[12]={"\0"};
    char uid[12]={"\0"};
    int cmer_level = 0;
    
    //获取已注册商户总数量
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fmobile) AS Ftotal_trans_num \
             FROM adsdb5.t_gypay_ty_cmer");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量失败");
        err_msg("[%s:%d] 获取商户总数量uid",
                __FILE__,__LINE__);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total_trans_num",tmpbuf,sizeof(tmpbuf));
        total_trans_num = atoi(tmpbuf);
        trans_num_xxx = total_trans_num;
    }

    limit = total_trans_num > limit ? limit : total_trans_num;
    /* 开启事务 */
    begin_trans(); 

    err_msg("[%s:%d] total_trans_num = %d limit = %d ",__FILE__,__LINE__,total_trans_num,limit);
    do    
    {
        //获取流水ID 每次最大获取25个
        snprintf(sql,sizeof(sql),"SELECT Frefer_mobile,Fuid,Frefer_uid \
            FROM adsdb5.t_gypay_ty_cmer \
            ORDER BY Fmobile ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql)); 
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T3");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败]",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } 
        
        //根据trans ID循环
        for(trans_index = 1; trans_index <= limit; trans_index++)    
        {
            memset(refer_uid,0,sizeof(refer_uid));
            memset(uid,0,sizeof(uid));
            memset(refer_mobile,0,sizeof(refer_mobile));
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, uid, sizeof(uid));
            
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/refer_mobile", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, refer_mobile, sizeof(refer_mobile));     

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/refer_uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, refer_uid, sizeof(refer_uid));

            if(strlen(refer_uid)==0)
            {
                //获取推荐人的UID
                snprintf(sql,sizeof(sql),"SELECT Fuid \
                    FROM adsdb5.t_gypay_ty_cmer \
                    WHERE Fmobile=\'%s\'",refer_mobile);
                iRet = adssql_query(sql,strlen(sql)); 
                if(iRet == -1)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
                    err_msg("[%s:%d] 获取流水ID失败",
                            __FILE__,__LINE__);
                    rollback_trans();
                    return (-1);
                }
                
                strcpy(tmpbuf,"/ret/root/T4");
                iRet = adssql_fetch_resultxml_delF(tmpbuf);
                if (iRet == -1) {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
                    err_msg("[%s:%d] 获取流水ID失败",
                            __FILE__,__LINE__);
                    rollback_trans();
                    return (-1);
                } else if (iRet == 0) {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
                    err_msg("[%s:%d] 获取流水ID失败]",
                            __FILE__,__LINE__);
                    rollback_trans();
                    return (-1);
                } 
                else
                {                
                    adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid",refer_uid,sizeof(refer_uid));
                }
                
            }

            
            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_gypay_ty_cmer SET \
                      Frefer_uid =    \'%s\' \
                      WHERE Frefer_mobile =    \'%s\'", 
                      refer_uid,refer_mobile);
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
                err_msg("[%s:%d] 新增用户名信息失败 refer_uid[%s]",
                      __FILE__,__LINE__,refer_uid);
                rollback_trans();
                return (-1);
            }
            
            //插入用户推荐表
            snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_gypay_auth_recommend    SET \
                    Fuid = \'%s\', \
                    Fuid_rec = \'%s\', \
                    Fmobile_rec= \'%s\', \
                    Fdecide = %d , \
                    Fstate = 2, \
                    Fcreate_time  = NOW(), \
                    Factual_time=\'0000-00-00 00:00:00\'",
                    uid,
                    refer_uid,
                    refer_mobile,
                    1);
            
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1) 
            {
                  strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
                  strcpy(g_hostio.pub_errmsg,"新增用户推荐信息失败");
                  err_msg("[%s:%d] 新增用户推荐信息失败  stUser.uid=[%s]", __FILE__,__LINE__,uid);
                  rollback_trans();
                  return (-1);
            } 
            
            total_count_num++;
        }

        offset = offset + limit;
        total_trans_num = total_trans_num - limit;
        limit = total_trans_num > limit  ? limit : total_trans_num;    
    
    }while(limit > 0);

    err_msg("[%s:%d] 商户数量%d,共生成统计数%d",__FILE__,__LINE__,trans_num_xxx ,total_count_num);

    
    commit_trans();
    return total_count_num;
}


# if 0
short gypay_update_fee_split_used()
{
    char days[10+1]  = {"\0"};
    char trans_id[16+1] = {"\0"};
    char tmpbuf[128] = {"\0"};
    int  iRet;
    char trade_date[10] = {"\0"};
    char trade_date_mode[15] = {"\0"};
    
    int total_trans_num = 0;
    int trans_num = 0;
    int total_count_num = 0;

    int offset = 0;
    int limit = 25;
    int trans_index = 0; 

    char xml_path[30]={"\0"};
    char uid[12]={"\0"};
   
    long long amount = 0;
    int rate = 0;
    int rate_level[6] = { 0 };
    int rate_sub=0;
    long long fee_split[6] = { 0 };
    int i= 0;
    char pm_no[11] = {"\0"};

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/trade_date",trade_date,sizeof(trade_date));

    strcpy(trade_date_mode,trade_date);
    int len = strlen(trade_date_mode);
    trade_date_mode[len]='%';

    //获取流水总数量?
    snprintf(sql,sizeof(sql),"SELECT COUNT(Ftrans_id) AS Ftotal_trans_num \
            FROM adsdb5.t_gypay_trans WHERE Fresult=1 AND Ftrade_date like \'%s\'",trade_date_mode);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量失败");
        err_msg("[%s:%d] 获取商户总数量uid",
                __FILE__,__LINE__);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total_trans_num",tmpbuf,sizeof(tmpbuf));
        total_trans_num = atoi(tmpbuf);
        trans_num = total_trans_num;
    }

    //根据流水按批次去查询
    limit = total_trans_num > limit ? limit : total_trans_num;

    err_msg("[%s:%d] total_trans_num = %d limit = %d ",__FILE__,__LINE__,total_trans_num,limit);
    do    
    {
        //获取流水ID 每次最大获取25个
        snprintf(sql,sizeof(sql),"SELECT Ftrans_id,Fuid,Fpm_no,Famount \
            FROM adsdb5.t_gypay_trans WHERE Fresult=1 AND Ftrade_date like \'%s\'\
            ORDER BY Ftrans_id ASC LIMIT %d,%d",trade_date_mode,offset,limit);
        iRet = adssql_query(sql,strlen(sql)); 
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T3");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_NO_TRANS_RECORD);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败]",
                    __FILE__,__LINE__);
            return (-1);
        } 

        //根据trans ID循环
        for(trans_index = 1; trans_index <= limit; trans_index++)    
        {
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, uid, sizeof(uid)); 

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/trans_id", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, trans_id, sizeof(trans_id)); 

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/pm_no", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, pm_no, sizeof(pm_no)); 
            
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/amount", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf)); 
            amount = atol(tmpbuf);

            
            err_msg("[%s:%d] 获取到 trans_id[%s] uid[%s] pm_no[%s]",__FILE__,__LINE__,trans_id,uid,pm_no);

            
            /*获取费率信息*/
            snprintf(sql,sizeof(sql),"SELECT Frate_1,Frate_2,Frate_3,Frate_4,Frate_5,Frate_6 \
                    FROM adsdb5.t_gypay_pay_mode WHERE Fpm_no = \'%s\'",pm_no);
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"查询用户费率失败");
                err_msg("[%s:%d] 查询费率失败 pm_no[%s]",
                        __FILE__,__LINE__,pm_no);
                return (-1);
            }
            
            strcpy(tmpbuf,"/ret/root/T4");
            iRet = adssql_fetch_resultxml_delF(tmpbuf);
            if (iRet == -1) {
                strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"获取用户费率失败");
                err_msg("[%s:%d] 获取费率信息失败  pm_no[%s]",
                        __FILE__,__LINE__,pm_no);
                return (-1);
            } else if (iRet == 0) {
                strcpy(g_hostio.pub_errcode,ERR_GYPAY_NO_TRANS_RECORD);
                strcpy(g_hostio.pub_errmsg,"该用户费率不存在");
                err_msg("[%s:%d] 订单费率不存在 pm_no[%s]",
                        __FILE__,__LINE__,pm_no);
                return (-1);
            } else {
                adsxml_GetElement(g_xmlhandle,"/ret/root/T4/rate_1",tmpbuf,sizeof(tmpbuf));
                rate_level[0] = atoi(tmpbuf);
                adsxml_GetElement(g_xmlhandle,"/ret/root/T4/rate_2",tmpbuf,sizeof(tmpbuf));
                rate_level[1] = atoi(tmpbuf);
                adsxml_GetElement(g_xmlhandle,"/ret/root/T4/rate_3",tmpbuf,sizeof(tmpbuf));
                rate_level[2] = atoi(tmpbuf);
                adsxml_GetElement(g_xmlhandle,"/ret/root/T4/rate_4",tmpbuf,sizeof(tmpbuf));
                rate_level[3] = atoi(tmpbuf);
                adsxml_GetElement(g_xmlhandle,"/ret/root/T4/rate_5",tmpbuf,sizeof(tmpbuf));
                rate_level[4] = atoi(tmpbuf);
                adsxml_GetElement(g_xmlhandle,"/ret/root/T4/rate_6",tmpbuf,sizeof(tmpbuf));
                rate_level[5] = atoi(tmpbuf);

                err_msg("[%s:%d] 查询到rate_level[0]是%d,uid是%s",__FILE__,__LINE__,rate_level[0],uid);
            }

            //分润算法
            for(i = 0; i < 5; i++)
            {
                if(rate_level[i] != 0 && rate_level[i+1] != 0){
                    rate_sub = rate_level[i+1] - rate_level[i];
                    fee_split[i] = (amount*rate_sub)/FEE_UNIT;
                }
            }

            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_gypay_trans SET \
                    Famount_1 = %d, \
                    Famount_2 = %d, \
                    Famount_3 = %d, \
                    Famount_4 = %d, \
                    Famount_5 = %d, \
                    Famount_6 = %d, \
                    Frate_1 = %d, \
                    Frate_2 = %d, \
                    Frate_3 = %d, \
                    Frate_4 = %d, \
                    Frate_5 = %d, \
                    Frate_6 = %d, \
                    Fmodify_time = NOW() \
                    WHERE Ftrans_id = \'%s\'",                    
                    fee_split[0],fee_split[1],fee_split[2],fee_split[3],fee_split[4],fee_split[5],
                    rate_level[0],rate_level[1],rate_level[2],rate_level[3],rate_level[4],rate_level[5],
                    trans_id);         

            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1) {
                strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_UPDATE);
                strcpy(g_hostio.pub_errmsg,"更新订单信息失败");
                err_msg("[%s:%d] 更新订单信息失败 trans_id=[%s] ",
                        __FILE__,__LINE__,trans_id);
                return (-1);
            }  
            total_count_num++;
            memset(&fee_split,0,sizeof(fee_split));
            memset(&rate_level,0,sizeof(rate_level));
        }

        offset = offset + limit;
        total_trans_num = total_trans_num - limit;
        limit = total_trans_num > limit  ? limit : total_trans_num;       
    
    }while(limit > 0);

    err_msg("[%s:%d] 日流水统计日期%s,商户数量%d,共生成统计数%d",__FILE__,__LINE__,trade_date,trans_num ,total_count_num);
    
    return 0;
}
#endif



short auth_ty_add_cmer_level( int level_type)
{
    char days[10+1]  = {"\0"};
    char contact_phone[30+1] = {"\0"};
    char tmpbuf[128] = {"\0"};
    int  iRet;
    char trade_date[10] = {"\0"};
    char trade_date_mode[15] = {"\0"};
    
    int total_trans_num = 0;
    int trans_num = 0;
    int total_count_num = 0;

    int offset = 0;
    int limit = 25;
    int trans_index = 0; 
    char xml_path[1024] = {"\0"};
    char uid_pcid[128] = {"\0"};

    char super_uid[12]={"\0"};
    char mobile[20]={"\0"};

    char uid_exsit[12]={"\0"};
    char uid[12]={"\0"};
    char old_uid[12]={"\0"};
    int cmer_level = 0;
    


    //获取已注册商户总数量
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fmobile) AS Ftotal_trans_num \
             FROM adsdb5.t_gypay_ty_cmer WHERE Ftype=%d",level_type);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量失败");
        err_msg("[%s:%d] 获取商户总数量uid",
                __FILE__,__LINE__);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total_trans_num",tmpbuf,sizeof(tmpbuf));
        total_trans_num = atoi(tmpbuf);
        trans_num = total_trans_num;
    }

    limit = total_trans_num > limit ? limit : total_trans_num;
    /* 开启事务 */
    begin_trans(); 

    err_msg("[%s:%d] total_trans_num = %d limit = %d ",__FILE__,__LINE__,total_trans_num,limit);
    do    
    {
        //获取流水ID 每次最大获取25个
        snprintf(sql,sizeof(sql),"SELECT Fuid,Fmobile,Fsuper_uid,Flevel,Ftype \
            FROM adsdb5.t_gypay_ty_cmer WHERE Ftype=%d\
            ORDER BY Fmobile ASC LIMIT %d,%d",level_type,offset,limit);
        iRet = adssql_query(sql,strlen(sql)); 
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T3");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败]",
                    __FILE__,__LINE__);
            return (-1);
        } 
        
        //根据trans ID循环
        for(trans_index = 1; trans_index <= limit; trans_index++)    
        {

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, uid_exsit, sizeof(uid_exsit));
            
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/mobile", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, mobile, sizeof(mobile)); 

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/super_uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, super_uid, sizeof(super_uid)); 

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/level", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf)); 
            cmer_level = atoi(tmpbuf);

            //snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/type", trans_index);
            //adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf)); 
            //type = atoi(tmpbuf);            

            memset(old_uid,0,sizeof(old_uid));
            //查询是否已经注册
            if(0==CommAuthGetUidByMobile(mobile,old_uid))
            {
            }
            err_msg("[%s:%d] 获取到 mobile[%s] uid_exsit[%s] super_uid[%s] cmer_level[%d] old_uid[%s]",
                __FILE__,__LINE__,mobile,uid_exsit,super_uid,cmer_level,old_uid);
            
            if(cmer_level !=0  && strlen(uid_exsit)==10)
            {
                continue;
            }

            if(strlen(uid_exsit)==0 && cmer_level!=0)
            {
            //生成新的ID
                switch(cmer_level)
                {
                    case 1:
                        break;
                    case 2:
                        snprintf(uid,sizeof(uid),"92%08d",ads_get_seq(22, 1));break;
                    case 3:
                        snprintf(uid,sizeof(uid),"93%08d",ads_get_seq(23, 1));break;
                    case 4:
                        snprintf(uid,sizeof(uid),"94%08d",ads_get_seq(24, 1));break;
                    case 5:
                        snprintf(uid,sizeof(uid),"95%08d",ads_get_seq(25, 1));break;
                    case 6:
                        snprintf(uid,sizeof(uid),"96%08d",ads_get_seq(26, 1));break;
                    default:
                    {
                        err_msg("[%s:%d] 商户级别不正确[%d]",__FILE__,__LINE__,cmer_level);
                        rollback_trans();
                        return (-1);
                    }
                }

                //更新UID
                snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_gypay_ty_cmer SET \
                          Fuid =    \'%s\', \
                          Fold_uid =  \'%s\' \
                          WHERE Fmobile =    \'%s\' ", 
                          uid,old_uid,mobile);
                 
                iRet = adssql_query(sql,strlen(sql));
                if(iRet == -1)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
                    strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
                    err_msg("[%s:%d] 新增用户名信息失败 uid[%s]",
                          __FILE__,__LINE__,uid);
                    rollback_trans();
                    return (-1);
                }
            }



            //并更新他推荐人的下级的Fsuper_uid，相同级别推荐
            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_gypay_ty_cmer SET \
                      Fsuper_uid =    \'%s\', \
                      Flevel=%d \
                      WHERE Frefer_mobile =    \'%s\'  AND Ftype=%d", 
                      super_uid,cmer_level,mobile,level_type);
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
                err_msg("[%s:%d] 新增用户名信息失败 uid[%s]",
                      __FILE__,__LINE__,uid);
                rollback_trans();
                return (-1);
            }

            //并更新他推荐人的下级的Fsuper_uid，下级级别推荐
            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_gypay_ty_cmer SET \
                      Fsuper_uid =    \'%s\', \
                      Flevel=%d \
                      WHERE Frefer_mobile =    \'%s\'  AND Ftype>%d", 
                      uid,cmer_level+1,mobile,level_type);
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
                err_msg("[%s:%d] 新增用户名信息失败 uid[%s]",
                      __FILE__,__LINE__,uid);
                rollback_trans();
                return (-1);
            }

            
            total_count_num++;
        }

        offset = offset + limit;
        total_trans_num = total_trans_num - limit;
        limit = total_trans_num > limit  ? limit : total_trans_num;    
    
    }while(limit > 0);

    err_msg("[%s:%d] 商户数量%d,共生成统计数%d",__FILE__,__LINE__,trans_num ,total_count_num);

    
    commit_trans();
    return total_count_num;
}


short auth_ty_make_uid()
{
    char days[10+1]  = {"\0"};
    char contact_phone[30+1] = {"\0"};
    char tmpbuf[128] = {"\0"};
    int  iRet;
    char trade_date[10] = {"\0"};
    char trade_date_mode[15] = {"\0"};
    
    int total_trans_num = 0;
    int trans_num = 0;
    int total_count_num = 0;

    int offset = 0;
    int limit = 25;
    int trans_index = 0; 
    char xml_path[1024] = {"\0"};
    char uid_pcid[128] = {"\0"};

    char super_uid[12]={"\0"};
    char mobile[20]={"\0"};
    char refer_mobile[20]={"\0"};


    char old_uid[12]={"\0"};
    char uid[12]={"\0"};
    int rate = 0;
    int state = 0;
    char name[32]={"\0"};
    int level = 0;
    
    //获取已注册商户总数量
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fmobile) AS Ftotal_trans_num \
             FROM adsdb5.t_gypay_ty_cmer");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量失败");
        err_msg("[%s:%d] 获取商户总数量uid",
                __FILE__,__LINE__);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total_trans_num",tmpbuf,sizeof(tmpbuf));
        total_trans_num = atoi(tmpbuf);
        trans_num = total_trans_num;
    }

    limit = total_trans_num > limit ? limit : total_trans_num;
    /* 开启事务 */
    begin_trans(); 

    err_msg("[%s:%d] total_trans_num = %d limit = %d ",__FILE__,__LINE__,total_trans_num,limit);
    do    
    {
        //获取流水ID 每次最大获取25个
        //Fname    | Fmobile     | Fuid       | Fold_uid   | Fsuper_uid | Flevel_desc | Ftype | Flevel | Frate
        snprintf(sql,sizeof(sql),"SELECT Fmobile,Flevel \
            FROM adsdb5.t_gypay_ty_cmer \
            ORDER BY Fmobile ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql)); 
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T3");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败]",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } 
        
        //根据trans ID循环
        for(trans_index = 1; trans_index <= limit; trans_index++)    
        {
            //Fname,Fmobile,Fuid,Fold_uid,Fsuper_uid,Flevel,Frate
            memset(old_uid,0,sizeof(old_uid));
            memset(uid,0,sizeof(uid));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/mobile", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, mobile, sizeof(mobile));
            
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/level", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            level = atoi(tmpbuf);

            err_msg("[%s:%d] %s %d ",__FILE__,__LINE__,mobile,level);

            
            if(0==CommAuthGetUidByMobile(mobile,old_uid))
            {
                state = 2;
                strcpy(uid,old_uid);
            }
            else
            {
                state = 1;
                //生成新的UID
                if(0 != CommGypayMakeNewUid(level,uid))
                {
                    err_msg("[%s:%d] 生成新的UID失败 [%d]",__FILE__,__LINE__,level);
                    rollback_trans();
                    return (-1);
                }  
            }             
             snprintf(sql,sizeof(sql),"update adsdb5.t_gypay_ty_cmer SET \
                      Fuid = \'%s\', \
                      Fold_uid= \'%s\' \
                      WHERE Fmobile=\'%s\'",
                      uid,old_uid,mobile);
             iRet = adssql_query(sql,strlen(sql));
             if(iRet == -1)
             {
                 strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
                 strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
                 err_msg("[%s:%d] 新增用户名信息失败 uid[%s]",
                       __FILE__,__LINE__,uid);
                 rollback_trans();
                 return (-1);
             }

            snprintf(sql,sizeof(sql),"update adsdb5.t_gypay_ty_cmer SET \
                     Frefer_uid= \'%s\' \
                     WHERE Frefer_mobile=\'%s\'",
                     uid,mobile);
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
                strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
                err_msg("[%s:%d] 新增用户名信息失败 uid[%s]",
                      __FILE__,__LINE__,uid);
                rollback_trans();
                return (-1);
            }

                    
            //todo 要考虑前后依赖关系
                        
            total_count_num++;
        }

        offset = offset + limit;
        total_trans_num = total_trans_num - limit;
        limit = total_trans_num > limit  ? limit : total_trans_num;    
    
    }while(limit > 0);

    err_msg("[%s:%d] 商户数量%d,共生成统计数%d",__FILE__,__LINE__,trans_num ,total_count_num);
    commit_trans();

    return total_count_num;
}


short auth_ty_reg(char *uid,char *old_uid,char *refer_uid,char *name,char* mobile,char * refer_mobile,int level,int rate)
{
    char tmpbuf[128];
    int  iRet;
    int refer_cmer_level = 0;

    struct ST_CMER_SHORTNAME {
        char uid[10+1];
        char short_name[20+1];
    };    
    struct ST_CMER_SHORTNAME cmer[6]={{"\0","\0"}};
    int rate_level[6] = {0};
    char username[32+1]= {"\0"};
    char pwd[32+1]= {"\0"};
    int user_type = 11;
    char pm_no[12+1]= {"\0"};
    int i =0;
    int init_level = 0;


    if(level==2)
    {    
        strcpy(cmer[0].uid,"9100000006");
        strcpy(cmer[0].short_name,"天一众创");        
        rate_level[0] = 300;       
    }
    else
    {                
        //根据UID查询推荐人的商户信息
        snprintf(sql,sizeof(sql),"SELECT Fcmer_level,Fuid_1,Fshort_name_1,Fuid_2,Fshort_name_2,Fuid_3,Fshort_name_3, \
            Fuid_4,Fshort_name_4,Fuid_5,Fshort_name_5,Fuid_6,Fshort_name_6 \
            FROM adsdb5.t_gypay_cmer_info WHERE Fuid = \'%s\' ",refer_uid);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询用户UID失败");
            err_msg("[%s:%d] 商户信息失败 refer_uid[%s]",
                    __FILE__,__LINE__,refer_uid);
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T4");
        iRet = adssql_fetch_resultxml_delF(tmpbuf);
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取商户信息失败");
            err_msg("[%s:%d] 获取商户信息失败  refer_uid[%s]",
                    __FILE__,__LINE__,refer_uid);
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"该用户信息不存在");
            err_msg("[%s:%d] PPPPPPPPP商户信息不存在 refer_uid[%s]",
                    __FILE__,__LINE__,refer_uid);
            return (-2);
        } else {
            adsxml_GetElement(g_xmlhandle,"/ret/root/T4/cmer_level",tmpbuf,sizeof(tmpbuf));
            refer_cmer_level = atoi(tmpbuf);
            adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_1",cmer[0].uid,sizeof(cmer[0].uid));
            adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_1",cmer[0].short_name,sizeof(cmer[0].short_name));
        
            adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_2",cmer[1].uid,sizeof(cmer[1].uid));
            adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_2",cmer[1].short_name,sizeof(cmer[1].short_name));
            adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_3",cmer[2].uid,sizeof(cmer[2].uid));
            adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_3",cmer[2].short_name,sizeof(cmer[2].short_name)); 
            adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_4",cmer[3].uid,sizeof(cmer[3].uid));
            adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_4",cmer[3].short_name,sizeof(cmer[3].short_name));
            adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_5",cmer[4].uid,sizeof(cmer[4].uid));
            adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_5",cmer[4].short_name,sizeof(cmer[4].short_name));
            adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_6",cmer[5].uid,sizeof(cmer[5].uid));
            adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_6",cmer[5].short_name,sizeof(cmer[5].short_name)); 
        
            err_msg("[%s:%d] 查询到refer_cmer_level是%d,uid是%s",__FILE__,__LINE__,refer_cmer_level,refer_uid);
        }

        /*获取推荐人的费率*/
        snprintf(sql,sizeof(sql),"SELECT Frate_1,Frate_2,Frate_3,Frate_4,Frate_5,Frate_6 \
                FROM adsdb5.t_gypay_pay_mode WHERE Fuid = \'%s\' AND Fpm_id= %d AND Faging = %d",refer_uid,1,1);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
            err_msg("[%s:%d] 查询支付费率失败 refer_uid[%s]",
                    __FILE__,__LINE__,refer_uid);
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T5");
        iRet = adssql_fetch_resultxml_delF(tmpbuf);
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
            err_msg("[%s:%d] 查询支付费率失败  refer_uid[%s]",
                    __FILE__,__LINE__,refer_uid);
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
            err_msg("[%s:%d] 查询支付费率失败 refer_uid[%s]",
                    __FILE__,__LINE__,refer_uid);
            return (-1);
        } else {
            adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_1",tmpbuf,sizeof(tmpbuf));
            rate_level[0]= atoi(tmpbuf);  
            adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_2",tmpbuf,sizeof(tmpbuf));
            rate_level[1]= atoi(tmpbuf);  
            adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_3",tmpbuf,sizeof(tmpbuf));
            rate_level[2]= atoi(tmpbuf);  
            adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_4",tmpbuf,sizeof(tmpbuf));
            rate_level[3]= atoi(tmpbuf);  
            adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_5",tmpbuf,sizeof(tmpbuf));
            rate_level[4]= atoi(tmpbuf);  
            adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_6",tmpbuf,sizeof(tmpbuf));
            rate_level[5]= atoi(tmpbuf);          
            err_msg("[%s:%d] 查询到rate是%d,uid是%s",__FILE__,__LINE__,rate_level[0],refer_uid);
        }    
    }

    if(strlen(old_uid)!=10)
    {   
        //获取默认用户名
        if(-1==CommGypayGetInitUsername(mobile,username))
        {
            err_msg("[%s:%d] 获取初始密码错误 [%s]",__FILE__,__LINE__,mobile);
            return (-1);
        }  
        
        //获取默认密码
        if(-1==CommGypayGetInitPwd(mobile,pwd))
        {
            err_msg("[%s:%d] 获取初始密码错误 [%s]",__FILE__,__LINE__,mobile);
            return (-1);
        }        
    }

    strcpy(cmer[level-1].uid,uid);
    strcpy(cmer[level-1].short_name,name);
    //检查中间是否有空层
    for(i =0;i<6;i++)
    {
        if(i<level-1)
        {   
            if(strlen(cmer[i].uid)==0)            
                strcpy(cmer[i].uid,"-");
        }

        if(i>level-1)
        {   
            memset(cmer[i].uid,0x00,sizeof(cmer[i].uid));
            memset(cmer[i].short_name,0x00,sizeof(cmer[i].short_name));
        }      
    }
    

    //商户基本信息表
    snprintf(sql,sizeof(sql),"SELECT Fuid \
                FROM adsdb5.t_gypay_cmer_info WHERE Fuid=\'%s\'",uid);
    iRet = adssql_query(sql,strlen(sql)); 
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
        err_msg("[%s:%d] 获取流水ID失败",
                __FILE__,__LINE__);
        //rollback_trans();
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T7");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
        err_msg("[%s:%d] 获取流水ID失败",
                __FILE__,__LINE__);
        //rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_gypay_cmer_info SET \
                 Fuid =  \'%s\', \
                 Fshort_name=  \'%s\', \
                 Fcmer_level = %d, \
                 Fname=  \'%s\', \
                 Fcontact_name    = \'%s\', \
                 Fcontact_phone = \'%s\', \
                 Fuid_1 =  \'%s\', \
                 Fshort_name_1    =  \'%s\', \
                 Fuid_2 =  \'%s\', \
                 Fshort_name_2    =  \'%s\', \
                 Fuid_3 =  \'%s\', \
                 Fshort_name_3    =  \'%s\', \
                 Fuid_4 =  \'%s\', \
                 Fshort_name_4    =  \'%s\', \
                 Fuid_5 =  \'%s\', \
                 Fshort_name_5    =  \'%s\', \
                 Fuid_6 =  \'%s\', \
                 Fshort_name_6    =  \'%s\', \
                 Fstate = %d, \
                 Fcreate_time = NOW()",
                 uid,name,level,name,name,mobile,
                 cmer[0].uid, cmer[0].short_name,cmer[1].uid, cmer[1].short_name,
                 cmer[2].uid, cmer[2].short_name,cmer[3].uid, cmer[3].short_name,
                 cmer[4].uid, cmer[4].short_name,cmer[5].uid, cmer[5].short_name,
                 6);
        
         iRet = adssql_query(sql,strlen(sql));
         if(iRet == -1)
         {
             strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
             strcpy(g_hostio.pub_errmsg,"新增商户失败");
             err_msg("[%s:%d] 新增商户失败 new_uid[%s]",
                     __FILE__,__LINE__,uid);
             //rollback_trans();
             return (-1);
         }

    } 
    else
    {
        snprintf(sql,sizeof(sql),"update adsdb5.t_gypay_cmer_info SET \
                 Fshort_name=  \'%s\', \
                 Fcmer_level = %d, \
                 Fname=  \'%s\', \
                 Fcontact_name    = \'%s\', \
                 Fuid_1 =  \'%s\', \
                 Fshort_name_1    =  \'%s\', \
                 Fuid_2 =  \'%s\', \
                 Fshort_name_2    =  \'%s\', \
                 Fuid_3 =  \'%s\', \
                 Fshort_name_3    =  \'%s\', \
                 Fuid_4 =  \'%s\', \
                 Fshort_name_4    =  \'%s\', \
                 Fuid_5 =  \'%s\', \
                 Fshort_name_5    =  \'%s\', \
                 Fuid_6 =  \'%s\', \
                 Fshort_name_6    =  \'%s\', \
                 Fmodify_time = NOW() \
                 WHERE Fuid=\'%s\'",
                 name,level,name,name,
                 cmer[0].uid, cmer[0].short_name,cmer[1].uid, cmer[1].short_name,
                 cmer[2].uid, cmer[2].short_name,cmer[3].uid, cmer[3].short_name,
                 cmer[4].uid, cmer[4].short_name,cmer[5].uid, cmer[5].short_name,
                 uid);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
            err_msg("[%s:%d] 新增用户名信息失败 uid[%s]",
                  __FILE__,__LINE__,uid);
            //rollback_trans();
            return (-1);
        }
    }    

    //费率表
    if(level>=2)
    {
        if(rate_level[0]>300)  rate_level[0]=300;
    }

    if(level>=3)
    {
        if(rate_level[1]>300)  rate_level[1]=300;
    }

    if(level>=4)
    {
        if(rate_level[2]>350)  rate_level[2]=350;
    }

    rate_level[level-1]=rate;    
    for(i =level;i<6;i++)
    {
        rate_level[i]=0;
    }    
    snprintf(sql,sizeof(sql),"SELECT Frate \
                FROM adsdb5.t_gypay_pay_mode WHERE Fuid=\'%s\' AND Fpm_id=1 AND Faging=1",uid);
    iRet = adssql_query(sql,strlen(sql)); 
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
        err_msg("[%s:%d] 获取流水ID失败",
                __FILE__,__LINE__);
        //rollback_trans();
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T11");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
        err_msg("[%s:%d] 获取流水ID失败",
                __FILE__,__LINE__);
        //rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        snprintf(pm_no,sizeof(pm_no),"70%08d",ads_get_seq(13, 1));
        snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_gypay_pay_mode SET \
                 Fpm_no = \'%s\', \
                 Fuid =  \'%s\', \
                 Fpm_id =  1, \
                 Faging = 1, \
                 Frate = %d,\
                 Frate_1 = %d,\
                 Frate_2 = %d,\
                 Frate_3 = %d,\
                 Frate_4 = %d,\
                 Frate_5 = %d,\
                 Frate_6 = %d,\
                 Fvalid = 1, \
                 Fcreate_time = NOW()",
                 pm_no,uid,rate,
                 rate_level[0],rate_level[1],rate_level[2],rate_level[3],rate_level[4],rate_level[5]);
        
         iRet = adssql_query(sql,strlen(sql));
         if(iRet == -1)
         {
             strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
             strcpy(g_hostio.pub_errmsg,"新增商户支付方式失败");
             err_msg("[%s:%d] 新增商户支付方式失败 uid[%s]",
                     __FILE__,__LINE__,uid);
             //rollback_trans();
             return (-1);
         }
    } 
    else
    {
        snprintf(sql,sizeof(sql),"update adsdb5.t_gypay_pay_mode SET \
                 Frate = %d,\
                 Frate_1 = %d,\
                 Frate_2 = %d,\
                 Frate_3 = %d,\
                 Frate_4 = %d,\
                 Frate_5 = %d,\
                 Frate_6 = %d, \
                 Fmodify_time = NOW() \
                 WHERE Fuid=\'%s\' AND Fpm_id=1 AND Faging=1",
                 rate,rate_level[0],rate_level[1],rate_level[2],rate_level[3],rate_level[4],rate_level[5],
                 uid);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
            err_msg("[%s:%d] 新增用户名信息失败 uid[%s]",
                  __FILE__,__LINE__,uid);
            //rollback_trans();
            return (-1);
        }
    }    
    //支付账户表和绑卡表 不需要更新

    //用户登录信息表
    user_type = level + 6;
    snprintf(sql,sizeof(sql),"SELECT Fuser_type \
                FROM adsdb5.t_auth_user WHERE Fuid=\'%s\'",uid);
    iRet = adssql_query(sql,strlen(sql)); 
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
        err_msg("[%s:%d] 获取流水ID失败",
                __FILE__,__LINE__);
        //rollback_trans();
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T8");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
        err_msg("[%s:%d] 获取流水ID失败",
                __FILE__,__LINE__);
        //rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        //插入用户登录信息表
        snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_user SET \
                 Fuid =  \'%s\', \
                 Fpwd =  \'%s\', \
                 Fname =  \'%s\', \
                 Fmobile =  \'%s\', \
                 Fuser_type =  %d , \
                 Fstate = 1,\
                 Flast_fail_num = 0, \
                 Flast_fail_min = 0, \
                 Flast_fail_time = \'0000-00-00 00:00:00\', \
                 Flast_fail_ip = \'000.000.000.000\', \
                 Flast_ip  = \'000.000.000.000\', \
                 Flast_time    = \'0000-00-00 00:00:00\',  \
                 Floading_ip   = \'1.1.1.1\', \
                 Floading_time = \'0000-00-00 00:00:00\',  \
                 Fcreate_time = NOW()",
                 uid,pwd,username,mobile,user_type);
         
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            strcpy(g_hostio.pub_errmsg,"新增商户登录信息失败");
            err_msg("[%s:%d] 新增商户登录信息失败 uid[%s]",
                  __FILE__,__LINE__,uid);
            //rollback_trans();
            return (-1);
        }    

    } 
    else
    {
        snprintf(sql,sizeof(sql),"update adsdb5.t_auth_user SET \
                 Fuser_type =  %d,\
                 Fmodify_time = NOW() \
                 WHERE Fuid=\'%s\'",
                 user_type,uid);
             
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
            err_msg("[%s:%d] 新增用户名信息失败 uid[%s]",
                  __FILE__,__LINE__,uid);
            //rollback_trans();
            return (-1);
        }
    }    

    //推荐人信息表
    snprintf(sql,sizeof(sql),"SELECT Fuid_rec \
                FROM adsdb5.t_gypay_auth_recommend WHERE Fuid=\'%s\'",uid);
    iRet = adssql_query(sql,strlen(sql)); 
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
        err_msg("[%s:%d] 获取流水ID失败",
                __FILE__,__LINE__);
        //rollback_trans();
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T9");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
        err_msg("[%s:%d] 获取流水ID失败",
                __FILE__,__LINE__);
        //rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        //增加推荐人信息表
        snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_gypay_auth_recommend    SET \
                Fuid = \'%s\', \
                Fuid_rec = \'%s\', \
                Fmobile_rec= \'%s\', \
                Fdecide = 1 , \
                Fstate = 2, \
                Fcreate_time  = NOW(), \
                Factual_time=\'0000-00-00 00:00:00\'",
                uid,
                refer_uid,
                refer_mobile);        
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1) 
        {
              strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
              strcpy(g_hostio.pub_errmsg,"新增用户推荐信息失败");
              err_msg("[%s:%d] 新增用户推荐信息失败", __FILE__,__LINE__);
              rollback_trans();
              return (-1);
        }     
    

    } 
    else
    {
        snprintf(sql,sizeof(sql),"update adsdb5.t_gypay_auth_recommend SET \
                 Fuid_rec = \'%s\', \
                 Fmobile_rec= \'%s\', \
                 Factual_time = NOW() \
                 WHERE Fuid=\'%s\'",
                 refer_uid,refer_mobile,uid);
             
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
            err_msg("[%s:%d] 新增用户名信息失败 uid[%s]",
                  __FILE__,__LINE__,uid);
            //rollback_trans();
            return (-1);
        }
    }
    
    //插入用户信息表
    snprintf(sql,sizeof(sql),"SELECT Fuid \
                    FROM adsdb5.t_auth_user_name WHERE Fname=\'%s\'",username);
    iRet = adssql_query(sql,strlen(sql)); 
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
        err_msg("[%s:%d] 获取流水ID失败",
                __FILE__,__LINE__);
        //rollback_trans();
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T17");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
        err_msg("[%s:%d] 获取流水ID失败",
                __FILE__,__LINE__);
        //rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        //插入用户名对应表
        snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_user_name SET \
                 Fuid =  \'%s\', \
                 Fname =  \'%s\', \
                 Fcreate_time = NOW() ",
                 uid,username);
             
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
            err_msg("[%s:%d] 新增用户名信息失败 username[%s]",
                  __FILE__,__LINE__,username);
            //rollback_trans();
            return (-1);
        }

    } 
    else
    {
        snprintf(sql,sizeof(sql),"update adsdb5.t_auth_user_name SET \
                 Fuid =  \'%s\' \
                 WHERE Fname=\'%s\'",
                 uid,username);
             
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
            err_msg("[%s:%d] 新增用户名信息失败 username[%s]",
                  __FILE__,__LINE__,username);
            //rollback_trans();
            return (-1);
        }

    }   

    snprintf(sql,sizeof(sql),"SELECT Fuid \
                FROM adsdb5.t_auth_user_mobile WHERE Fmobile=\'%s\'",mobile);
    iRet = adssql_query(sql,strlen(sql)); 
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
        err_msg("[%s:%d] 获取流水ID失败",
                __FILE__,__LINE__);
        //rollback_trans();
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T8");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
        err_msg("[%s:%d] 获取流水ID失败",
                __FILE__,__LINE__);
        //rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        //插入手机号对应表
        snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_user_mobile SET \
                 Fuid =  \'%s\', \
                 Fmobile =  \'%s\' ,\
                 Fcreate_time = NOW() ",
                 uid,mobile);
             
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            strcpy(g_hostio.pub_errmsg,"新增手机号信息失败");
            err_msg("[%s:%d] 新增手机号信息失败 mobile[%s]",
                  __FILE__,__LINE__,mobile);
            //rollback_trans();
            return (-1);
        }

    
    } 
    else
    {
        snprintf(sql,sizeof(sql),"update adsdb5.t_auth_user_mobile SET \
                 Fuid =  \'%s\' \
                 WHERE Fmobile=\'%s\'",
                 uid,mobile);
             
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
            err_msg("[%s:%d] 新增用户名信息失败 username[%s]",
                  __FILE__,__LINE__,username);
            //rollback_trans();
            return (-1);
        }
    
    }   

#if 0
    //更新流水费率和商户级别信息
    snprintf(sql,sizeof(sql),"update adsdb5.t_gypay_trans SET \
             Flevel = %d, \
             Fuid_1 =  \'%s\', \
             Fshort_name_1  =  \'%s\', \
             Fuid_2 =  \'%s\', \
             Fshort_name_2  =  \'%s\', \
             Fuid_3 =  \'%s\', \
             Fshort_name_3  =  \'%s\', \
             Fuid_4 =  \'%s\', \
             Fshort_name_4  =  \'%s\', \
             Fuid_5 =  \'%s\', \
             Fshort_name_5  =  \'%s\', \
             Fuid_6 =  \'%s\', \
             Fshort_name_6  =  \'%s\', \
             Frate_fee = %d,\
             Frate_1 = %d,\
             Frate_2 = %d,\
             Frate_3 = %d,\
             Frate_4 = %d,\
             Frate_5 = %d,\
             Frate_6 = %d,\
             Fmodify_time = NOW() \
             WHERE Fuid=\'%s\'",
             level,
             cmer[0].uid, cmer[0].short_name,cmer[1].uid, cmer[1].short_name,
             cmer[2].uid, cmer[2].short_name,cmer[3].uid, cmer[3].short_name,
             cmer[4].uid, cmer[4].short_name,cmer[5].uid, cmer[5].short_name,rate,
             rate_level[0],rate_level[1],rate_level[2],rate_level[3],rate_level[4],rate_level[5],
             uid);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
        strcpy(g_hostio.pub_errmsg,"更新流水失败");
        err_msg("[%s:%d] 更新流水失败 uid[%s]",
              __FILE__,__LINE__,uid);
        //rollback_trans();
        return (-1);
    }
#endif
   
    snprintf(sql,sizeof(sql),"update adsdb5.t_gypay_ty_cmer SET \
             Fstate= 3 \
             WHERE Fmobile=\'%s\'",mobile);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
        strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
        err_msg("[%s:%d] 新增用户名信息失败 uid[%s]",
              __FILE__,__LINE__,uid);
        rollback_trans();
        return (-1);
    }

    return 0;
    
}


short auth_ty_user_reg_all(int level)
{
    char days[10+1]  = {"\0"};
    char contact_phone[30+1] = {"\0"};
    char tmpbuf[128] = {"\0"};
    int  iRet;
    char trade_date[10] = {"\0"};
    char trade_date_mode[15] = {"\0"};
    
    int total_trans_num = 0;
    int trans_num = 0;
    int total_count_num = 0;

    int offset = 0;
    int limit = 25;
    int trans_index = 0; 
    char xml_path[1024] = {"\0"};
    char uid_pcid[128] = {"\0"};

    char super_uid[12]={"\0"};
    char mobile[20]={"\0"};
    char refer_mobile[20]={"\0"};

    char refer_uid[12]={"\0"};
    char old_uid[12]={"\0"};
    char uid[12]={"\0"};
    int rate = 0;
    int state =0;
    char name[32]={"\0"};

    if(level<2 ||level>5)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"级别不对");
        err_msg("[%s:%d] 级别不对",
                __FILE__,__LINE__);
        return (-1);
    }
    
    //获取已注册商户总数量
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fmobile) AS Ftotal_trans_num \
             FROM adsdb5.t_gypay_ty_cmer WHERE Flevel=%d ",level);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量失败");
        err_msg("[%s:%d] 获取商户总数量uid",
                __FILE__,__LINE__);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total_trans_num",tmpbuf,sizeof(tmpbuf));
        total_trans_num = atoi(tmpbuf);
        trans_num = total_trans_num;
    }

    limit = total_trans_num > limit ? limit : total_trans_num;
    /* 开启事务 */
    begin_trans(); 

    err_msg("[%s:%d] total_trans_num = %d limit = %d ",__FILE__,__LINE__,total_trans_num,limit);
    do    
    {
        //获取流水ID 每次最大获取25个
        //Fname    | Fmobile     | Fuid       | Fold_uid   | Fsuper_uid | Flevel_desc | Ftype | Flevel | Frate
        snprintf(sql,sizeof(sql),"SELECT Fuid,Fold_uid,Frefer_uid,Fname,Fmobile,Frefer_mobile,Flevel,Frate,Fstate \
            FROM adsdb5.t_gypay_ty_cmer WHERE Flevel=%d \
            ORDER BY Fmobile ASC LIMIT %d,%d",level,offset,limit);
        iRet = adssql_query(sql,strlen(sql)); 
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T3");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败]",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } 
        
        //根据trans ID循环
        for(trans_index = 1; trans_index <= limit; trans_index++)    
        {
            //Fname,Fmobile,Fuid,Fold_uid,Fsuper_uid,Flevel,Frate

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, uid, sizeof(uid));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/old_uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, old_uid, sizeof(old_uid));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/refer_uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, refer_uid, sizeof(refer_uid));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/name", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, name, sizeof(name));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/mobile", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, mobile, sizeof(mobile));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/refer_mobile", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, refer_mobile, sizeof(refer_mobile));
            
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/level", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            level = atoi(tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/rate", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            rate = atoi(tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/state", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            state = atoi(tmpbuf);

            if(state==3)
                continue;    
                
            err_msg("[%s:%d] %s %s %s %d %d ",__FILE__,__LINE__,name,mobile,refer_mobile,level,rate);
            iRet = auth_ty_reg(uid,old_uid,refer_uid,name,mobile,refer_mobile,level,rate);
            if (iRet==-1){
                rollback_trans();
                return (-1);
            }
            if (iRet==-2)
                continue;    
                    
            //todo 要考虑前后依赖关系
                        
            total_count_num++;
        }

        offset = offset + limit;
        total_trans_num = total_trans_num - limit;
        limit = total_trans_num > limit  ? limit : total_trans_num;    
    
    }while(limit > 0);

    err_msg("[%s:%d] 商户数量%d,共生成统计数%d",__FILE__,__LINE__,trans_num ,total_count_num);
    commit_trans();

    return total_count_num;
}


short auth_ty_update_new_cmer(char *uid)
{
    char tmpbuf[128] = {"\0"};
    int  iRet;
    char uid_rec[12] = {"\0"};

    struct ST_CMER_SHORTNAME {
        char uid[10+1];
        char short_name[20+1];
    };    
    struct ST_CMER_SHORTNAME cmer[6]={{"\0","\0"}};
    int rate_level[6] = {0};
    int refer_cmer_level =0;
    int level = 5;//新建商户都是从5级开始
    int rate = 490;
    char short_name[64]={"\0"};
    int i = 0;
    int user_type = 11;


    //推荐人信息表
    snprintf(sql,sizeof(sql),"SELECT Fuid_rec \
                FROM adsdb5.t_gypay_auth_recommend WHERE Fuid=\'%s\'",uid);
    iRet = adssql_query(sql,strlen(sql)); 
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取推荐人信息失败");
        err_msg("[%s:%d] 获取推荐人信息失败",
                __FILE__,__LINE__);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T1");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取推荐人信息失败");
        err_msg("[%s:%d] 获取推荐人信息失败",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取推荐人信息失败");
        err_msg("[%s:%d] LLLLLLLLLLLL没有获取到推荐人信息 uid[%s]",
                __FILE__,__LINE__,uid);
        return (-2); 
    } 
    else
    {
         adsxml_GetElement(g_xmlhandle,"/ret/root/T1/uid_rec",uid_rec,sizeof(uid_rec));
        err_msg("[%s:%d] 获取到推荐人信息 uid[%s] uid_rec[%s]",
                __FILE__,__LINE__,uid,uid_rec);        
    }
              
    //根据推荐人的信息，更新自己的级别，用户类型，费率和上下级关系
    //因费率是4.9,统一生成5级

    //根据UID查询推荐人的商户信息
    snprintf(sql,sizeof(sql),"SELECT Fcmer_level,Fuid_1,Fshort_name_1,Fuid_2,Fshort_name_2,Fuid_3,Fshort_name_3, \
        Fuid_4,Fshort_name_4,Fuid_5,Fshort_name_5,Fuid_6,Fshort_name_6 \
        FROM adsdb5.t_gypay_cmer_info WHERE Fuid = \'%s\' ",uid_rec);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询用户UID失败");
        err_msg("[%s:%d] 商户信息失败 uid_rec[%s]",
                __FILE__,__LINE__,uid_rec);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T4");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户信息失败");
        err_msg("[%s:%d] 获取商户信息失败  uid_rec[%s]",
                __FILE__,__LINE__,uid_rec);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"该用户信息不存在");
        err_msg("[%s:%d] LLLLLLLLLLLLLLLL商户信息不存在 uid_rec[%s]",
                __FILE__,__LINE__,uid_rec);
        return (-2);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/cmer_level",tmpbuf,sizeof(tmpbuf));
        refer_cmer_level = atoi(tmpbuf);
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_1",cmer[0].uid,sizeof(cmer[0].uid));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_1",cmer[0].short_name,sizeof(cmer[0].short_name));
    
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_2",cmer[1].uid,sizeof(cmer[1].uid));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_2",cmer[1].short_name,sizeof(cmer[1].short_name));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_3",cmer[2].uid,sizeof(cmer[2].uid));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_3",cmer[2].short_name,sizeof(cmer[2].short_name)); 
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_4",cmer[3].uid,sizeof(cmer[3].uid));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_4",cmer[3].short_name,sizeof(cmer[3].short_name));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_5",cmer[4].uid,sizeof(cmer[4].uid));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_5",cmer[4].short_name,sizeof(cmer[4].short_name));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_6",cmer[5].uid,sizeof(cmer[5].uid));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_6",cmer[5].short_name,sizeof(cmer[5].short_name)); 
    
        err_msg("[%s:%d] 查询到refer_cmer_level是%d,uid是%s",__FILE__,__LINE__,refer_cmer_level,uid_rec);
    }

    /*获取推荐人的费率*/
    snprintf(sql,sizeof(sql),"SELECT Frate_1,Frate_2,Frate_3,Frate_4,Frate_5,Frate_6 \
            FROM adsdb5.t_gypay_pay_mode WHERE Fuid = \'%s\' AND Fpm_id= %d AND Faging = %d",uid_rec,1,1);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
        err_msg("[%s:%d] 查询支付费率失败 uid_rec[%s]",
                __FILE__,__LINE__,uid_rec);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T5");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
        err_msg("[%s:%d] 查询支付费率失败  uid_rec[%s]",
                __FILE__,__LINE__,uid_rec);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
        err_msg("[%s:%d] 查询支付费率失败 uid_rec[%s]",
                __FILE__,__LINE__,uid_rec);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_1",tmpbuf,sizeof(tmpbuf));
        rate_level[0]= atoi(tmpbuf);  
        adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_2",tmpbuf,sizeof(tmpbuf));
        rate_level[1]= atoi(tmpbuf);  
        adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_3",tmpbuf,sizeof(tmpbuf));
        rate_level[2]= atoi(tmpbuf);  
        adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_4",tmpbuf,sizeof(tmpbuf));
        rate_level[3]= atoi(tmpbuf);  
        adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_5",tmpbuf,sizeof(tmpbuf));
        rate_level[4]= atoi(tmpbuf);  
        adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_6",tmpbuf,sizeof(tmpbuf));
        rate_level[5]= atoi(tmpbuf);          
        err_msg("[%s:%d] 查询到rate是%d,uid是%s",__FILE__,__LINE__,rate_level[0],uid_rec);
    }    

    snprintf(sql,sizeof(sql),"SELECT Fshort_name \
        FROM adsdb5.t_gypay_cmer_info WHERE Fuid = \'%s\' ",uid);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询用户UID失败");
        err_msg("[%s:%d] 商户信息失败 uid[%s]",
                __FILE__,__LINE__,uid);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T6");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户信息失败");
        err_msg("[%s:%d] 获取商户信息失败  uid[%s]",
                __FILE__,__LINE__,uid);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"该用户信息不存在");
        err_msg("[%s:%d] 商户信息不存在 uid[%s]",
                __FILE__,__LINE__,uid);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T6/short_name",short_name,sizeof(short_name));
    }

    
    strcpy(cmer[level-1].uid,uid);
    strcpy(cmer[level-1].short_name,short_name);
    //检查中间是否有空层
    for(i =0;i<level;i++)
    {
        if(strlen(cmer[i].uid)==0)            
            strcpy(cmer[i].uid,"-");
    }
    rate_level[level-1] = rate;

    /* 开启事务 */
    begin_trans();

    //更新
    snprintf(sql,sizeof(sql),"update adsdb5.t_auth_user SET \
         Fuser_type =  %d ,\
         Fmodify_time = NOW() \
         WHERE Fuid=\'%s\'",
         user_type,uid);        
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
        strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
        err_msg("[%s:%d] 新增用户名信息失败 uid[%s]",
              __FILE__,__LINE__,uid);
        rollback_trans();
        return (-1);
    }

    snprintf(sql,sizeof(sql),"update adsdb5.t_gypay_cmer_info SET \
         Fcmer_level = %d, \
         Fuid_1 =  \'%s\', \
         Fshort_name_1    =  \'%s\', \
         Fuid_2 =  \'%s\', \
         Fshort_name_2    =  \'%s\', \
         Fuid_3 =  \'%s\', \
         Fshort_name_3    =  \'%s\', \
         Fuid_4 =  \'%s\', \
         Fshort_name_4    =  \'%s\', \
         Fuid_5 =  \'%s\', \
         Fshort_name_5    =  \'%s\', \
         Fuid_6 =  \'%s\', \
         Fshort_name_6    =  \'%s\', \
         Fmodify_time = NOW() \
         WHERE Fuid=\'%s\'",
         level,
         cmer[0].uid, cmer[0].short_name,cmer[1].uid, cmer[1].short_name,
         cmer[2].uid, cmer[2].short_name,cmer[3].uid, cmer[3].short_name,
         cmer[4].uid, cmer[4].short_name,cmer[5].uid, cmer[5].short_name,
         uid);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
        strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
        err_msg("[%s:%d] 新增用户名信息失败 uid[%s]",
              __FILE__,__LINE__,uid);
        rollback_trans();
        return (-1);
    }
    
    snprintf(sql,sizeof(sql),"update adsdb5.t_gypay_pay_mode SET \
             Frate = %d,\
             Frate_1 = %d,\
             Frate_2 = %d,\
             Frate_3 = %d,\
             Frate_4 = %d,\
             Frate_5 = %d,\
             Frate_6 = %d,\
             Fmodify_time = NOW() \
             WHERE Fuid=\'%s\' AND Fpm_id=1 AND Faging=1",
             rate,rate_level[0],rate_level[1],rate_level[2],rate_level[3],rate_level[4],rate_level[5],
             uid);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
        strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
        err_msg("[%s:%d] 新增用户名信息失败 uid[%s]",
              __FILE__,__LINE__,uid);
        rollback_trans();
        return (-1);
    }

#if 0
    //更新流水费率和商户级别信息
    snprintf(sql,sizeof(sql),"update adsdb5.t_gypay_trans SET \
             Flevel = %d, \
             Fuid_1 =  \'%s\', \
             Fshort_name_1  =  \'%s\', \
             Fuid_2 =  \'%s\', \
             Fshort_name_2  =  \'%s\', \
             Fuid_3 =  \'%s\', \
             Fshort_name_3  =  \'%s\', \
             Fuid_4 =  \'%s\', \
             Fshort_name_4  =  \'%s\', \
             Fuid_5 =  \'%s\', \
             Fshort_name_5  =  \'%s\', \
             Fuid_6 =  \'%s\', \
             Fshort_name_6  =  \'%s\', \
             Frate_fee = %d,\
             Frate_1 = %d,\
             Frate_2 = %d,\
             Frate_3 = %d,\
             Frate_4 = %d,\
             Frate_5 = %d,\
             Frate_6 = %d,\
             Fmodify_time = NOW() \
             WHERE Fuid=\'%s\'",
             level,
             cmer[0].uid, cmer[0].short_name,cmer[1].uid, cmer[1].short_name,
             cmer[2].uid, cmer[2].short_name,cmer[3].uid, cmer[3].short_name,
             cmer[4].uid, cmer[4].short_name,cmer[5].uid, cmer[5].short_name,rate,
             rate_level[0],rate_level[1],rate_level[2],rate_level[3],rate_level[4],rate_level[5],
             uid);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
        strcpy(g_hostio.pub_errmsg,"更新流水失败");
        err_msg("[%s:%d] 更新流水失败 uid[%s]",
              __FILE__,__LINE__,uid);
        rollback_trans();
        return (-1);
    }
#endif

    commit_trans();
    return 0;
}

short auth_ty_update_new_cmer_all()
{
    char days[10+1]  = {"\0"};
    char contact_phone[30+1] = {"\0"};
    char tmpbuf[128] = {"\0"};
    int  iRet;
    char trade_date[10] = {"\0"};
    char trade_date_mode[15] = {"\0"};
    
    int total_trans_num = 0;
    int trans_num = 0;
    int total_count_num = 0;

    int offset = 0;
    int limit = 25;
    int trans_index = 0; 
    char xml_path[1024] = {"\0"};
    char uid_pcid[128] = {"\0"};

    char super_uid[12]={"\0"};
    char mobile[20]={"\0"};
    char refer_mobile[20]={"\0"};


    char old_uid[12]={"\0"};
    char uid[12]={"\0"};
    int level = 0;
    int rate = 0;
    char name[32]={"\0"};
    
    //获取已注册商户总数量
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fuid) AS Ftotal_trans_num \
       FROM adsdb5.t_gypay_cmer_info WHERE Fuid_1='9100000006' AND Fuid not in (select Fuid from adsdb5.t_gypay_ty_cmer)");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量失败");
        err_msg("[%s:%d] 获取商户总数量uid",
                __FILE__,__LINE__);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total_trans_num",tmpbuf,sizeof(tmpbuf));
        total_trans_num = atoi(tmpbuf);
        trans_num = total_trans_num;
    }

    limit = total_trans_num > limit ? limit : total_trans_num;
    /* 开启事务 */
    begin_trans(); 

    err_msg("[%s:%d] total_trans_num = %d limit = %d ",__FILE__,__LINE__,total_trans_num,limit);
    do    
    {
        //获取流水ID 每次最大获取25个
        snprintf(sql,sizeof(sql),"SELECT Fuid,Fcmer_level \
           FROM adsdb5.t_gypay_cmer_info WHERE Fuid_1='9100000006' AND Fuid not in (select Fuid from adsdb5.t_gypay_ty_cmer) \
           ORDER BY Fcreate_time ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql)); 
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T3");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败]",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } 
        
        //根据trans ID循环
        for(trans_index = 1; trans_index <= limit; trans_index++)    
        {
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, uid, sizeof(uid)); 
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/cmer_level", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf)); 
            level=atoi(tmpbuf);
            if(strcmp(uid,"9100000006") ==0 || strcmp(uid,"9200000062") == 0){              
                err_msg("[%s:%d] PPPPP商户UID=%s 不处理",__FILE__,__LINE__,uid);
                continue;
            }
            //获取推荐人uid
            iRet = auth_ty_update_new_cmer(uid);
            if (iRet==-1){
                rollback_trans();
                return (-1);
            }
            if (iRet==-2)
                continue;    
                        
            total_count_num++;
        }

        offset = offset + limit;
        total_trans_num = total_trans_num - limit;
        limit = total_trans_num > limit  ? limit : total_trans_num;    
    
    }while(limit > 0);

    err_msg("[%s:%d] 商户数量%d,共生成统计数%d",__FILE__,__LINE__,trans_num ,total_count_num);
    commit_trans();

    return total_count_num;
}



short auth_add_miss_cmer(char *uid)
{
    char tmpbuf[128] = {"\0"};
    int  iRet;
    char uid_rec[12] = {"\0"};

    struct ST_CMER_SHORTNAME {
        char uid[10+1];
        char short_name[20+1];
    };    
    struct ST_CMER_SHORTNAME cmer[6]={{"\0","\0"}};
    int rate_level[6] = {0};
    int refer_cmer_level =0;
    int level = 0;
    char short_name[64]={"\0"};
    int i = 0;
    int user_type = 11;
    char pm_no[15]={"\0"};
    int rate = 600;
    char mobile[20] = {"\0"};


    //获取手机号码
    snprintf(sql,sizeof(sql),"SELECT Fmobile \
                FROM adsdb5.t_auth_user WHERE Fuid=\'%s\'",uid);
    iRet = adssql_query(sql,strlen(sql)); 
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取推荐人信息失败");
        err_msg("[%s:%d] 获取推荐人信息失败",
                __FILE__,__LINE__);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T0");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取推荐人信息失败");
        err_msg("[%s:%d] 获取推荐人信息失败",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取推荐人信息失败");
        err_msg("[%s:%d] KKKKK没有获取到推荐人信息 uid[%s]",
                __FILE__,__LINE__,uid);
        return (-2); 
    } 
    else
    {
         adsxml_GetElement(g_xmlhandle,"/ret/root/T0/mobile",mobile,sizeof(mobile));
        err_msg("[%s:%d] 获取到推荐人信息 uid[%s] mobile[%s]",
                __FILE__,__LINE__,uid,mobile);        
    }


    //推荐人信息表
    snprintf(sql,sizeof(sql),"SELECT Fuid_rec \
                FROM adsdb5.t_gypay_auth_recommend WHERE Fuid=\'%s\'",uid);
    iRet = adssql_query(sql,strlen(sql)); 
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取推荐人信息失败");
        err_msg("[%s:%d] 获取推荐人信息失败",
                __FILE__,__LINE__);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T1");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取推荐人信息失败");
        err_msg("[%s:%d] 获取推荐人信息失败",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取推荐人信息失败");
        err_msg("[%s:%d] KKKKKKKKK没有获取到推荐人信息 uid[%s]",
                __FILE__,__LINE__,uid);
        return (-2); 
    } 
    else
    {
         adsxml_GetElement(g_xmlhandle,"/ret/root/T1/uid_rec",uid_rec,sizeof(uid_rec));
        err_msg("[%s:%d] 获取到推荐人信息 uid[%s] uid_rec[%s]",
                __FILE__,__LINE__,uid,uid_rec);        
    }
      

    //根据UID查询推荐人的商户信息
    snprintf(sql,sizeof(sql),"SELECT Fcmer_level,Fuid_1,Fshort_name_1,Fuid_2,Fshort_name_2,Fuid_3,Fshort_name_3, \
        Fuid_4,Fshort_name_4,Fuid_5,Fshort_name_5,Fuid_6,Fshort_name_6 \
        FROM adsdb5.t_gypay_cmer_info WHERE Fuid = \'%s\' ",uid_rec);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询用户UID失败");
        err_msg("[%s:%d] 商户信息失败 uid_rec[%s]",
                __FILE__,__LINE__,uid_rec);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T4");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户信息失败");
        err_msg("[%s:%d] 获取商户信息失败  uid_rec[%s]",
                __FILE__,__LINE__,uid_rec);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"该用户信息不存在");
        err_msg("[%s:%d] 商户信息不存在 uid_rec[%s]",
                __FILE__,__LINE__,uid_rec);
        return (-2);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/cmer_level",tmpbuf,sizeof(tmpbuf));
        refer_cmer_level = atoi(tmpbuf);
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_1",cmer[0].uid,sizeof(cmer[0].uid));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_1",cmer[0].short_name,sizeof(cmer[0].short_name));
    
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_2",cmer[1].uid,sizeof(cmer[1].uid));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_2",cmer[1].short_name,sizeof(cmer[1].short_name));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_3",cmer[2].uid,sizeof(cmer[2].uid));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_3",cmer[2].short_name,sizeof(cmer[2].short_name)); 
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_4",cmer[3].uid,sizeof(cmer[3].uid));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_4",cmer[3].short_name,sizeof(cmer[3].short_name));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_5",cmer[4].uid,sizeof(cmer[4].uid));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_5",cmer[4].short_name,sizeof(cmer[4].short_name));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/uid_6",cmer[5].uid,sizeof(cmer[5].uid));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/short_name_6",cmer[5].short_name,sizeof(cmer[5].short_name)); 
    
        err_msg("[%s:%d] 查询到refer_cmer_level是%d,uid是%s",__FILE__,__LINE__,refer_cmer_level,uid_rec);
    }

    /*获取推荐人的费率*/
    snprintf(sql,sizeof(sql),"SELECT Frate_1,Frate_2,Frate_3,Frate_4,Frate_5,Frate_6 \
            FROM adsdb5.t_gypay_pay_mode WHERE Fuid = \'%s\' AND Fpm_id= %d AND Faging = %d",uid_rec,1,1);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
        err_msg("[%s:%d] 查询支付费率失败 uid_rec[%s]",
                __FILE__,__LINE__,uid_rec);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T5");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
        err_msg("[%s:%d] 查询支付费率失败  uid_rec[%s]",
                __FILE__,__LINE__,uid_rec);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
        err_msg("[%s:%d] 查询支付费率失败 uid_rec[%s]",
                __FILE__,__LINE__,uid_rec);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_1",tmpbuf,sizeof(tmpbuf));
        rate_level[0]= atoi(tmpbuf);  
        adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_2",tmpbuf,sizeof(tmpbuf));
        rate_level[1]= atoi(tmpbuf);  
        adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_3",tmpbuf,sizeof(tmpbuf));
        rate_level[2]= atoi(tmpbuf);  
        adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_4",tmpbuf,sizeof(tmpbuf));
        rate_level[3]= atoi(tmpbuf);  
        adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_5",tmpbuf,sizeof(tmpbuf));
        rate_level[4]= atoi(tmpbuf);  
        adsxml_GetElement(g_xmlhandle,"/ret/root/T5/rate_6",tmpbuf,sizeof(tmpbuf));
        rate_level[5]= atoi(tmpbuf);          
        err_msg("[%s:%d] 查询到rate是%d,uid是%s",__FILE__,__LINE__,rate_level[0],uid_rec);
    }    

    level = refer_cmer_level + 1;
    strcpy(cmer[level-1].uid,uid);
    rate_level[level-1] = 600;

    /* 开启事务 */
    begin_trans();

    //插入支付方式表
    //todo暂时只支持一个支付方、时效的费率。以后支持多个再扩展
    snprintf(pm_no,sizeof(pm_no),"70%08d",ads_get_seq(13, 1));
    snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_gypay_pay_mode SET \
             Fpm_no = \'%s\', \
             Fuid =  \'%s\', \
             Fpm_id =  %d, \
             Faging = %d, \
             Frate = %d,\
             Frate_1 = %d,\
             Frate_2 = %d,\
             Frate_3 = %d,\
             Frate_4 = %d,\
             Frate_5 = %d,\
             Frate_6 = %d,\
             Fvalid = 1, \
             Fcreate_time = NOW()",
             pm_no,uid,1,1,rate,
             rate_level[0],rate_level[1],rate_level[2],rate_level[3],rate_level[4],rate_level[5]);
    
   iRet = adssql_query(sql,strlen(sql));
   if(iRet == -1)
   {
     strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
     strcpy(g_hostio.pub_errmsg,"新增商户支付方式失败");
     err_msg("[%s:%d] 新增商户支付方式失败 uid[%s]",
             __FILE__,__LINE__,uid);
     rollback_trans();
     return (-1);
   }

    //插入商户基本信息表
   snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_gypay_cmer_info SET \
            Fuid =  \'%s\', \
            Freg_type=1, \
            Fcmer_level = %d, \
            Fcontact_phone = \'%s\', \
            Fuid_1 =  \'%s\', \
            Fshort_name_1  =  \'%s\', \
            Fuid_2 =  \'%s\', \
            Fshort_name_2  =  \'%s\', \
            Fuid_3 =  \'%s\', \
            Fshort_name_3  =  \'%s\', \
            Fuid_4 =  \'%s\', \
            Fshort_name_4  =  \'%s\', \
            Fuid_5 =  \'%s\', \
            Fshort_name_5  =  \'%s\', \
            Fuid_6 =  \'%s\', \
            Fshort_name_6  =  \'%s\', \
            Fqrcode_total_num = 0, \
            Fqrcode_left_num = 0, \
            Fqrcode_reg_num = 0, \
            Fqrcode_make_num = 0, \
            Ffee_type = 1, \
            Fstate = 6, \
            Fcreate_time = NOW()",
            uid,level,mobile,
            cmer[0].uid, cmer[0].short_name,cmer[1].uid, cmer[1].short_name,
            cmer[2].uid, cmer[2].short_name,cmer[3].uid, cmer[3].short_name,
            cmer[4].uid, cmer[4].short_name,cmer[5].uid, cmer[5].short_name);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
        strcpy(g_hostio.pub_errmsg,"新增商户失败");
        err_msg("[%s:%d] 新增商户失败 uid[%s]",
                __FILE__,__LINE__,uid);
        rollback_trans();
        return (-1);
    }


    commit_trans();
    return 0;
}



short auth_add_miss_cmer_all()
{
    char days[10+1]  = {"\0"};
    char contact_phone[30+1] = {"\0"};
    char tmpbuf[128] = {"\0"};
    int  iRet;
    char trade_date[10] = {"\0"};
    char trade_date_mode[15] = {"\0"};
    
    int total_trans_num = 0;
    int trans_num = 0;
    int total_count_num = 0;

    int offset = 0;
    int limit = 25;
    int trans_index = 0; 
    char xml_path[1024] = {"\0"};
    char uid_pcid[128] = {"\0"};

    char super_uid[12]={"\0"};
    char mobile[20]={"\0"};
    char refer_mobile[20]={"\0"};


    char old_uid[12]={"\0"};
    char uid[12]={"\0"};
    int level = 0;
    int rate = 0;
    char name[32]={"\0"};
    
    //获取已注册商户总数量
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fuid) AS Ftotal_trans_num \
       FROM adsdb5.t_gypay_auth_recommend where Fuid not in (select Fuid FROM adsdb5.t_gypay_cmer_info) ORDER BY Fcreate_time");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量失败");
        err_msg("[%s:%d] 获取商户总数量uid",
                __FILE__,__LINE__);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total_trans_num",tmpbuf,sizeof(tmpbuf));
        total_trans_num = atoi(tmpbuf);
        trans_num = total_trans_num;
    }

    limit = total_trans_num > limit ? limit : total_trans_num;
    /* 开启事务 */
    begin_trans(); 

    err_msg("[%s:%d] total_trans_num = %d limit = %d ",__FILE__,__LINE__,total_trans_num,limit);
    do    
    {
        //获取流水ID 每次最大获取25个
        snprintf(sql,sizeof(sql),"SELECT Fuid \
           FROM adsdb5.t_gypay_auth_recommend where Fuid NOT IN (SELECT Fuid FROM adsdb5.t_gypay_cmer_info) \
           ORDER BY Fcreate_time ASC LIMIT %d,%d",0,limit);
        iRet = adssql_query(sql,strlen(sql)); 
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T3");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败]",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } 
        
        //根据trans ID循环
        for(trans_index = 1; trans_index <= limit; trans_index++)    
        {
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, uid, sizeof(uid));        
            //获取推荐人uid
            iRet = auth_add_miss_cmer(uid);
            if (iRet==-1){
                rollback_trans();
                return (-1);
            }
            if (iRet==-2)
                continue;    
                        
            total_count_num++;
        }

        offset = offset + limit;
        total_trans_num = total_trans_num - limit;
        limit = total_trans_num > limit  ? limit : total_trans_num;    
    
    }while(limit > 0);

    err_msg("[%s:%d] 商户数量%d,共生成统计数%d",__FILE__,__LINE__,trans_num ,total_count_num);
    commit_trans();

    return total_count_num;
}


void test_forCalcFeeSplit()
{
    int super_level  = 0;
    int remain_level = -1;
    long long calc_fee_split[6] = {0};
    int rate_level[6] = {300,350,400,0,600,0};
    int level = 5;
    long long fee_split[6] = {0};
    int amount = 10000;

    CommGypayCalcFeeSplit(rate_level,level,fee_split,amount);

    
    err_msg("[%s:%d] 分润结果 %d %d %d %d %d %d",__FILE__,__LINE__,fee_split[0],fee_split[1],
        fee_split[2],fee_split[3],fee_split[4],fee_split[5]);
}

void test_forCalcFeeSplit_1()
{
    int super_level  = 0;
    int remain_level = -1;
    long long calc_fee_split[6] = {0};
    int rate_level[6] = {300,350,0,0,0,600};
    int level = 6;
    long long fee_split[6] = {0};
    int amount = 10000;

    CommGypayCalcFeeSplit(rate_level,level,fee_split,amount);
    err_msg("[%s:%d] 分润结果 %d %d %d %d %d %d",__FILE__,__LINE__,fee_split[0],fee_split[1],
        fee_split[2],fee_split[3],fee_split[4],fee_split[5]);    
}

int get_pwd(char *uin)
{
    char uid[11] ={"\0"};
    char tmpbuf[128];
    char pwd_cgi[64+1] ={"\0"};
    char pwd_open[64+1] ={"\0"};
    char pwd_ads[64+1] ={"\0"};
    int  iRet;
    char pwd[128] ={"\0"};
    char mobile[128] ={"\0"};
    

    if(strstr(uin, "@"))   /*email 登陆*/
    {
        if(0 != CommAuthGetUidByEmail(uin,uid))
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
            strcpy(g_hostio.pub_errmsg,"用户名不存在，请重新输入");
            err_msg("[%s:%d] 用户名不存在，请重新输入 [%s]",__FILE__,__LINE__,uin);
            return (-1);
        }
    }
    else if(ads_isnum(uin)) /*手机号登陆*/
    {
        if(0 != CommAuthGetUidByMobile(uin,uid))
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
            strcpy(g_hostio.pub_errmsg,"用户名不存在，请重新输入");
            err_msg("[%s:%d] 用户名不存在，请重新输入 [%s]",__FILE__,__LINE__,uin);
            return (-1);
        }
    }
    else /*用户名登陆*/
    {
        if(0 != CommAuthGetUidByName(uin,uid))
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
            strcpy(g_hostio.pub_errmsg,"用户名不存在，请重新输入");
            err_msg("[%s:%d] 用户名不存在，请重新输入 [%s]",__FILE__,__LINE__,uin);
            return (-1);
        }
    }

    
    /* 开启事务 */
    begin_trans();

     snprintf(sql,sizeof(sql),"SELECT Fpwd,Fpwd_tran,Fname,Fmobile,Femail,Fcard_no," \
            "Fstate,Ftruename_status,Ftranspwd_status,Fmobile_status,Femail_status," \
            "Fcard_status,Flogin_status,Fanswer_status,Fuser_type," \
            "Flast_fail_num,Flast_fail_min,Flast_fail_time," \
            "Flast_fail_ip,Flast_ip,Flast_time,Floading_ip,Floading_time " \
            "FROM adsdb5.t_auth_user WHERE Fuid=\'%s\' FOR UPDATE",uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,uid);
        rollback_trans();
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,uid);
        rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
        err_msg("[%s:%d] 用户登录信息不存在 uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,uid);
        rollback_trans();
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/mobile",mobile,sizeof(mobile));
        adsxml_GetElement(g_xmlhandle,"/ret/root/pwd",pwd,sizeof(pwd));
        ads_des_idstr_see("D",10,pwd,strlen(pwd),pwd_open);
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/mobile",mobile);
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/pwd",pwd_open);
    }
    
    return 0;
}


short auth_update_bind_card(int level)
{
    char days[10+1]  = {"\0"};
    char contact_phone[30+1] = {"\0"};
    char uid[10+1]  = {"\0"};

    char tmpbuf[128];
    int  iRet;
    int op_type;
    char id_no[64+1] = {"\0"};
    char card_name[64+1] = {"\0"};
    
    int total_trans_num = 0;
    int trans_num = 0;
    int total_count_num = 0;

    int offset = 0;
    int limit = 25;
    int trans_index = 0; 
    char xml_path[1024] = {"\0"};

    
    //获取已注册商户总数量
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fuid) AS Ftotal_trans_num \
             FROM adsdb5.t_gypay_bind_card where Fuid !='8000000001'");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量失败");
        err_msg("[%s:%d] 获取商户总数量uid",
                __FILE__,__LINE__);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total_trans_num",tmpbuf,sizeof(tmpbuf));
        total_trans_num = atoi(tmpbuf);
        trans_num = total_trans_num;
    }

    limit = total_trans_num > limit ? limit : total_trans_num;
    /* 开启事务 */
    begin_trans(); 

    err_msg("[%s:%d] total_trans_num = %d limit = %d ",__FILE__,__LINE__,total_trans_num,limit);
    do    
    {
        //获取流水ID 每次最大获取25个
        snprintf(sql,sizeof(sql),"SELECT Fuid,Fid_card,Fmobile,Fcard_name \
            FROM adsdb5.t_gypay_bind_card where Fuid !='8000000001' ORDER BY Fuid ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql)); 
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T3");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败]",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } 
        
        //根据trans ID循环
        for(trans_index = 1; trans_index <= limit; trans_index++)    
        {
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, uid, sizeof(uid));
            
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/id_card", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, id_no, sizeof(id_no));    
            
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/card_name", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, card_name, sizeof(card_name));    
           
            snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_user_id SET \
                            Fuid      = \'%s\', \
                            Fid_no  = \'%s\', \
                            Fcreate_time = NOW() ",
                            uid,
                            id_no);            
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1){
                 strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
                 strcpy(g_hostio.pub_errmsg,"新增用户身份证信息失败");
                 err_msg("[%s:%d] 新增用户身份证信息失败", __FILE__,__LINE__);
                 //rollback_trans();
                 //return (-1);
            }

            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                Ftruename_status = %d, \
                Fcard_status = %d, \
                Fmodify_time = NOW() \
                WHERE Fuid = \'%s\'",
                REALNAME_FINISH,
                CARDTYPE_BAND,
                uid);

            iRet = adssql_query(sql,strlen(sql));    
            if(iRet == -1) {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                strcpy(g_hostio.pub_errmsg,"更新用户信息失败");
                err_msg("[%s:%d] 更新用户信息失败"
                    " uid=[%s] ",
                    __FILE__,__LINE__,uid);
                rollback_trans();
                return (-1);
            }    
            
            snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_real_name SET \
                    Fuid      = \'%s\', \
                    Freal_name  = \'%s\', \
                    Fid_type  = %d, \
                    Fid_no  = \'%s\', \
                    Fmodify_time = \'0000-00-00 00:00:00\', \
                    Fcreate_time  = NOW() ",
                    uid,
                    card_name,
                    1,
                    id_no);           
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1){
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
                strcpy(g_hostio.pub_errmsg,"新增用户实名信息失败");
                err_msg("[%s:%d] 新增用户实名信息失败", __FILE__,__LINE__);
                rollback_trans();
                return (-1);
            }
                        
            total_count_num++;
        }

        offset = offset + limit;
        total_trans_num = total_trans_num - limit;
        limit = total_trans_num > limit  ? limit : total_trans_num;    
    
    }while(limit > 0);

    err_msg("[%s:%d] 商户数量%d,共生成统计数%d",__FILE__,__LINE__,trans_num ,total_count_num);
    
    snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
            Fcard_status = %d, \
            Fmodify_time = NOW() \
            WHERE Fuid in (select Fuid from adsdb5.t_gypay_uid_account where Fstate=2)",CARDTYPE_WRONG); 
    iRet = adssql_query(sql,strlen(sql));    
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
        strcpy(g_hostio.pub_errmsg,"更新用户信息失败");
        err_msg("[%s:%d] 更新用户信息失败"
            " uid=[%s] ",
            __FILE__,__LINE__,uid);
        rollback_trans();
        return (-1);
    }   
   
    commit_trans();

    return total_count_num;
}

short auth_update_cmer_account(int level)
{
    char days[10+1]  = {"\0"};
    char contact_phone[30+1] = {"\0"};
    char uid[10+1]  = {"\0"};

    char tmpbuf[128];
    int  iRet;
    int op_type;
    char id_no[64+1] = {"\0"};
    char card_name[64+1] = {"\0"};
    
    int total_trans_num = 0;
    int trans_num = 0;
    int total_count_num = 0;

    int offset = 0;
    int limit = 25;
    int trans_index = 0; 
    char xml_path[1024] = {"\0"};

    
    //获取已注册商户总数量
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fuid) AS Ftotal_trans_num \
             FROM adsdb5.t_auth_user where Fuid>'9000000000'");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量失败");
        err_msg("[%s:%d] 获取商户总数量uid",
                __FILE__,__LINE__);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total_trans_num",tmpbuf,sizeof(tmpbuf));
        total_trans_num = atoi(tmpbuf);
        trans_num = total_trans_num;
    }

    limit = total_trans_num > limit ? limit : total_trans_num;
    /* 开启事务 */
    begin_trans(); 

    err_msg("[%s:%d] total_trans_num = %d limit = %d ",__FILE__,__LINE__,total_trans_num,limit);
    do    
    {
        //获取流水ID 每次最大获取25个
        snprintf(sql,sizeof(sql),"SELECT Fuid \
            FROM adsdb5.t_auth_user where Fuid>'9000000000' ORDER BY Fuid ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql)); 
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T3");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败]",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } 
        
        //根据trans ID循环
        for(trans_index = 1; trans_index <= limit; trans_index++)    
        {
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, uid, sizeof(uid));
            
            snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_gypay_user_account SET \
                            Fuid      = \'%s\', \
                            Fcreate_time = NOW() ",
                            uid);            
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1){
                 strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
                 strcpy(g_hostio.pub_errmsg,"新增用户身份证信息失败");
                 err_msg("[%s:%d] 新增用户身份证信息失败", __FILE__,__LINE__);
                 rollback_trans();
                 return (-1);
            }
            total_count_num++;
        }

        offset = offset + limit;
        total_trans_num = total_trans_num - limit;
        limit = total_trans_num > limit  ? limit : total_trans_num;    
    
    }while(limit > 0);

    err_msg("[%s:%d] 商户数量%d,共生成统计数%d",__FILE__,__LINE__,trans_num ,total_count_num);
 
     snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_gypay_user_account SET \
                     Fuid      = '8000000001', \
                     Fcreate_time = NOW() ",
                     uid);            
     iRet = adssql_query(sql,strlen(sql));
     if(iRet == -1){
          strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
          strcpy(g_hostio.pub_errmsg,"新增用户身份证信息失败");
          err_msg("[%s:%d] 新增用户身份证信息失败", __FILE__,__LINE__);
          rollback_trans();
          return (-1);
     }

   
    commit_trans();

    return total_count_num;
}



short auth_sync_bind_card(int level)
{
    char days[10+1]  = {"\0"};
    char contact_phone[30+1] = {"\0"};
    char uid[10+1]  = {"\0"};
    char card_no[30+1] = {"\0"};
    char card_name[30+1] = {"\0"};
    char bank_branch_name[30+1] = {"\0"};
    char bank_name[30+1] = {"\0"};
    char provice_name[30+1] = {"\0"};
    char city_name[30+1] = {"\0"};
    char create_time[30+1] = {"\0"};
    
    char tmpbuf[128];
    int  iRet;
    int op_type;
    
    int total_trans_num = 0;
    int trans_num = 0;
    int total_count_num = 0;

    int offset = 0;
    int limit = 25;
    int trans_index = 0; 
    char xml_path[1024] = {"\0"};

    
    //获取已注册商户总数量
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fuid) AS Ftotal_trans_num \
             FROM adsdb5.t_gypay_bind_card where Fuid>'9000000000'");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量失败");
        err_msg("[%s:%d] 获取商户总数量uid",
                __FILE__,__LINE__);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total_trans_num",tmpbuf,sizeof(tmpbuf));
        total_trans_num = atoi(tmpbuf);
        trans_num = total_trans_num;
    }

    limit = total_trans_num > limit ? limit : total_trans_num;
    /* 开启事务 */
    begin_trans(); 
    err_msg("[%s:%d] total_trans_num = %d limit = %d ",__FILE__,__LINE__,total_trans_num,limit);
    do    
    {
        //获取流水ID 每次最大获取25个
        snprintf(sql,sizeof(sql),"SELECT Fuid,Fcard_no,Fcard_name,Fbank_branch_name,Fbank_name,Fprovice_name,Fcity_name,Fcreate_time \
            FROM adsdb5.t_gypay_bind_card where Fuid>'9000000000' ORDER BY Fuid ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql)); 
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T3");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败]",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } 
        
        //根据trans ID循环
        for(trans_index = 1; trans_index <= limit; trans_index++)    
        {
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, uid, sizeof(uid));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/card_no", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, card_no, sizeof(card_no));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/card_name", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, card_name, sizeof(card_name));
            
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/bank_branch_name", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, bank_branch_name, sizeof(bank_branch_name));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/bank_name", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, bank_name, sizeof(bank_name));
            
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/provice_name", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, provice_name, sizeof(provice_name));
            
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/city_name", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, city_name, sizeof(city_name));
            
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/create_time", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, create_time, sizeof(create_time));

            
            snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_bind_card SET \
                Fuid      = \'%s\', \
                Fcard_type  = %d, \
                Fcard_no= \'%s\', \
                Fcard_name= \'%s\', \
                Fbank_branch_no= \'%s\', \
                Fbank_branch_name= \'%s\', \
                Fbank_no= \'%s\', \
                Fbank_name= \'%s\', \
                Fprovice_no= \'%s\', \
                Fprovice_name= \'%s\', \
                Fcity_no= \'%s\', \
                Fcity_name= \'%s\', \
                Fstate= 1, \
                Fmodify_time= \'0000-00-00 00:00:00\', \
                Fcreate_time  = \'%s\' ",
                uid,
                1,
                card_no,
                card_name,
                "01",
                bank_branch_name,
                "01",
                bank_name,
                "01",
                provice_name,
                "01",
                city_name,
                create_time
                );         
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1){
                 strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
                 strcpy(g_hostio.pub_errmsg,"新增用户身份证信息失败");
                 err_msg("[%s:%d] 新增用户身份证信息失败", __FILE__,__LINE__);
                 rollback_trans();
                 return (-1);
            }

            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                Fcard_no = \'%s\', \
                Fcard_status = %d, \
                Fmodify_time = NOW() \
                WHERE Fuid = \'%s\'",
                card_no,
                CARDTYPE_BAND,
                uid);
            iRet = adssql_query(sql,strlen(sql));    
            if(iRet == -1) {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                strcpy(g_hostio.pub_errmsg,"更新用户信息失败");
                err_msg("[%s:%d] 更新用户信息失败"
                    " uid=[%s] ",
                    __FILE__,__LINE__,uid);
                rollback_trans();
                return (-1);
            }    
                
            total_count_num++;
        }

        offset = offset + limit;
        total_trans_num = total_trans_num - limit;
        limit = total_trans_num > limit  ? limit : total_trans_num;    
    
    }while(limit > 0);

    err_msg("[%s:%d] 商户数量%d,共生成统计数%d",__FILE__,__LINE__,trans_num ,total_count_num);

   
    commit_trans();

    return total_count_num;
}


short auth_update_cmer_name(int level)
{
    char days[10+1]  = {"\0"};
    char contact_phone[30+1] = {"\0"};
    char uid[10+1]  = {"\0"};
    char short_name[20+1] = {"\0"};
    char name[40+1] = {"\0"};

    char tmpbuf[128];
    int  iRet;
    int op_type;
    char id_no[64+1] = {"\0"};
    char card_name[64+1] = {"\0"};
    
    int total_trans_num = 0;
    int trans_num = 0;
    int total_count_num = 0;

    int offset = 0;
    int limit = 25;
    int trans_index = 0; 
    char xml_path[1024] = {"\0"};

    
    //获取已注册商户总数量
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fuid) AS Ftotal_trans_num \
             FROM adsdb5.t_gypay_ty_cmer_temp");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量失败");
        err_msg("[%s:%d] 获取商户总数量uid",
                __FILE__,__LINE__);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total_trans_num",tmpbuf,sizeof(tmpbuf));
        total_trans_num = atoi(tmpbuf);
        trans_num = total_trans_num;
    }

    limit = total_trans_num > limit ? limit : total_trans_num;
    /* 开启事务 */
    begin_trans(); 

    err_msg("[%s:%d] total_trans_num = %d limit = %d ",__FILE__,__LINE__,total_trans_num,limit);
    do    
    {
        //获取流水ID 每次最大获取25个
        snprintf(sql,sizeof(sql),"SELECT Fuid,Fshort_name,Fname \
            FROM adsdb5.t_gypay_ty_cmer_temp ORDER BY Fuid ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql)); 
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T3");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败]",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } 
        
        //根据trans ID循环
        for(trans_index = 1; trans_index <= limit; trans_index++)    
        {
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, uid, sizeof(uid));
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/short_name", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, short_name, sizeof(short_name));
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T3|%d/name", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, name, sizeof(name));
         
            snprintf(sql,sizeof(sql),"update adsdb5.t_gypay_cmer_info SET \
                            Fshort_name      = \'%s\', \
                            Fname      = \'%s\', \
                            Fmodify_time = NOW() where Fuid=\'%s\'",
                            short_name,name,uid);            
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1){
                 strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
                 strcpy(g_hostio.pub_errmsg,"新增用户身份证信息失败");
                 err_msg("[%s:%d] 新增用户身份证信息失败", __FILE__,__LINE__);
                 rollback_trans();
                 return (-1);
            }
            total_count_num++;
        }

        offset = offset + limit;
        total_trans_num = total_trans_num - limit;
        limit = total_trans_num > limit  ? limit : total_trans_num;    
    
    }while(limit > 0);

    err_msg("[%s:%d] 商户数量%d,共生成统计数%d",__FILE__,__LINE__,trans_num ,total_count_num);

   
    commit_trans();

    return total_count_num;
}


short auth_update_pay_mode(int level)
{
    char days[10+1]  = {"\0"};
    char contact_phone[30+1] = {"\0"};
    char uid[10+1]  = {"\0"};
    char short_name[20+1] = {"\0"};
    char name[40+1] = {"\0"};

    char tmpbuf[128];
    int  iRet;
    int op_type;
    char id_no[64+1] = {"\0"};
    char card_name[64+1] = {"\0"};
    
    int total_trans_num = 0;
    int trans_num = 0;
    int total_count_num = 0;

    int offset = 0;
    int limit = 25;
    int trans_index = 0; 
    char xml_path[1024] = {"\0"};
    int rate[6]={0};
    int irate=0;
    char pm_no[12]= {"\0"};

    
    //获取已注册商户总数量
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fpm_no) AS Ftotal_trans_num \
             FROM adsdb5.t_gypay_pay_mode where Fpm_id=1");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量失败");
        err_msg("[%s:%d] 获取商户总数量uid",
                __FILE__,__LINE__);
        return (-1);
    }
    
    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取商户总数量");
        err_msg("[%s:%d] 获取商户总数量",
                __FILE__,__LINE__);
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total_trans_num",tmpbuf,sizeof(tmpbuf));
        total_trans_num = atoi(tmpbuf);
        trans_num = total_trans_num;
    }

    limit = total_trans_num > limit ? limit : total_trans_num;
    /* 开启事务 */
    begin_trans(); 

    err_msg("[%s:%d] total_trans_num = %d limit = %d ",__FILE__,__LINE__,total_trans_num,limit);
    do    
    {
        //获取流水ID 每次最大获取25个
        snprintf(sql,sizeof(sql),"SELECT Fuid,Frate,Frate_1,Frate_2,Frate_3,Frate_4,Frate_5,Frate_6 \
            FROM adsdb5.t_gypay_pay_mode where Fpm_id=1 ORDER BY Fuid ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql)); 
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/root/T1");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取流水ID失败");
            err_msg("[%s:%d] 获取流水ID失败]",
                    __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        } 
        
        //根据trans ID循环
        for(trans_index = 1; trans_index <= limit; trans_index++)    
        {
            memset(rate,0,sizeof(rate));
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/uid", trans_index);
            adsxml_GetElement(g_xmlhandle, xml_path, uid, sizeof(uid));
            
            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate", trans_index);            
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            irate= atoi(tmpbuf);   

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate_1", trans_index);            
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            rate[0]= atoi(tmpbuf); 

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate_2", trans_index);            
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            rate[1]= atoi(tmpbuf); 

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate_3", trans_index);            
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            rate[2]= atoi(tmpbuf);             

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate_4", trans_index);            
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            rate[3]= atoi(tmpbuf); 

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate_5", trans_index);            
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            rate[4]= atoi(tmpbuf); 

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate_6", trans_index);            
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            rate[5]= atoi(tmpbuf);       

            //获推荐人的费率
            snprintf(sql,sizeof(sql),"SELECT Frate\
                    FROM adsdb5.t_gypay_pay_mode WHERE Fuid = \'%s\' AND Fpm_id= 4 AND Faging = 1", \
                    uid);
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
                err_msg("[%s:%d] 查询支付费率失败 uid[%s]",
                        __FILE__,__LINE__,uid);
                return (-1);
            }
            
            strcpy(tmpbuf,"/ret/root/T2");
            iRet = adssql_fetch_resultxml_delF(tmpbuf);
            if (iRet == -1) {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
                err_msg("[%s:%d] 查询支付费率失败  uid[%s]",
                        __FILE__,__LINE__,uid);
                return (-1);
            } else if (iRet == 0) {            
                 snprintf(pm_no,sizeof(pm_no),"70%08d",ads_get_seq(13, 1));
                 snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_gypay_pay_mode SET \
                          Fpm_no = \'%s\', \
                          Fuid =  \'%s\', \
                          Fpm_id = 4, \
                          Faging = 1, \
                          Frate = %d,\
                          Frate_1 = %d,\
                          Frate_2 = %d,\
                          Frate_3 = %d,\
                          Frate_4 = %d,\
                          Frate_5 = %d,\
                          Frate_6 = %d,\
                          Fvalid = 1, \
                          Fcreate_time = NOW()",
                          pm_no,uid,irate,rate[0],rate[1],rate[2],rate[3],rate[4],rate[5]);
                 iRet = adssql_query(sql,strlen(sql));
                 if(iRet == -1)
                 {
                   strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
                   strcpy(g_hostio.pub_errmsg,"新增商户支付方式失败");
                   err_msg("[%s:%d] 新增商户支付方式失败 uid[%s]",
                           __FILE__,__LINE__,uid);
                   rollback_trans();
                   return (-1);
                 }
            } 
            else
            {
                err_msg("[%s:%d] YYYYYYYYY已存在  uid[%s]",__FILE__,__LINE__,uid);
            }

            total_count_num++;
        }

        offset = offset + limit;
        total_trans_num = total_trans_num - limit;
        limit = total_trans_num > limit  ? limit : total_trans_num;    
    
    }while(limit > 0);

    err_msg("[%s:%d] 商户数量%d,共生成统计数%d",__FILE__,__LINE__,trans_num ,total_count_num);

   
    commit_trans();

    return total_count_num;
}



//毫米金融状态设置接口
//位数1：注册状态 2：预留 3：微信验卡 4：微信同步费率 5：支付宝验卡 6：支付宝同步费率 7：银联验卡 8：银联同步费率
//result 0 初始状态 1 失败 2 成功
//返回值 成功 0 失败 -1
int commSetHmState(char *in_state, int type, int result,char *out_state)
{
    //err_msg("IN [%s:%d] in_state[%s]  out_state[%s]",__FILE__,__LINE__,in_state,out_state);

    char res = 48;
    char state[33]= {"\0"};

    if(type <1 ||type >32)    
    {
        return -1;
    }
    
    if(result<0 ||result >2)    
    {
        return -1;
    }

    if(strlen(in_state)!=32)
    {
        return -1;
    }  
    strncpy(state,in_state,32);

    if(result==1)
        res= '1';
    else if (result==2)
        res= '2';
    else   
        res= '0';

    state[type-1] =res;

    strncpy(out_state,state,32);
    //err_msg("[%s:%d] OUT in_state[%s]  out_state[%s]",__FILE__,__LINE__,in_state,out_state);

    return 0;
}

void test_state()
{
    char in_state[33]="00000000000000000000000000000000"; 
    char out_state[33]={"\0"};
    commSetHmState(in_state,1,1,out_state);

    commSetHmState(out_state,2,2,in_state);

    commSetHmState(in_state,3,2,out_state);

    commSetHmState(out_state,7,1,in_state);

    commSetHmState(in_state,5,2,out_state);

}

void test_3_des()
{
    char outstr[1024]={"\0"};
    
    char deststr[1024]={"\0"};
    char deststr_base64[1024]={"\0"};
    char outstr_base64[1024]={"\0"};

    
    char key[48];
    char srcbuf[512]; 
    memset(srcbuf,0x00,sizeof(srcbuf));
    strcpy(srcbuf,"123456789123456789123456789123456789123456789123456789");

    
    //设置3DES密钥
    memset(key,0x00,sizeof(key));
    strcpy(key,"E28BA5E3");

    ads_des_string("E",(unsigned char*)key,srcbuf,strlen(srcbuf),deststr);    
    err_msg("[%s:%d] 加密前[%s]len=%d  加密后[%s]",__FILE__,__LINE__,srcbuf,strlen(srcbuf),deststr);


    ads_base64_enc(deststr,strlen(deststr),deststr_base64,sizeof(deststr_base64));
    err_msg("[%s:%d] base64加密前[%s]len=%d  加密后[%s]",__FILE__,__LINE__,deststr,strlen(deststr),deststr_base64);


    ads_base64_dec(deststr_base64,strlen(deststr_base64),outstr_base64,sizeof(outstr_base64));
    err_msg("[%s:%d] 11base64解密[%s]len=%d  加密后[%s]",__FILE__,__LINE__,deststr_base64,strlen(deststr_base64),outstr_base64);


    ads_des_string("D",(unsigned char*)key,outstr_base64,strlen(outstr_base64),outstr);    
    err_msg("[%s:%d] 解密前[%s]len=%d  解密后[%s]",__FILE__,__LINE__,outstr_base64,strlen(outstr_base64),outstr);

}


/*-----------------------------------------------------------------------
* Function Name: auth_ty_add_cmer_all_level 
*      Desc: 第192号-二维码注册商户
*      Auth: liaobin
*      Date: 2016-10-12
*-----------------------------------------------------------------------*/
short auth_ty_add_cmer_all_level()
{
    char tmpbuf[128] = {"\0"};
    int mod = 0;
    int i=2;
    int level =0;
    char value[128] = {"\0"};
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/mod",tmpbuf,sizeof(tmpbuf));
    mod = atoi(tmpbuf);
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/level",tmpbuf,sizeof(tmpbuf));
    level = atoi(tmpbuf);
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/value",value,sizeof(value));
    int ret = 0;

    if(mod == 1 )
    {   
        get_pwd(value); //获取秘钥 2016-11-29
    }
    if(mod == 2 )
    {   
        auth_update_pay_mode(1); //更新支付方式
    }
    if(mod == 3 )
    {   
        //test_state(); //更新支付方式
        test_3_des();
    }

    return ret;
}



#if 0
short gypay_third_add_cmer_bak()
{
    char tmpbuf[128];
    int  iRet;
    int  iFdecide;

    char invitation_code[20]= {"\0"};
    char uid[20]={"\0"};
    char upper_uid[12]={"\0"};
    char uid_null[12]="-";
    char uid_rec[20]={"\0"};
    char new_uid[20]= {"\0"};
    int  cmer_level = 0; 
    int  new_cmer_level = 0; 
    char name[30]= {"\0"};
    char short_name[32]= {"\0"};
    char upper_short_name[32]= {"\0"};
    char reg_address[100]= {"\0"};
    char address[100] = {"\0"};
    char business_license[50] = {"\0"};
    char username[32+1]={"\0"};

    char pm_no[12]= {"\0"};
    int  pm_id = 1;
    int  aging = 1;
    int  rate;
    int  init_level;
    int  i;

    char contact_name[30+1] = {"\0"};
    char contact_phone[30+1] = {"\0"};
    char contact_mail[30+1] = {"\0"};

    int  card_type = 0;     
    char bank_name[40+1] = {"\0"};
    char province_name[20+1] = {"\0"};
    char city_name[20+1] = {"\0"};    
    char card_no[32+1] = {"\0"};
    char card_name[32+1] = {"\0"};
    char id_card[32+1] = {"\0"};
    char mobile[20+1] = {"\0"};
    char memo[100+1]= {"\0"};
    char pwd[32+1] = {"\0"};
    char mobile_rec[14] = {"\0"};
    
    struct ST_CMER_SHORTNAME cmer[6]={{"\0","\0"}};
    int rate_level[6] = {0};
    int rec_rate_level[6] = {0};
    int user_type = 1;
    
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/invitation_code",invitation_code,sizeof(invitation_code));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/name",name,sizeof(name));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/short_name",short_name,sizeof(short_name));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/reg_address",reg_address,sizeof(reg_address));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/address",address,sizeof(address));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/business_license",business_license,sizeof(business_license));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/contact_name",contact_name,sizeof(contact_name));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/contact_phone",contact_phone,sizeof(contact_phone));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/contact_mail",contact_mail,sizeof(contact_mail));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/card_type",tmpbuf,sizeof(tmpbuf));
    card_type = atoi(tmpbuf);
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/bank_name",bank_name,sizeof(bank_name));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/province_name",province_name,sizeof(province_name));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/city_name",city_name,sizeof(city_name));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/card_no",card_no,sizeof(card_no));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/card_name",card_name,sizeof(card_name));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/id_card",id_card,sizeof(id_card));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/card_mobile",mobile,sizeof(mobile));    
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/memo",memo,sizeof(memo));    

    
    /*元素判断*/
    if (strlen(invitation_code) == 0 )
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_NO_UID);
        strcpy(g_hostio.pub_errmsg,"请输入邀请码");
        err_msg("[%s:%d] 邀请码为空",__FILE__,__LINE__);
        return (-1);
    }  
    
    if (strlen(name) == 0 || strlen(short_name) == 0||strlen(contact_phone) == 0 || strlen(contact_phone)!=11
        ||strlen(contact_name) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_NO_PARAM_VALUE);
        strcpy(g_hostio.pub_errmsg,"商户信息缺少");
        err_msg("[%s:%d] 商户信息缺少",__FILE__,__LINE__);
        return (-1);
    }

    if (strlen(bank_name) == 0 || strlen(province_name) == 0 
    || strlen(card_no) == 0 || strlen(card_name) == 0|| strlen(mobile) ==0
    || strlen(id_card) == 0 || strlen(city_name) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_NO_PARAM_VALUE);
        strcpy(g_hostio.pub_errmsg,"商户绑卡信息缺少");
        err_msg("[%s:%d] 商户绑卡信息缺少bank_name[%s] province_name[%s] card_no[%s] \
           card_name[%s] mobile[%s] id_card[%s] city_name[%s]",
           __FILE__,__LINE__,bank_name,province_name,card_no,card_name,mobile,id_card,city_name);
        return (-1);
    }

    if(0==CommAuthGetUidByMobile(contact_phone,uid))
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_UIN_EXIST);
        strcpy(g_hostio.pub_errmsg,"该手机号已被注册");
        err_msg("[%s:%d] 该手机号已注册 [%s]",__FILE__,__LINE__,contact_phone);
        return (-1);
    }
    //获取默认用户名
    if(-1==CommGypayGetInitUsername(contact_phone,username))
    {
        err_msg("[%s:%d] 获取初始密码错误 [%s]",__FILE__,__LINE__,contact_phone);
        return (-1);
    }  
    
    //获取默认密码
    if(-1==CommGypayGetInitPwd(contact_phone,pwd))
    {
        err_msg("[%s:%d] 获取初始密码错误 [%s]",__FILE__,__LINE__,contact_phone);
        return (-1);
    }  

    if(-1==CommGypayGetRecUid(invitation_code, uid_rec, mobile_rec, &iFdecide))
    {
        err_msg("[%s:%d] 获取推荐人uid错误 [%s]",__FILE__,__LINE__,invitation_code);
        return (-1);
    }
    err_msg("[%s:%d] 推荐人uid_rec[%s]  iFdecide[%d]",__FILE__,__LINE__,uid_rec,iFdecide);
   
    if(-1==CommGypayGetCmerLevelInfo(uid_rec,&cmer_level,(struct ST_CMER_SHORTNAME *)&cmer))
    {
        err_msg("[%s:%d] 获取推荐人等级信息错误 [%s]",__FILE__,__LINE__,uid_rec);
        return (-1);
    }
    err_msg("[%s:%d] 推荐人等级[%d] uid_1[%s]",__FILE__,__LINE__,cmer_level,cmer[0].uid);
    
    if(0 != CommGypayGetInitRate(cmer[0].uid,pm_id,aging,&init_level,&rate))
    {
        err_msg("[%s:%d] 获取初始费率失败 [%s]",__FILE__,__LINE__,cmer[0].uid);
        return (-1);
    }
    new_cmer_level = init_level;
    err_msg("[%s:%d] 获取到的二级费率 [%d] init_level[%d]",__FILE__,__LINE__,rate,init_level);

    if(0 != CommGypayGetCmerRate(uid_rec,pm_id,aging,(int *)&rec_rate_level))
    {
        err_msg("[%s:%d] 获取推荐人费率失败 [%s]",__FILE__,__LINE__,uid_rec);
        return (-1);
    }
    err_msg("[%s:%d] 获取到的推荐人费率[%d] ",__FILE__,__LINE__,rec_rate_level[cmer_level-1]);

    //获取其他各级费率
    for(i=0;i<cmer_level;i++)
        rate_level[i]=rec_rate_level[i];
    
    rate_level[init_level-1]=rate;

    
    //若推荐人与新用户户不是直接的上下级关系，则他们之间的其他级别费率设为0
    //比如推荐人为3级，新用户是5级，则将4级的费率置为0
    for(i=cmer_level+1;i<init_level;i++)
        rate_level[i-1]=0;
    
    //若推荐人与新用户户不是直接的上下级关系，则将他们之间的级别的uid设为"-",简称设为空
    for(i=cmer_level;i<init_level-1;i++)
    {
        memset(cmer[i].uid,0x00,sizeof(cmer[i].uid));
        strcpy(cmer[i].uid, uid_null);
        memset(cmer[i].short_name,0x00,sizeof(cmer[i].short_name));
    }    
    
    //若新用户与推荐人是平级关系，则将新商户放到推荐人的上级之下
    for(i=init_level;i<6;i++)
    {
        memset(cmer[i].uid,0x00,sizeof(cmer[i].uid));
        memset(cmer[i].short_name,0x00,sizeof(cmer[i].short_name));
    }
    
    //获取上级的uid和简称
    if(0 != CommGypayGetUpperUid(cmer,init_level,upper_uid,upper_short_name))
    {
        err_msg("[%s:%d] 获取上级UID和简称失败 init_level[%d]",__FILE__,__LINE__,init_level);
        return (-1);
    }  
    err_msg("[%s:%d] 获取上级UID[%s]  上级简称[%s]",__FILE__,__LINE__,upper_uid,upper_short_name);
  
    //生成新的UID
    if(0 != CommGypayMakeNewUid(new_cmer_level,new_uid))
    {
        err_msg("[%s:%d] 生成新的UID失败 [%d]",__FILE__,__LINE__,new_cmer_level);
        return (-1);
    }    
    memset(cmer[init_level-1].uid,0x00,sizeof(cmer[init_level-1].uid));
    memset(cmer[init_level-1].short_name,0x00,sizeof(cmer[init_level-1].short_name));
    strcpy(cmer[init_level-1].uid, new_uid);
    strcpy(cmer[init_level-1].short_name, short_name);
    user_type = CommGypayGetUsertype(new_cmer_level); 
    
    /* 开启事务 */
    begin_trans();

    //插入商户基本信息表
    snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_gypay_cmer_info SET \
             Fuid =  \'%s\', \
             Fshort_name=  \'%s\', \
             Fcmer_level = %d, \
             Fname=  \'%s\', \
             Freg_address  = \'%s\',\
             Faddress = \'%s\',\
             Fcontact_name  = \'%s\', \
             Fcontact_phone = \'%s\', \
             Fcontac_tmail = \'%s\', \
             Fbusiness_license = \'%s\', \
             Fupper_uid = \'%s\', \
             Fupper_short_name = \'%s\', \
             Fuid_1 =  \'%s\', \
             Fshort_name_1  =  \'%s\', \
             Fuid_2 =  \'%s\', \
             Fshort_name_2  =  \'%s\', \
             Fuid_3 =  \'%s\', \
             Fshort_name_3  =  \'%s\', \
             Fuid_4 =  \'%s\', \
             Fshort_name_4  =  \'%s\', \
             Fuid_5 =  \'%s\', \
             Fshort_name_5  =  \'%s\', \
             Fuid_6 =  \'%s\', \
             Fshort_name_6  =  \'%s\', \
             Fmemo =  \'%s\', \
             Fstate = 1, \
             Fcreate_time = NOW()",
             new_uid,short_name,new_cmer_level,name,reg_address,
             address,contact_name,contact_phone,contact_mail,business_license,
             upper_uid,upper_short_name,
             cmer[0].uid, cmer[0].short_name,cmer[1].uid, cmer[1].short_name,
             cmer[2].uid, cmer[2].short_name,cmer[3].uid, cmer[3].short_name,
             cmer[4].uid, cmer[4].short_name,cmer[5].uid, cmer[5].short_name,
             memo);

     iRet = adssql_query(sql,strlen(sql));
     if(iRet == -1)
     {
         strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_ADD);
         strcpy(g_hostio.pub_errmsg,"新增商户失败");
         err_msg("[%s:%d] 新增商户失败 new_uid[%s]",
                 __FILE__,__LINE__,new_uid);
         rollback_trans();
         return (-1);
     }

     //插入支付方式表
     //todo暂时只支持一个支付方、时效的费率。以后支持多个再扩展
     snprintf(pm_no,sizeof(pm_no),"70%08d",ads_get_seq(13, 1));
     snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_gypay_pay_mode SET \
              Fpm_no = \'%s\', \
              Fuid =  \'%s\', \
              Fpm_id =  %d, \
              Faging = %d, \
              Frate = %d,\
              Frate_1 = %d,\
              Frate_2 = %d,\
              Frate_3 = %d,\
              Frate_4 = %d,\
              Frate_5 = %d,\
              Frate_6 = %d,\
              Fvalid = 1, \
              Fcreate_time = NOW()",
              pm_no,new_uid,pm_id,aging,rate,
              rate_level[0],rate_level[1],rate_level[2],
              rate_level[3],rate_level[4],rate_level[5]);
     
      iRet = adssql_query(sql,strlen(sql));
      if(iRet == -1)
      {
          strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_ADD);
          strcpy(g_hostio.pub_errmsg,"新增商户支付方式失败");
          err_msg("[%s:%d] 新增商户支付方式失败 new_uid[%s]",
                  __FILE__,__LINE__,new_uid);
          rollback_trans();
          return (-1);
      }

    //插入用户推荐表
    snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_gypay_auth_recommend  SET \
            Fuid = \'%s\', \
            Fuid_rec = \'%s\', \
            Fmobile_rec= \'%s\', \
            Fdecide = %d , \
            Fstate = 2, \
            Fcreate_time  = NOW(), \
            Factual_time=\'0000-00-00 00:00:00\'",
            new_uid,
            uid_rec,
            mobile_rec,
            iFdecide);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) 
    {
          strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
          strcpy(g_hostio.pub_errmsg,"新增用户推荐信息失败");
          err_msg("[%s:%d] 新增用户推荐信息失败  new_uid=[%s]", __FILE__,__LINE__,new_uid);
          rollback_trans();
          return (-1);
    }    

     //插入绑卡信息表
    snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_gypay_bind_card SET \
             Fuid =  \'%s\', \
             Fcard_type =  %d, \
             Fbank_name =  \'%s\', \
             Fcard_no =  \'%s\', \
             Fcard_name =  \'%s\', \
             Fid_card =  \'%s\', \
             Fmobile =  \'%s\', \
             Fprovice_name =  \'%s\', \
             Fcity_name =  \'%s\', \
             Fcreate_time = NOW()",
             new_uid,card_type,bank_name,card_no,card_name,
             id_card,mobile,province_name,city_name);
     
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_ADD);
        strcpy(g_hostio.pub_errmsg,"新增商户绑卡信息失败");
        err_msg("[%s:%d] 新增商户绑卡信息失败 new_uid[%s]",
              __FILE__,__LINE__,new_uid);
        rollback_trans();
        return (-1);
    }

     //插入用户登录信息表
    snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_user SET \
             Fuid =  \'%s\', \
             Fpwd =  \'%s\', \
             Fname =  \'%s\', \
             Fmobile =  \'%s\', \
             Fuser_type =  %d , \
             Fstate = 1,\
             Flast_fail_num = 0, \
             Flast_fail_min = 0, \
             Flast_fail_time = \'0000-00-00 00:00:00\', \
             Flast_fail_ip = \'000.000.000.000\', \
             Flast_ip  = \'000.000.000.000\', \
             Flast_time    = \'0000-00-00 00:00:00\',  \
             Floading_ip   = \'1.1.1.1\', \
             Floading_time = \'0000-00-00 00:00:00\',  \
             Fcreate_time = NOW()",
             new_uid,pwd,username,contact_phone,user_type);
     
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_ADD);
        strcpy(g_hostio.pub_errmsg,"新增商户登录信息失败");
        err_msg("[%s:%d] 新增商户登录信息失败 new_uid[%s]",
              __FILE__,__LINE__,new_uid);
        rollback_trans();
        return (-1);
    }

    
    //插入用户名对应表
    snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_user_name SET \
             Fuid =  \'%s\', \
             Fname =  \'%s\', \
             Fcreate_time = NOW() ",
             new_uid,username);
         
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_ADD);
        strcpy(g_hostio.pub_errmsg,"新增用户名信息失败");
        err_msg("[%s:%d] 新增用户名信息失败 username[%s]",
              __FILE__,__LINE__,username);
        rollback_trans();
        return (-1);
    }

    //插入手机号对应表
    snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_user_mobile SET \
             Fuid =  \'%s\', \
             Fmobile =  \'%s\', \
             Fcreate_time = NOW() ",
             new_uid,contact_phone);
         
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_ADD);
        strcpy(g_hostio.pub_errmsg,"新增手机号信息失败");
        err_msg("[%s:%d] 新增手机号信息失败 contact_phone[%s]",
              __FILE__,__LINE__,contact_phone);
        rollback_trans();
        return (-1);
    }
    
    adsxml_SetElement(g_xmlhandle,"/outbuf/root/new_uid",new_uid);
    adsxml_SetElement(g_xmlhandle,"/outbuf/root/short_name",short_name);
    adsxml_SetElement(g_xmlhandle,"/outbuf/root/memo",memo);
    adsxml_SetElement(g_xmlhandle,"/outbuf/root/account",contact_phone);
    commit_trans();
    return 0;

}




#endif


