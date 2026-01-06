#include "ads_head.h"
#include "fn_auth.h"
#include "fn_all.h"
#include "err_auth.h"
#include "comm_adsm.h"
#include "adsenc.h"

//101-199号函数
/*-----------------------------------------------------------------------
 * Function Name: auth_check_user_exist
 *      Desc: 第101号-查询用户是否已注册
 *      Auth: JiaYeHui
 *      Date: 2015-04-06
 *-----------------------------------------------------------------------*/
short auth_check_user_exist()
{
    char uin[64+1];
    char uid[10+1];
    char countbuf[8];

    memset(uin,0x00,sizeof(uin));
    memset(uid,0x00,sizeof(uid));
    memset(sql,0x00,sizeof(sql));
    memset(countbuf,0x00,sizeof(countbuf));
    strcpy(countbuf,"0");

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/uin",uin,sizeof(uin));

    if ( strlen(uin) == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
        strcpy(g_hostio.pub_errmsg,"用户登录名为空");
        err_msg("[%s:%d] 用户登录名不允许为空",__FILE__,__LINE__);
        return (-1);
    }    


    if(strstr(uin, "@"))   /*email 登陆*/
    {
        if(0==CommAuthGetUidByEmail(uin,uid))
        {
            /*
               strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
               strcpy(g_hostio.pub_errmsg,"该邮箱名已注册");
               err_msg("[%s:%d] 该邮箱名已注册 [%s]",__FILE__,__LINE__,uin);
               return (-1);
               */
            strcpy(countbuf,"1");
            err_msg("[%s:%d] 该邮箱名已注册 [%s]",__FILE__,__LINE__,uin);
        }    
    }
    else if(ads_isnum(uin)) /*手机号登陆*/
    {
        if(0==CommAuthGetUidByMobile(uin,uid))
        {
            /*
               strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
               strcpy(g_hostio.pub_errmsg,"该手机号已注册");
               err_msg("[%s:%d] 该手机号已注册 [%s]",__FILE__,__LINE__,uin);
               return (-1);
               */
            strcpy(countbuf,"1");
            err_msg("[%s:%d] 该手机号已注册 [%s]",__FILE__,__LINE__,uin);
        }    
    }
    else /*用户名登陆*/
    {
        if(0==CommAuthGetUidByName(uin,uid))
        {
            /*
               strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
               strcpy(g_hostio.pub_errmsg,"该用户名已注册");
               err_msg("[%s:%d] 该用户名已注册 [%s]",__FILE__,__LINE__,uin);
               return (-1);
               */
            strcpy(countbuf,"1");
            err_msg("[%s:%d] 该用户名已注册 [%s]",__FILE__,__LINE__,uin);
        }    
        else if(0==memcmp(uin,"cdh_",4))
        {
            strcpy(countbuf,"1");
            err_msg("[%s:%d] 该用户名已注册 [%s]",__FILE__,__LINE__,uin); /*cdh_开头的，系统留用*/
            strcpy(uid,"8888888888");
        }    
    }
    adsxml_SetElement(g_xmlhandle,"/outbuf/root/ret_num",countbuf);
    adsxml_SetElement(g_xmlhandle,"/outbuf/root/uid",uid);

    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: auth_send_phone_vericode
 *      Desc: 第102号-发送手机验证码
 *      Auth: Jerry
 *      Date: 2015-04-07
 *-----------------------------------------------------------------------*/
short auth_send_phone_vericode()
{
    char tmpbuf[128];
    int  iOpType;
    int  iOpId;
    int  iOpStat;
    int  iRet;
    int  iSecs;
    int  iDays;
    char sCurrentTime[24+1];
    char sLocateTime[24+1];
    char sTmpTime[24+1];
    char sVericode[6+1];
    char sMobile[20+1];
    char sBeginDays[8+1];
    char sEndDays[8+1];
    struct ST_AUTH_USER_VERICODE stUserVericode;
    struct ST_AUTH_USER stUser;

    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(sCurrentTime,0x00,sizeof(sCurrentTime));
    memset(sLocateTime,0x00,sizeof(sLocateTime));
    memset(sTmpTime,0x00,sizeof(sTmpTime));
    memset(sBeginDays,0x00,sizeof(sBeginDays));
    memset(sEndDays,0x00,sizeof(sEndDays));
    memset(sVericode,0x00,sizeof(sVericode));
    memset(sMobile,0x00,sizeof(sMobile));
    memset(&stUserVericode,0x00,sizeof(stUserVericode));
    memset(&stUser,0x00,sizeof(stUser));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/mobile",sMobile,sizeof(sMobile));    
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/name",stUser.name,sizeof(stUser.name));    
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/op_type",tmpbuf,sizeof(tmpbuf));
    iOpType = atoi(tmpbuf);    
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/op_id",tmpbuf,sizeof(tmpbuf));
    iOpId = atoi(tmpbuf);    
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/op_stat",tmpbuf,sizeof(tmpbuf));
    iOpStat = atoi(tmpbuf);    
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/loading_ip",stUser.loading_ip,sizeof(stUser.loading_ip));    

	ads_get_locate_time(sLocateTime);

    if(iOpStat == 1 && strlen(sMobile) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_MOBILE);
        strcpy(g_hostio.pub_errmsg,"请输入手机号");
        err_msg("[%s:%d] 请输入手机号",__FILE__,__LINE__);
        return (-1);
    }
    if(iOpStat == 2 && strlen(stUser.name) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入用户名");
        err_msg("[%s:%d] 请输入用户名",__FILE__,__LINE__);
        return (-1);
    }
    if(iOpId != 0 && iOpId != 1 && iOpId != 2 && iOpId != 3){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_ERR_ELEM);
        strcpy(g_hostio.pub_errmsg,"使用状态不符合");
        err_msg("[%s:%d] 使用状态不符合",__FILE__,__LINE__);
        return (-1);
    }
    if(iOpType !=1 && iOpType != 2){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_ERR_ELEM);
        strcpy(g_hostio.pub_errmsg,"使用类型不符合");
        err_msg("[%s:%d] 使用类型不符合",__FILE__,__LINE__);
        return (-1);
    }
	
	if(iOpStat==2){
        if(0!=CommAuthGetUidByName(stUser.name,stUser.uid))
		{
				strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
				strcpy(g_hostio.pub_errmsg,"该用户名未注册");
				err_msg("[%s:%d] 该用户名未注册 [%s]",__FILE__,__LINE__,stUser.name);
				return (-1);
		}

		snprintf(sql,sizeof(sql),"SELECT Fmobile " \
						"FROM adsdb5.t_auth_user WHERE Fuid=\'%s\'",stUser.uid);

		iRet = adssql_query(sql,strlen(sql));
		if(iRet == -1) {
				strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
				strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
				err_msg("[%s:%d] 查询用户登录信息失败 uin[%s] uid[%s]",
								__FILE__,__LINE__,stUser.name,stUser.uid);
				rollback_trans();
				return (-1);
		}

		strcpy(tmpbuf,"/ret/root/T1");
		iRet = adssql_fetch_resultxml_delF(tmpbuf);
		if (iRet == -1) {
				strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
				strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
				err_msg("[%s:%d] 查询用户登录信息失败 uin[%s] uid[%s]",
								__FILE__,__LINE__,stUser.name,stUser.uid);
				rollback_trans();
				return (-1);
		} else if (iRet == 0) {
				strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
				strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
				err_msg("[%s:%d] 用户登录信息不存在 uin[%s] uid[%s]",
								__FILE__,__LINE__,stUser.name,stUser.uid);
				rollback_trans();
				return (-1);
		} else {
				adsxml_GetElement(g_xmlhandle,"/ret/root/T1/mobile",stUser.mobile,sizeof(stUser.mobile));
				if(strlen(stUser.mobile) == 0){
						strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_MOBILE);
						strcpy(g_hostio.pub_errmsg,"请绑定手机号，获取验证码");
						err_msg("[%s:%d] 请绑定手机号，获取验证码 uin[%s] uid[%s]",
										__FILE__,__LINE__,stUser.name,stUser.uid);
						rollback_trans();
						return (-1);
				}
		}	
	}
	if(iOpStat == 1){
		memcpy(stUserVericode.mobile,sMobile,sizeof(stUserVericode.mobile));
	}else{
		memcpy(stUserVericode.mobile,stUser.mobile,sizeof(stUserVericode.mobile));
	}
	
	begin_trans();

	snprintf(sql,sizeof(sql),"SELECT Fuid,Fverify_code,Fstate,Flast_fail_num, " \
					"Flast_fail_min,Flast_fail_time,Flast_time " \
					"FROM adsdb5.t_auth_user_vericode " \
					"WHERE Fmobile = \'%s\' FOR UPDATE",stUserVericode.mobile);

	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1) 
	{
			strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
			strcpy(g_hostio.pub_errmsg,"查询手机验证码失败");
			err_msg("[%s:%d] 查询手机验证码失败",__FILE__,__LINE__);
			rollback_trans();
			return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if(iRet == -1){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询手机验证码失败");
        err_msg("[%s:%d] 查询手机验证码失败",__FILE__,__LINE__);
        rollback_trans();
        return (-1);
    }

    if(iRet == 0)
    {//记录不存在，新增
        /*生成验证码*/
        ads_get_verifycode(tmpbuf);
        memcpy(sVericode,tmpbuf,sizeof(sVericode) - 1);

		err_msg("[%s:%d] 发送验证码[%6.6s]",__FILE__,__LINE__,sVericode);
        iRet = ads_send_sms(iOpId,stUserVericode.mobile,sVericode);
        if(iRet != 0){
            stUserVericode.last_fail_num = 1;
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SEND_VERICODE);
            strcpy(g_hostio.pub_errmsg,"发送验证码失败，请稍后重试");
            err_msg("[%s:%d] 发送验证码失败，请稍后重试",__FILE__,__LINE__);
            //    rollback_trans();
            //    return (-1);
        }
        else{
            stUserVericode.last_fail_num = 0;
        }

        stUserVericode.state = VERICODE_UNUSED;
        snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_user_vericode SET \
                Fuid     = ' ', \
                Fmobile     = \'%s\', \
                Ftotal      = 1, \
                Fverify_code    = \'%s\', \
                Fstate      = %d, \
                Flast_fail_num = %d, \
                Flast_fail_min = 0, \
                Flast_fail_time = \'0000-00-00 00:00:00\', \
                Flast_time    = \'%s\', \
                Fmodify_time  = NOW() ",
                stUserVericode.mobile,
                sVericode,
                stUserVericode.state,
                stUserVericode.last_fail_num,
				sLocateTime);

        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1){
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            strcpy(g_hostio.pub_errmsg,"新增手机验证码失败");
            err_msg("[%s:%d] 新增手机验证码失败", __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }
    }
    else //记录存在，判断失败次数
    {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/verify_code",stUserVericode.verify_code,
                sizeof(stUserVericode.verify_code));

        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/state",tmpbuf , sizeof(tmpbuf));    
        stUserVericode.state = atoi(tmpbuf);

        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total",tmpbuf , sizeof(tmpbuf));    
        stUserVericode.total = atoi(tmpbuf);
        //stUserVericode.total++;

        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_fail_num",tmpbuf, sizeof(tmpbuf));    
        stUserVericode.last_fail_num = atoi(tmpbuf);
        stUserVericode.last_fail_num++;

        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_fail_min",tmpbuf, sizeof(tmpbuf));    
        stUserVericode.last_fail_min = atoi(tmpbuf);

        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_time",tmpbuf,sizeof(tmpbuf));
        ads_translate_date(tmpbuf,sTmpTime);
        ads_get_current_time(sCurrentTime);

        /*1 如果验证码已使用或已过期，更新验证码,状态为已发送 */
        if(stUserVericode.state == VERICODE_USED || 
                stUserVericode.state == VERICODE_EXPIRE)
        {
            /*生成验证码*/
            ads_get_verifycode(tmpbuf);
            memcpy(sVericode,tmpbuf,sizeof(sVericode) - 1);

			err_msg("[%s:%d] 发送验证码[%6.6s]",__FILE__,__LINE__,sVericode);
            iRet = ads_send_sms(iOpId,stUserVericode.mobile,sVericode);
            if(iRet != 0){
                stUserVericode.last_fail_num = 1;
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SEND_VERICODE);
                strcpy(g_hostio.pub_errmsg,"发送验证码失败，请稍后重试");
                err_msg("[%s:%d] 发送验证码失败，请稍后重试",__FILE__,__LINE__);
                //    rollback_trans();
                //    return (-1);
            }else{
                stUserVericode.last_fail_num = 0;
            }

            stUserVericode.state = VERICODE_UNUSED;
            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user_vericode SET \
                    Ftotal      = 1, \
                    Fverify_code    = \'%s\', \
                    Fstate      = %d, \
                    Flast_fail_num = %d, \
                    Flast_fail_min = 0, \
                    Flast_fail_time = \'0000-00-00 00:00:00\', \
                    Flast_time    = \'%s\', \
                    Fmodify_time  = NOW() \
                    WHERE Fmobile = \'%s\' ",
                    sVericode,
                    stUserVericode.state,
                    stUserVericode.last_fail_num,
					sLocateTime,
                    stUserVericode.mobile
                );
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1){
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                strcpy(g_hostio.pub_errmsg,"更新手机验证码失败");
                err_msg("[%s:%d] 更新手机验证码失败", __FILE__,__LINE__);
                rollback_trans();
                return (-1);
            }
        }
		else
		{
				iSecs = ads_diff_sec(sTmpTime,sCurrentTime);
				snprintf(sBeginDays,sizeof(sBeginDays) - 1,"%08s",sTmpTime);
				snprintf(sEndDays,sizeof(sEndDays) - 1,"%08s",sCurrentTime);
				iDays = ads_diff_day(sBeginDays,sEndDays);
				err_msg("iDays = [%d]", iDays);

				/*2 如果验证码已发送，但不在同一天使用，则重新生成验证码发送 */
				if(iDays > 0)
				{
						/*生成验证码*/
						ads_get_verifycode(tmpbuf);
						memcpy(sVericode,tmpbuf,sizeof(sVericode) - 1);

						err_msg("[%s:%d] 发送验证码[%6.6s]",__FILE__,__LINE__,sVericode);
						iRet = ads_send_sms(iOpId,stUserVericode.mobile,sVericode);
						if(iRet != 0){
								stUserVericode.last_fail_num = 1;
								strcpy(g_hostio.pub_errcode,ERR_AUTH_SEND_VERICODE);
								strcpy(g_hostio.pub_errmsg,"发送验证码失败，请稍后重试");
								err_msg("[%s:%d] 发送验证码失败，请稍后重试",__FILE__,__LINE__);
								//    rollback_trans();
								//    return (-1);
						}else{
								stUserVericode.total++;
								stUserVericode.last_fail_num = 0;
						}

						stUserVericode.state = VERICODE_UNUSED;
						snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user_vericode SET \
										Ftotal      = 1, \
										Fverify_code    = \'%s\', \
										Fstate      = %d, \
										Flast_fail_num = %d, \
										Flast_fail_min = 0, \
										Flast_fail_time = \'0000-00-00 00:00:00\', \
										Flast_time    = \'%s\', \
										Fmodify_time  = NOW() \
										WHERE Fmobile = \'%s\' ",
										sVericode,
										stUserVericode.state,
										stUserVericode.last_fail_num,
										sLocateTime,
										stUserVericode.mobile
								);
						iRet = adssql_query(sql,strlen(sql));
						if(iRet == -1){
								strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
								strcpy(g_hostio.pub_errmsg,"更新手机验证码失败");
								err_msg("[%s:%d] 更新手机验证码失败", __FILE__,__LINE__);
								rollback_trans();
								return (-1);
						}    
						commit_trans();
						return 0;
				} 

				/*3 如果验证码已发送，同一天内，检查输入验证码错误次数 */            
				if(stUserVericode.last_fail_num >= MAX_VERICODE_NUM) /*超过10次，每次等待1个小时*/
				{
						/* add by wuzhihao for ip chenk 20150911 begin */

						snprintf(sql,sizeof(sql),"SELECT Floading_ip " \
                        			"FROM adsdb5.t_auth_ip WHERE Floading_ip=\'%s\'",stUser.loading_ip);

        				iRet = adssql_query(sql,strlen(sql));
        				if(iRet == -1) {
                				strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                				strcpy(g_hostio.pub_errmsg,"查询用户IP信息失败");
                				err_msg("[%s:%d] 查询用户IP信息失败 ip=[%s]",
                                	__FILE__,__LINE__,stUser.loading_ip);
                				rollback_trans();
                				return (-1);
        				}

        				strcpy(tmpbuf,"/ret/root");
        				iRet = adssql_fetch_resultxml_delF(tmpbuf);
        				if (iRet == -1) {
                				strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                				strcpy(g_hostio.pub_errmsg,"获取用户IP信息失败");
                				err_msg("[%s:%d] 获取用户IP信息失败 ip=[%s]",
                                	__FILE__,__LINE__,stUser.loading_ip);
                				rollback_trans();
                				return (-1);
        				} else if (iRet == 0) {

								snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_ip SET \
                    				Floading_ip = \'%s\', \
                    				Fcreate_time = NOW() ",
                    				stUser.loading_ip);

    							iRet = adssql_query(sql,strlen(sql));
    							if(iRet == -1) {
            							strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            							strcpy(g_hostio.pub_errmsg,"新增用户IP信息失败");
            							err_msg("[%s:%d] 新增用户IP信息失败 ip=[%s] uid[%s]",
                            			__FILE__,__LINE__,stUser.loading_ip,stUser.uid);
            							rollback_trans();
            							return (-1);
    							}  
        				}

						/* add by wuzhihao for ip chenk 20150911 end */

						/* 次数超过10次，检查系统时间与上次验证失败时间的分钟数 */
						if(iSecs <= 3600)
						{
								stUserVericode.last_fail_min = 3600 - iSecs;
								err_msg("stUserVericode.last_fail_min = [%d]",
												stUserVericode.last_fail_min);

								strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_NUM);
								strcpy(g_hostio.pub_errmsg,"此手机发送验证码已经达到上限,"
												"请在1小时后重试");
								err_msg("[%s:%d] 输入验证码次数过多,手机号 =[%s], "
												"错误次数=[%d]",
												__FILE__,__LINE__,
												stUserVericode.mobile,
												stUserVericode.last_fail_num);
						} 
						else
						{
								err_msg("[%s:%d] 发送验证码[%6.6s]",__FILE__,__LINE__,stUserVericode.verify_code);
								iRet = ads_send_sms(iOpId,stUserVericode.mobile,stUserVericode.verify_code);
								if(iRet != 0){
										strcpy(g_hostio.pub_errcode,ERR_AUTH_SEND_VERICODE);
										strcpy(g_hostio.pub_errmsg,"发送验证码失败，请稍后重试");
										err_msg("[%s:%d] 发送验证码失败，请稍后重试",__FILE__,__LINE__);
								}
								stUserVericode.total++;
						}
				}    
				else if(stUserVericode.last_fail_num >= MAX_VERICODE_NUM / 3)  /*超过3次，每次等待5分钟*/
				{ 
						if(iSecs <= 300)
						{
								stUserVericode.last_fail_min = 300 - iSecs;
								err_msg("stUserVericode.last_fail_min = [%d]",
												stUserVericode.last_fail_min);
								strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_VALUE);
								strcpy(g_hostio.pub_errmsg,"此手机发送验证码错误，请等待5分钟");
								err_msg("[%s:%d] 输入验证码次数频繁,手机号 =[%s], "
												"错误次数=[%d]",
												__FILE__,__LINE__,
												stUserVericode.mobile,
												stUserVericode.last_fail_num);
						}  
						else
						{		
								err_msg("[%s:%d] 发送验证码[%6.6s]",__FILE__,__LINE__,stUserVericode.verify_code);
								iRet = ads_send_sms(iOpId,stUserVericode.mobile,stUserVericode.verify_code);
								if(iRet != 0){
										strcpy(g_hostio.pub_errcode,ERR_AUTH_SEND_VERICODE);
										strcpy(g_hostio.pub_errmsg,"发送验证码失败，请稍后重试");
										err_msg("[%s:%d] 发送验证码失败，请稍后重试",__FILE__,__LINE__);
								}
								stUserVericode.total++;
						}
				} 
				else {  /*前3次，每次等待1分钟*/
						if(iSecs <= 60){
								err_msg("Secs = %d",iSecs);
								stUserVericode.last_fail_min = 60 - iSecs ;
								err_msg("[%s:%d] stUserVericode.last_fail_min = [%d]",
												__FILE__,__LINE__,stUserVericode.last_fail_min);
								strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_VALUE);
								strcpy(g_hostio.pub_errmsg,"此手机发送验证码错误,请1分钟后重试");
								err_msg("[%s:%d] 输入验证码错误,手机号 =[%s], "
												"错误次数=[%d]",
												__FILE__,__LINE__,
												stUserVericode.mobile,
												stUserVericode.last_fail_num);
						}
						else
						{
								err_msg("[%s:%d] 发送验证码[%6.6s]",__FILE__,__LINE__,stUserVericode.verify_code);
								iRet = ads_send_sms(iOpId,stUserVericode.mobile,stUserVericode.verify_code);
								if(iRet != 0){
										strcpy(g_hostio.pub_errcode,ERR_AUTH_SEND_VERICODE);
										strcpy(g_hostio.pub_errmsg,"发送验证码失败，请稍后重试");
										err_msg("[%s:%d] 发送验证码失败，请稍后重试",__FILE__,__LINE__);
								}
								stUserVericode.total++;
						}
				}   
				adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_time",
								stUserVericode.last_fail_time,
								sizeof(stUserVericode.last_fail_time));

				snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user_vericode SET \
								Ftotal      = %d, \
								Flast_fail_num = %d, \
								Flast_fail_min = %d, \
								Flast_fail_time = \'%s\', \
								Flast_time    = \'%s\', \
								Fmodify_time  = NOW() \
								WHERE Fmobile = \'%s\' ",
								stUserVericode.total,
								stUserVericode.last_fail_num,
								stUserVericode.last_fail_min,
								stUserVericode.last_fail_time,
								sLocateTime,
								stUserVericode.mobile
						);
				iRet = adssql_query(sql,strlen(sql));
				if(iRet == -1){
						strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
						strcpy(g_hostio.pub_errmsg,"更新手机验证码失败");
						err_msg("[%s:%d] 更新手机验证码失败", __FILE__,__LINE__);
						rollback_trans();
						return (-1);
				}
				commit_trans();
				return 0;
		}
	}
	commit_trans();
	return (0);
}

/*-----------------------------------------------------------------------
 * Function Name: auth_create_user_info
 *      Desc: 第103号-用户注册
 *      Auth: Jerry
 *      Date: 2015-04-08
 *-----------------------------------------------------------------------*/
short auth_create_user_info()
{
	char uid[10+1];
	char tmpbuf[64];
	char pwd_cgi[64+1];
	char repwd_cgi[64+1];
	char pwd_open[64+1];
	char pwd_ads[64+1];
	char sVericode[6+1];
	char sMobileRec[20+1];
	char factory_id[20+1];
	char factory_name[128+1];
	int iRet;
	int iSecs;
	int iDays;
	int nUser_type;
	int CreateUserType;
	char sTmpTime[24+1];
	char sCurrentTime[24+1];
	char sLocateTime[24+1];
	char sBeginDays[8+1];
	char sEndDays[8+1];
	char days[8+1];//推广日期
	char lose_date[8+1];//失效日期
	long total_caidahu = 0;
	struct ST_AUTH_USER stUser;

	memset(uid,0x00,sizeof(uid));
	memset(tmpbuf,0x00,sizeof(tmpbuf));
	memset(repwd_cgi,0x00,sizeof(repwd_cgi));
	memset(pwd_cgi,0x00,sizeof(pwd_cgi));
	memset(pwd_open,0x00,sizeof(pwd_open));;
	memset(pwd_ads,0x00,sizeof(pwd_ads));;
	memset(sVericode,0x00,sizeof(sVericode));
	memset(factory_id,0x00,sizeof(factory_id));
	memset(sTmpTime,0x00,sizeof(sTmpTime));
	memset(sCurrentTime,0x00,sizeof(sCurrentTime));
	memset(sLocateTime,0x00,sizeof(sLocateTime));
	memset(sBeginDays,0x00,sizeof(sBeginDays));
	memset(sEndDays,0x00,sizeof(sEndDays));
	memset(days,0x00,sizeof(days));
	memset(lose_date,0x00,sizeof(lose_date));
	memset(factory_name,0x00,sizeof(factory_name));
	memset(&stUser,0x00,sizeof(struct ST_AUTH_USER));

	ads_get_locate_time(sLocateTime);
	ads_getdate(days);
	ads_div_day(days,30,lose_date);

	adsxml_GetElement(g_xmlhandle,"/inbuf/root/pwd",pwd_cgi,sizeof(pwd_cgi));
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/pwd_repeat",repwd_cgi,sizeof(repwd_cgi));
	if (strlen(pwd_cgi) == 0 || strlen(repwd_cgi) == 0)
	{
			strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
			strcpy(g_hostio.pub_errmsg,"请输入密码");
			err_msg("[%s:%d] 用户密码为空",__FILE__,__LINE__);
			return (-1);
	}
	else if(strcmp(pwd_cgi,repwd_cgi) != 0) 
	{
			strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
			strcpy(g_hostio.pub_errmsg,"两次输入密码不一致");
			err_msg("[%s:%d] 两次输入密码不一致",__FILE__,__LINE__);
			return (-1);
	}

	ads_des_idstr_see("D",0,pwd_cgi,strlen(pwd_cgi),pwd_open);
	ads_des_idstr_see("E",10,pwd_open,strlen(pwd_open),pwd_ads);
	strcpy(stUser.pwd,pwd_ads);

	adsxml_GetElement(g_xmlhandle,"/inbuf/root/name", stUser.name,sizeof(stUser.name));

	adsxml_GetElement(g_xmlhandle,"/inbuf/root/user_type",tmpbuf,sizeof(tmpbuf));
	nUser_type = atoi(tmpbuf);
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/factory_id", factory_id,sizeof(factory_id));
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/usertype",tmpbuf,sizeof(tmpbuf));
	CreateUserType = atoi(tmpbuf);

	/*元素判断*/
	if (strlen(stUser.name) == 0)
	{
			strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
			strcpy(g_hostio.pub_errmsg,"请输入用户名");
			err_msg("[%s:%d] 用户名为空",__FILE__,__LINE__);
			return (-1);
	}
	if (strlen(factory_id) == 0 && nUser_type == 3)
	{
			strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
			strcpy(g_hostio.pub_errmsg,"所属工厂factory_id");
			err_msg("[%s:%d] factory_id为空",__FILE__,__LINE__);
			return (-1);
	}

	if(nUser_type == 2)//创建管理员用户，factory_id可以为空
	{
		if(0 != CommGetFactoryCentorId(factory_id))
		{
			strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
			strcpy(g_hostio.pub_errmsg,"获取管理中心的factory_id失败");
			err_msg("[%s:%d] 获取管理中心的factory_id失败",__FILE__,__LINE__);
			return (-1);
		}
	}
	if(0 != CommGetFactoryById(factory_id,factory_name))
	{
			strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
			strcpy(g_hostio.pub_errmsg,"获取工厂名称失败");
			err_msg("[%s:%d] 获取工厂名称失败 factory_id[%s]",__FILE__,__LINE__,factory_id);
			return (-1);
	}
		err_msg("[%s:%d] 获取工厂名称 factory_name[%s]",__FILE__,__LINE__,factory_name);

	if(0==CommAuthGetUidByName(stUser.name,uid))
	{
			strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
			strcpy(g_hostio.pub_errmsg,"该用户名已被注册");
			err_msg("[%s:%d] 该用户名已注册 [%s]",__FILE__,__LINE__,stUser.name);
			return (-1);
	}
	//查询所属工厂ID
	if(0 != CommAuthFactory(factory_id))
	{
		strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
		strcpy(g_hostio.pub_errmsg,"所属工厂查询不到");
		err_msg("[%s:%d] 所属工厂查询不到 [%s]",__FILE__,__LINE__,factory_id);
		return (-1);
	}
	
	/*生成uid*/
	snprintf(stUser.uid,sizeof(stUser.uid),"8%09d",ads_get_seq(2, 1));

	begin_trans();

	
    stUser.state = USERSTATE_NORMAL;
    stUser.truename_status = REALNAME_UNFINISH;
    stUser.card_status = CARDTYPE_UNBAND;
    stUser.login_status = LOGINSTATE_OTH;
    stUser.transpwd_status = STATUS_UNBAND;
    stUser.mobile_status = STATUS_UNBAND;
    stUser.email_status = STATUS_UNBAND;
    stUser.answer_status = STATUS_UNBAND;


    /* 增加用户登录信息表 */
    snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_user SET \
          Fuid          = \'%s\', \
          Fpwd     = \'%s\', \
          Fpwd_tran      = '', \
          Fcountry      = ' ', \
          Fname         = \'%s\', \
          Fmobile       = \'%s\', \
          Femail        = ' ', \
          Fcard_no      = ' ', \
          Fstate      = %d, \
          Fuser_type  = %d, \
          Ftruename_status= %d, \
          Ftranspwd_status= %d, \
          Fmobile_status= %d, \
          Femail_status= %d, \
          Fcard_status    = %d, \
          Flogin_status   = %d, \
          Fanswer_status  = %d, \
          Flast_fail_num = 0, \
          Flast_fail_min = 0, \
          Flast_fail_time = \'0001-01-01 01:00:00\', \
          Flast_fail_ip = \'000.000.000.000\', \
          Flast_ip  = \'000.000.000.000\', \
          Flast_time    = \'0001-01-01 01:00:00\',  \
          Floading_ip   = \'%s\', \
          Floading_time = \'%s\',  \
		  Factory_id   = \'%s\', \
		  Factory_name   = \'%s\', \
          Fstate_detail   = ' ', \
          Fcreate_time  = NOW(),  \
          Fmodify_time  = \'0001-01-01 01:00:00\'",
      stUser.uid,
      stUser.pwd,
      stUser.name,
      stUser.mobile,
      stUser.state,
	  nUser_type,
      stUser.truename_status,
      stUser.transpwd_status,
      stUser.mobile_status,
      stUser.email_status,
      stUser.card_status,
      stUser.login_status,
      stUser.answer_status,
      stUser.loading_ip,
      sLocateTime,
	  factory_id,
	  factory_name);

    iRet = adssql_query(sql,strlen(sql));
    if( iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
        strcpy(g_hostio.pub_errmsg,"新增用户注册信息失败");
        err_msg("[%s:%d] 新增用户注册信息失败 name=[%s]",
                __FILE__,__LINE__,stUser.name);
        rollback_trans();
        return (-1);
    }

	/* 增加用户名对应表 */
    snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_user_name SET \
            Fname = \'%s\',\
            Fuid=\'%s\',\
            Fname_bak = ' ', \
            Fcreate_time  = NOW()",
            stUser.name, 
            stUser.uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
        strcpy(g_hostio.pub_errmsg,"新增用户名对应信息失败");
        err_msg("[%s:%d] 新增用户名对应信息失败 name=[%s]",
                __FILE__,__LINE__,stUser.name);
        rollback_trans();
        return (-1);
    }

    commit_trans();
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: auth_GetTotpSecret
 *      Desc: 第118号-获取TOTP密钥
 *      Auth: leize
 *      Date: 2025-12-09
 *-----------------------------------------------------------------------*/
short auth_GetTotpSecret()
{
    int iRet;
    int state;
    int i;
    unsigned long len;
    char uid[64+1];
    char tmpbuf[128];
    char username[64];
    char otpauth_uri[256];
    unsigned char secret[20];
    char base32_secret[64];
    char old_pwd_tran[64];

    memset(uid,0x00,sizeof(uid)); 
    memset(tmpbuf,0x00,sizeof(tmpbuf));    
    memset(username,0x00,sizeof(username));  
    memset(secret,0x00,sizeof(secret));  
    memset(otpauth_uri,0x00,sizeof(otpauth_uri));  
    memset(old_pwd_tran,0x00,sizeof(old_pwd_tran));  
    memset(base32_secret,0x00,sizeof(base32_secret));  

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));

    if ( strlen(username) == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
        strcpy(g_hostio.pub_errmsg,"请输入用户名");
        err_msg("[%s:%d] 用户登录名不允许为空",__FILE__,__LINE__);
        return (-1);
    }

    //根据用户名称查询出 Fuid
    /* 开启事务 */
    begin_trans();

    if(0 != CommAuthGetUidByName(username,uid))
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
        strcpy(g_hostio.pub_errmsg,"用户名不存在，请重新输入");
        err_msg("[%s:%d] 用户名不存在，请重新输入 [%s]",__FILE__,__LINE__,username);
        return (-1);
    }


	snprintf(sql,sizeof(sql),"SELECT Fpwd,Fpwd_tran,Fname,Fmobile,Femail,Fcard_no," \
            "Fstate,Ftruename_status,Ftranspwd_status,Fmobile_status,Femail_status," \
            "Fcard_status,Flogin_status,Fanswer_status,Fuser_type," \
            "Flast_fail_num,Flast_fail_min,Flast_fail_time," \
            "Flast_fail_ip,Flast_ip,Flast_time,Floading_ip,Floading_time,Factory_id,Factory_name " \
            "FROM adsdb5.t_auth_user WHERE Fuid=\'%s\' FOR UPDATE",uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 uin[%s] uid[%s]",
                __FILE__,__LINE__,username,uid);
        rollback_trans();
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 uin[%s] uid[%s]",
                __FILE__,__LINE__,username,uid);
        rollback_trans();
        return (-1);
    } else if (iRet == 0) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
        err_msg("[%s:%d] 用户登录信息不存在 uin[%s] uid[%s]",
                __FILE__,__LINE__,username,uid);
        rollback_trans();
        return (-1);
    } 
    else 
    {
        adsxml_GetElement(g_xmlhandle,"/ret/root/state",tmpbuf,sizeof(tmpbuf));
        state = atoi(tmpbuf);  
        if(state !=1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_FREEZE);
            strcpy(g_hostio.pub_errmsg,"该用户不可用");
            err_msg("[%s:%d] 该用户不可用 ",
                        __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }

        //检查是否已经生成过TOTP密钥，如果生成过就报错，让管理员重置
        adsxml_GetElement(g_xmlhandle,"/ret/root/pwd_tran",old_pwd_tran,sizeof(old_pwd_tran));
        if(strlen(old_pwd_tran)>3)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_FREEZE);
            strcpy(g_hostio.pub_errmsg,"该用户已生成密钥，请联系管理员重置后再生成");
            err_msg("[%s:%d] 该用户已生成密钥，请联系管理员重置后再生成 ",__FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }
        
        //开始生成TOTP密钥，并更新到Fpwd_tran
        srand(time(NULL));
        for (i = 0; i < 20; i++) 
            secret[i] = (unsigned char)(rand() % 256);
            
        //编码为Base32字符串
        len = ads_base32_enc((char*)secret, 20, base32_secret, sizeof(base32_secret));

        //生成otpauth URI
        snprintf(otpauth_uri, sizeof(otpauth_uri), "otpauth://totp/生产质量数据系统:%s?secret=%s&issuer=生产质量数据系统",username,base32_secret);
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/otpauth_uri",otpauth_uri);
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/secret",base32_secret);

        //保存base32_secret
        snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                    Fpwd_tran = \'%s\' \
                    WHERE Fuid = \'%s\'",
					base32_secret,
                    uid);

            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1) 
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                strcpy(g_hostio.pub_errmsg,"更新用户登录信息失败");
                err_msg("[%s:%d] 更新用户登录信息失败"
                        "uin=[%s] uid=[%s] ",
                        __FILE__,__LINE__,username,uid);
                rollback_trans();
                return (-1);
            }
    }
    commit_trans();
    return 0;   

}

/*-----------------------------------------------------------------------
 * Function Name: auth_user_login
 *      Desc: 第104号-用户登录
 *      Auth: Jerry
 *      Date: 2015-04-08
 *-----------------------------------------------------------------------*/
short auth_user_login()
{
    char uin[64+1];
    char tmpbuf[128];
    char tmp1buf[128];
    char sVericode[6+1];
    char pwd_cgi[64+1];
    char pwd_open[64+1];
    char pwd_ads[64+1];
    int  iSecs;
    int  iRet;
    char sCurrentTime[24+1];
    char sLocateTime[24+1];
    char sTmpTime[24+1];
    char sfactory_id[32];
    char login_type[32];
    struct ST_AUTH_USER stUser;

    memset(uin,0x00,sizeof(uin)); 
    memset(sVericode,0x00,sizeof(sVericode));    
    memset(pwd_cgi,0x00,sizeof(pwd_cgi));    
    memset(sCurrentTime,0x00,sizeof(sCurrentTime));
    memset(sLocateTime,0x00,sizeof(sLocateTime));
    memset(sTmpTime,0x00,sizeof(sTmpTime));
    memset(sfactory_id,0x00,sizeof(sfactory_id));
    memset(&stUser,0x00,sizeof(struct ST_AUTH_USER));
    memset(tmp1buf,0x00,sizeof(tmp1buf));
    memset(login_type,0x00,sizeof(login_type));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/uin",uin,sizeof(uin));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/pwd",pwd_cgi,sizeof(pwd_cgi));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/vericode",sVericode,sizeof(sVericode));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/login_type",login_type,sizeof(login_type));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/loading_ip",stUser.loading_ip,sizeof(stUser.loading_ip));
	ads_get_locate_time(sLocateTime);

    if ( strlen(uin) == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
        strcpy(g_hostio.pub_errmsg,"请输入用户名");
        err_msg("[%s:%d] 用户登录名不允许为空",__FILE__,__LINE__);
        return (-1);
    }

    if(strstr(uin, "@"))   /*email 登陆*/
    {
        if(0 != CommAuthGetUidByEmail(uin,stUser.uid))
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
            strcpy(g_hostio.pub_errmsg,"用户名不存在，请重新输入");
            err_msg("[%s:%d] 用户名不存在，请重新输入 [%s]",__FILE__,__LINE__,uin);
            return (-1);
        }
    }
    else /*用户名登陆*/
    {
        if(0 != CommAuthGetUidByName(uin,stUser.uid))
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
            strcpy(g_hostio.pub_errmsg,"用户名不存在，请重新输入");
            err_msg("[%s:%d] 用户名不存在，请重新输入 [%s]",__FILE__,__LINE__,uin);
            return (-1);
        }
    }

    if (strlen(pwd_cgi) == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入密码");
        err_msg("[%s:%d] 用户登录密码不允许为空",__FILE__,__LINE__);
        return (-1);
    }   

    if(strlen(login_type)==0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入登陆类型");
        err_msg("[%s:%d] 登陆类型不允许为空",__FILE__,__LINE__);
        return (-1);
    }

    /* 开启事务 */
    begin_trans();

	 snprintf(sql,sizeof(sql),"SELECT Fpwd,Fpwd_tran,Fname,Fmobile,Femail,Fcard_no," \
            "Fstate,Ftruename_status,Ftranspwd_status,Fmobile_status,Femail_status," \
            "Fcard_status,Flogin_status,Fanswer_status,Fuser_type," \
            "Flast_fail_num,Flast_fail_min,Flast_fail_time," \
            "Flast_fail_ip,Flast_ip,Flast_time,Floading_ip,Floading_time,Factory_id,Factory_name " \
            "FROM adsdb5.t_auth_user WHERE Fuid=\'%s\' FOR UPDATE",stUser.uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        rollback_trans();
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 uin[%s] uid[%s]",__FILE__,__LINE__,uin,stUser.uid);
        rollback_trans();
        return (-1);
    } else if (iRet == 0) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
        err_msg("[%s:%d] 用户登录信息不存在 uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        rollback_trans();
        return (-1);
    } 
    else 
    {
        adsxml_GetElement(g_xmlhandle,"/ret/root/state",tmpbuf,sizeof(tmpbuf));
        stUser.state = atoi(tmpbuf);  
        if(stUser.state !=1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_FREEZE);
            strcpy(g_hostio.pub_errmsg,"该用户不可用");
            err_msg("[%s:%d] 该用户不可用 ",
                        __FILE__,__LINE__);
            rollback_trans();
            return (-1);
        }      

        adsxml_GetElement(g_xmlhandle,"/ret/root/pwd",stUser.pwd,sizeof(stUser.pwd));
        adsxml_GetElement(g_xmlhandle,"/ret/root/pwd_tran",stUser.pwd_tran,sizeof(stUser.pwd_tran));

        adsxml_GetElement(g_xmlhandle,"/ret/root/last_fail_time",
                stUser.last_fail_time,sizeof(stUser.last_fail_time));

        adsxml_GetElement(g_xmlhandle,"/ret/root/last_fail_num",tmpbuf,sizeof(tmpbuf));
        stUser.last_fail_num = atoi(tmpbuf);
		err_msg("[%s:%d] 用户上次登录失败次数：%d",__FILE__,__LINE__,stUser.last_fail_num);

        adsxml_GetElement(g_xmlhandle,"/ret/root/last_fail_min",tmpbuf,sizeof(tmpbuf));
        stUser.last_fail_min = atoi(tmpbuf);

        adsxml_GetElement(g_xmlhandle,"/ret/root/last_time",tmpbuf,sizeof(tmpbuf));
        ads_translate_date(tmpbuf,sTmpTime);
        ads_get_current_time(sCurrentTime);
        iSecs = ads_diff_sec(sTmpTime,sCurrentTime);



        memset(pwd_open,0x00,sizeof(pwd_open));
        memset(pwd_ads,0x00,sizeof(pwd_ads));
        
        // 检查用户是否已启用TOTP（pwd_tran字段不为空且是Base32格式）
        if(strcmp(login_type,"TOTP")==0)
        {
            // 用户已启用TOTP，使用动态码验证
            unsigned char secret_binary[32];
            unsigned long secret_len;
            long user_token;
            
            memset(secret_binary, 0x00, sizeof(secret_binary));
            
            // 将Base32密钥解码为二进制
            err_msg("[%s:%d] TOTP密钥Base32编码 pwd_tran=[%s] 长度[%d]",__FILE__,__LINE__,stUser.pwd_tran,(int)strlen(stUser.pwd_tran));
            secret_len = ads_base32_dec(stUser.pwd_tran, strlen(stUser.pwd_tran),(char*)secret_binary, sizeof(secret_binary));
            if(secret_len <= 0)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_STATUS);
                strcpy(g_hostio.pub_errmsg,"TOTP密钥格式错误");
                err_msg("[%s:%d] TOTP密钥格式错误 uid[%s] secret_len[%lu]",__FILE__,__LINE__,stUser.uid,secret_len);
                rollback_trans();
                return (-1);
            }
            
            // 将用户输入的动态码字符串转换为long
            // pwd_cgi是密文（16进制字符串格式），需要先解密
            err_msg("[%s:%d] 原始pwd_cgi(密文)=[%s] 长度[%d]",__FILE__,__LINE__,pwd_cgi,(int)strlen(pwd_cgi));
            
            // 解密：ads_des_idstr_see解密后，pwd_open是字符串明文
            memset(pwd_open,0x00,sizeof(pwd_open));
            ads_des_idstr_see("D",0,pwd_cgi,strlen(pwd_cgi),pwd_open);
            
            // 打印解密后的十六进制内容（用于调试）
            {
                int i;
                char hex_buf[256];
                int pwd_open_len = strlen(pwd_open);
                memset(hex_buf, 0, sizeof(hex_buf));
                for(i = 0; i < pwd_open_len && i < 32; i++) {
                    sprintf(hex_buf + i * 2, "%02x", (unsigned char)pwd_open[i]);
                }
                err_msg("[%s:%d] 解密后pwd_open 长度[%d] 十六进制[%s] 字符串[%s]", __FILE__, __LINE__, pwd_open_len, hex_buf, pwd_open);
            }
            
            // 验证解密后的明文是否为有效的6位数字
            if(strlen(pwd_open) != 6)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_STATUS);
                strcpy(g_hostio.pub_errmsg,"TOTP动态码格式错误");
                err_msg("[%s:%d] TOTP动态码长度错误 uid[%s] pwd_open长度[%d]",__FILE__,__LINE__,stUser.uid,(int)strlen(pwd_open));
                rollback_trans();
                return (-1);
            }
            
            // 验证是否为纯数字
            int i;
            for(i = 0; i < 6; i++)
            {
                if(pwd_open[i] < '0' || pwd_open[i] > '9')
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_STATUS);
                    strcpy(g_hostio.pub_errmsg,"TOTP动态码格式错误");
                    err_msg("[%s:%d] TOTP动态码包含非数字字符 uid[%s] pwd_open[%s]",__FILE__,__LINE__,stUser.uid,pwd_open);
                    rollback_trans();
                    return (-1);
                }
            }
            
            // 使用解密后的明文转换为token
            user_token = atol(pwd_open);
            err_msg("[%s:%d] 最终user_token=[%ld]",__FILE__,__LINE__,user_token);
            
            // 验证TOTP动态码
            iRet = ads_totp_verify(secret_binary, secret_len, user_token, 30, 6, 0);
            if(iRet != 0)
            {
                // TOTP验证失败，设置错误信息，继续执行后面的错误处理逻辑（更新失败次数等）
                strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_STATUS);
                strcpy(g_hostio.pub_errmsg,"TOTP动态码验证失败，请重新输入");
                err_msg("[%s:%d] TOTP动态码验证失败 uid[%s] token[%ld]",__FILE__,__LINE__,stUser.uid, user_token);
            }
            else
            {
                err_msg("[%s:%d] TOTP动态码验证成功 uid[%s] token[%ld]",__FILE__,__LINE__,stUser.uid, user_token);
            }
        }
        else//返回报错，告诉用户去生成密钥
        {

            // 用户未启用TOTP，使用原来的密码验证
            // 打印输入密文的十六进制
            
            ads_des_idstr_see("D",0,pwd_cgi,strlen(pwd_cgi),pwd_open); 
            ads_des_idstr_see("E",10,pwd_open,strlen(pwd_open),pwd_ads);
            
            err_msg("[%s:%d] pwd_cgi=[%s] pwd_open=[%s] pwd_ads=[%s],stUser.pwd=[%s]",__FILE__,__LINE__,pwd_cgi,pwd_open,pwd_ads,stUser.pwd);
            if(strcmp(stUser.pwd, pwd_ads) != 0)
            {
                // 密码验证失败，继续执行后面的错误处理逻辑
                iRet = -1;
            }
            else
            {
                iRet = 0;  // 密码验证成功
            }
        }
        
        // 统一处理验证结果
        if(iRet == 0) 
		{
            //查询用户的工厂信息，如果是被禁用的工厂，就禁止登陆
            adsxml_GetElement(g_xmlhandle,"/ret/root/actory_id",sfactory_id,sizeof(sfactory_id));
            if(strcmp(sfactory_id,"85000001") !=0 )
            {
                snprintf(sql,sizeof(sql),"SELECT Factory_name " \
                "FROM adsdb5.t_auth_factory WHERE Factory_id=\'%s\' AND Fstatus=1  ",sfactory_id);

                iRet = adssql_query(sql,strlen(sql));
                if(iRet == -1) 
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"查询用户工厂信息失败");
                    err_msg("[%s:%d] 查询用户工厂信息失败 sfactory_id[%s]",
                        __FILE__,__LINE__,sfactory_id);
                    rollback_trans();
                    return (-1);
                }
                strcpy(tmp1buf,"/ret/root");
                iRet = adssql_fetch_resultxml_delF(tmp1buf);
                if (iRet == 0) 
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
                    strcpy(g_hostio.pub_errmsg,"工厂已被禁用");
                    err_msg("[%s:%d] 工厂已被禁用 sfactory_id[%s]",
                        __FILE__,__LINE__,sfactory_id);
                    rollback_trans();
                    return (-1);
                } 
            }

            adsxml_GetElement(g_xmlhandle,"/ret/root/name",
                    stUser.name,sizeof(stUser.name));
            adsxml_SetElement(g_xmlhandle,"/outbuf/root/name",
                    stUser.name);

            adsxml_GetElement(g_xmlhandle,"/ret/root/last_ip",
                    stUser.last_ip,sizeof(stUser.last_ip));
            adsxml_SetElement(g_xmlhandle,"/outbuf/root/last_ip",
                    stUser.last_ip);

            adsxml_GetElement(g_xmlhandle,"/ret/root/last_time",
                    stUser.last_time,sizeof(stUser.last_time));
            adsxml_SetElement(g_xmlhandle,"/outbuf/root/last_time",
                    stUser.last_time);

            adsxml_GetElement(g_xmlhandle,"/ret/root/last_fail_num",tmpbuf,sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/outbuf/root/fail_num",tmpbuf);

            adsxml_GetElement(g_xmlhandle,"/ret/root/truename_status",tmpbuf,sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/outbuf/root/truename_status",tmpbuf);

            adsxml_GetElement(g_xmlhandle,"/ret/root/transpwd_status",tmpbuf,sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/outbuf/root/transpwd_status",tmpbuf);

            adsxml_GetElement(g_xmlhandle,"/ret/root/card_status",tmpbuf,sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/outbuf/root/card_status",tmpbuf);

            adsxml_GetElement(g_xmlhandle,"/ret/root/answer_status",tmpbuf,sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/outbuf/root/answer_status",tmpbuf);

            adsxml_GetElement(g_xmlhandle,"/ret/root/email_status",tmpbuf,sizeof(tmpbuf));
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/email_status",tmpbuf);

            adsxml_GetElement(g_xmlhandle,"/ret/root/mobile_status",tmpbuf,sizeof(tmpbuf));
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/mobile_status",tmpbuf);

            adsxml_GetElement(g_xmlhandle,"/ret/root/user_type",tmpbuf,sizeof(tmpbuf));
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/user_type",tmpbuf);

			adsxml_SetElement(g_xmlhandle,"/outbuf/root/uid",stUser.uid);  //JiaYeHui Add 20150923

			adsxml_GetElement(g_xmlhandle,"/ret/root/state",tmpbuf,sizeof(tmpbuf));
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/state",tmpbuf);

			adsxml_GetElement(g_xmlhandle,"/ret/root/actory_id",tmpbuf,sizeof(tmpbuf));
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/factory_id",tmpbuf);

            adsxml_GetElement(g_xmlhandle,"/ret/root/actory_name",tmpbuf,sizeof(tmpbuf));
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/factory_name",tmpbuf);

            if(stUser.last_fail_num >= MAX_VERICODE_NUM / 3){
                /*登录错误大于3次，提示客户*/ 
                snprintf(tmpbuf,sizeof(tmpbuf),"上次错误登录时间:%s,"
                        "登录失败%d次,如非本人操作,请修改密码",
                        stUser.last_fail_time,
                        stUser.last_fail_num);
                adsxml_SetElement(g_xmlhandle,"/outbuf/root/last_mark",
                        tmpbuf);
            }
            stUser.state = USERSTATE_NORMAL;
            stUser.login_status = LOGINSTATE_IN;

            adsxml_GetElement(g_xmlhandle,"/ret/root/loading_ip",
                    stUser.last_ip,sizeof(stUser.last_ip));

            adsxml_GetElement(g_xmlhandle,"/ret/root/loading_time",
                    stUser.last_time,sizeof(stUser.last_time));


            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                    Fstate = %d, \
                    Flogin_status = %d, \
                    Flast_fail_num = 0, \
                    Flast_fail_min = 0, \
                    Flast_fail_time = \'0001-01-01 00:00:01\', \
                    Flast_fail_ip = \'000.000.000.000\',  \
                    Flast_ip = \'%s\', \
                    Flast_time = \'%s\', \
                    Floading_ip = \'%s\', \
                    Floading_time = \'%s\', \
                    Fmodify_time  = NOW() \
                    WHERE Fuid = \'%s\'",
                    stUser.state,
                    stUser.login_status,
                    stUser.last_ip,
                    stUser.last_time,
                    stUser.loading_ip,
					sLocateTime,
                    stUser.uid);

            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1) {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                strcpy(g_hostio.pub_errmsg,"更新用户登录信息失败");
                err_msg("[%s:%d] 更新用户登录信息失败"
                        "uin=[%s] uid=[%s] ",
                        __FILE__,__LINE__,uin,stUser.uid);
                rollback_trans();
                return (-1);
            }
        }
        else {
			stUser.last_fail_num = stUser.last_fail_num + 1; //失败次数+1
            if(stUser.last_fail_num >= MAX_VERICODE_NUM){
                /* 次数超过10次，检查系统时间与上次验证失败时间的分钟数 */
                if(iSecs <= 3600){
                    stUser.last_fail_min = 3600 - iSecs;
                    err_msg("stUser.last_fail_min = [%d]",
                            stUser.last_fail_min);

                    strcpy(g_hostio.pub_errcode,ERR_AUTH_LOGIN_NUM);
                    strcpy(g_hostio.pub_errmsg,"密码错误,"
                            "请在1小时后重试");
                    err_msg("[%s:%d] 用户登录异常,用户名 =[%s], "
                            "错误次数=[%d]",
                            __FILE__,__LINE__, uin, stUser.last_fail_num);
                }
                else {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_LOGIN_NUM);
                    strcpy(g_hostio.pub_errmsg,"密码错误，请联系客服");
                    err_msg("[%s:%d] 用户登录失败次数频繁,用户名 =[%s], "
                            "错误次数=[%d]",
                            __FILE__,__LINE__,
                            uin,
                            stUser.last_fail_num);
                }

				sprintf(stUser.state_detail,"用户异常登录,上次登陆失败%d次", stUser.last_fail_num);
            }
            else if(stUser.last_fail_num >= MAX_VERICODE_NUM / 3){
                if(iSecs <= 300){
                    stUser.last_fail_min = 300 - iSecs;
                    err_msg("stUser.last_fail_min = [%d]",
                            stUser.last_fail_min);
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_STATUS);
                    strcpy(g_hostio.pub_errmsg,"密码错误");
                    err_msg("[%s:%d] 用户登录失败,用户名 =[%s], "
                            "错误次数=[%d]",
                            __FILE__,__LINE__,
                            uin,
                            stUser.last_fail_num);
                }
                else{
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_STATUS);
                    strcpy(g_hostio.pub_errmsg,"登陆频繁，请稍后再试");
                    err_msg("[%s:%d] 用户登录失败次数频繁,用户名 =[%s], "
                            "错误次数=[%d]",
                            __FILE__,__LINE__,
                            uin,
                            stUser.last_fail_num);
                }
				sprintf(stUser.state_detail,"用户频繁登录,上次登陆失败%d次", stUser.last_fail_num);
            }
            else {
                err_msg("[%s:%d] stUser.last_fail_min = [%d]",
                        __FILE__,__LINE__,stUser.last_fail_min);
                strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_STATUS);
                strcpy(g_hostio.pub_errmsg,"密码错误，请重新输入");
                err_msg("[%s:%d] 用户登录失败,用户名 =[%s], "
                        "错误次数=[%d]",
                        __FILE__,__LINE__,
                        uin,
                        stUser.last_fail_num);

				sprintf(stUser.state_detail,"用户登录失败,上次登陆失败%d次", stUser.last_fail_num);
            }

            adsxml_GetElement(g_xmlhandle,"/ret/root/last_time",
                    stUser.last_fail_time,sizeof(stUser.last_fail_time));
            adsxml_GetElement(g_xmlhandle,"/ret/root/last_ip",
                    stUser.last_fail_ip,sizeof(stUser.last_fail_ip));
            adsxml_GetElement(g_xmlhandle,"/ret/root/loading_ip",
                    stUser.last_ip,sizeof(stUser.last_ip));

            adsxml_GetElement(g_xmlhandle,"/ret/root/loading_time",
                    stUser.last_time,sizeof(stUser.last_time));

            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                    Fstate = %d, \
                    Flast_fail_num = %d, \
                    Flast_fail_min = %d, \
                    Flast_fail_time = \'%s\', \
                    Flast_fail_ip = \'%s\',  \
                    Flast_ip = \'%s\', \
                    Flast_time = \'%s\', \
                    Floading_ip = \'%s\', \
                    Floading_time = \'%s\', \
                    Fstate_detail = \'%s\', \
                    Fmodify_time  = NOW() \
                    WHERE Fuid = \'%s\'",
                    stUser.state,
                    stUser.last_fail_num,
                    stUser.last_fail_min,
                    stUser.last_fail_time,
                    stUser.last_fail_ip,
                    stUser.last_ip,
                    stUser.last_time,
                    stUser.loading_ip,
					sLocateTime,
					stUser.state_detail,
                    stUser.uid);

            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1) {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                strcpy(g_hostio.pub_errmsg,"更新用户登录信息失败");
                err_msg("[%s:%d] 更新用户登录信息失败"
                        "uin=[%s] uid=[%s] ",
                        __FILE__,__LINE__,uin,stUser.uid);
                rollback_trans();
                return (-1);
            }
        }    
    }

    commit_trans();
    return 0;    
}

/*-----------------------------------------------------------------------
 * Function Name: auth_login_inform
 *      Desc: 第105号-用户登录成功通知
 *      Auth: Jerry
 *      Date: 2015-04-09
 *-----------------------------------------------------------------------*/
short auth_login_inform()
{
    char uin[64+1];
    char tmpbuf[128];
    int  iRet;
    struct ST_AUTH_USER stUser;    

    memset(uin,0x00,sizeof(uin));
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(&stUser,0x00,sizeof(stUser));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/uin",uin,sizeof(uin));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/loading_ip",stUser.loading_ip,sizeof(stUser.loading_ip));

    /*元素判断*/
    if (strlen(uin) == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入用户名");
        err_msg("[%s:%d] 用户登录名不允许为空",__FILE__,__LINE__);
        return (-1);
    }  

    /*判断是否注册用户*/
    if(strstr(uin, "@"))   /*email 登陆*/
    {
        if(0 != CommAuthGetUidByEmail(uin,stUser.uid))
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
            strcpy(g_hostio.pub_errmsg,"该用户邮箱未注册");
            err_msg("[%s:%d] 该用户未注册 [%s]",__FILE__,__LINE__,uin);
            return (-1);
        }
    }
    else if(ads_isnum(uin)) /*手机号登陆*/
    {
        if(0 != CommAuthGetUidByMobile(uin,stUser.uid))
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
            strcpy(g_hostio.pub_errmsg,"该用户手机未注册");
            err_msg("[%s:%d] 该用户未注册 [%s]",__FILE__,__LINE__,uin);
            return (-1);
        }
    }
    else /*用户名登陆*/
    {
        if(0 != CommAuthGetUidByName(uin,stUser.uid))
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
            strcpy(g_hostio.pub_errmsg,"该用户名未注册");
            err_msg("[%s:%d] 该用户未注册 [%s]",__FILE__,__LINE__,uin);
            return (-1);
        }
    }

    begin_trans();
	
	 snprintf(sql,sizeof(sql),"SELECT Fpwd,Fpwd_tran,Fname,Fmobile,Femail,Fcard_no," \
            "Fstate,Ftruename_status,Ftranspwd_status,Fmobile_status,Femail_status," \
            "Fcard_status,Flogin_status,Fanswer_status," \
            "Flast_fail_num,Flast_fail_min,Flast_fail_time," \
            "Flast_fail_ip,Flast_ip,Flast_time,Floading_ip,Floading_time " \
            "FROM adsdb5.t_auth_user WHERE Fuid=\'%s\' FOR UPDATE",stUser.uid);
	
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 uin=[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        rollback_trans();
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 uin=[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
        err_msg("[%s:%d] 用户注册信息不存在 uin=[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        rollback_trans();
        return (-1);
    } else {

        snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                Flogin_status = 1, \
                Floading_ip = \'%s\', \
                Fmodify_time = NOW() \
                WHERE Fuid = \'%s\'",
				stUser.loading_ip,
				stUser.uid);

        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"更新用户登陆信息失败");
            err_msg("[%s:%d] 更新用户登陆信息失败 uin[%s] uid[%s]",
                    __FILE__,__LINE__,uin,stUser.uid);
            rollback_trans();
            return (-1);
        }

        adsxml_GetElement(g_xmlhandle,"/ret/root/last_ip",tmpbuf,sizeof(tmpbuf));
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/last_ip",tmpbuf);

        adsxml_GetElement(g_xmlhandle,"/ret/root/last_time",tmpbuf,sizeof(tmpbuf));
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/last_time",tmpbuf);
    }

    commit_trans();
    return 0;    
}

/*-----------------------------------------------------------------------
 * Function Name: auth_logout_inform
 *      Desc: 第106号-用户退出通知
 *      Auth: Jerry
 *      Date: 2015-04-09
 *-----------------------------------------------------------------------*/
short auth_logout_inform()
{
    char uin[64+1];
    char tmpbuf[128];
    int  iRet;
    struct ST_AUTH_USER stUser;

    memset(uin,0x00,sizeof(uin));
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(&stUser,0x00,sizeof(stUser));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/uin",uin,sizeof(uin));

    /*元素判断*/
    if (strlen(uin) == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入用户名");
        err_msg("[%s:%d] 用户登录名不允许为空",__FILE__,__LINE__);
        return (-1);
    } 

    /*判断是否注册用户*/
    if(strstr(uin, "@"))   /*email 登陆*/
    {
        if(0 != CommAuthGetUidByEmail(uin,stUser.uid))
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
            strcpy(g_hostio.pub_errmsg,"用户名不存在");
            err_msg("[%s:%d] 用户名不存在 [%s]",__FILE__,__LINE__,uin);
            return (-1);
        }
    }
    else if(ads_isnum(uin)) /*手机号登陆*/
    {
        if(0 != CommAuthGetUidByMobile(uin,stUser.uid))
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
            strcpy(g_hostio.pub_errmsg,"用户名不存在");
            err_msg("[%s:%d] 用户名不存在 [%s]",__FILE__,__LINE__,uin);
            return (-1);
        }
    }
    else /*用户名登陆*/
    {
        if(0 != CommAuthGetUidByName(uin,stUser.uid))
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
            strcpy(g_hostio.pub_errmsg,"用户名不存在");
            err_msg("[%s:%d] 用户名不存在 [%s]",__FILE__,__LINE__,uin);
            return (-1);
        }
    }

    begin_trans();

	 snprintf(sql,sizeof(sql),"SELECT Fpwd,Fpwd_tran,Fname,Fmobile,Femail,Fcard_no," \
            "Fstate,Ftruename_status,Ftranspwd_status,Fmobile_status,Femail_status," \
            "Fcard_status,Flogin_status,Fanswer_status," \
            "Flast_fail_num,Flast_fail_min,Flast_fail_time," \
            "Flast_fail_ip,Flast_ip,Flast_time,Floading_ip,Floading_time " \
            "FROM adsdb5.t_auth_user WHERE Fuid=\'%s\' FOR UPDATE",stUser.uid);
	
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 uin=[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        rollback_trans();
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 uin=[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
        err_msg("[%s:%d] 用户注册信息不存在 uin=[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        rollback_trans();
        return (-1);
    } else {
        snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                Flogin_status = 2, \
                Fmodify_time = NOW() \
                WHERE Fuid = \'%s\'",stUser.uid);

        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"更新用户登陆信息失败");
            err_msg("[%s:%d] 更新用户登陆信息失败 uin[%s] uid[%s]",
                    __FILE__,__LINE__,uin,stUser.uid);
            rollback_trans();
            return (-1);
        }

        err_msg("[%s:%d] 用户退出成功 uin=[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);    
    }

    commit_trans();
    return 0;      
}

/*-----------------------------------------------------------------------
 * Function Name: auth_create_pwd_tran
 *      Desc: 第107号-设置交易密码
 *      Auth: Jerry
 *      Date: 2015-04-09
 *-----------------------------------------------------------------------*/
short auth_create_pwd_tran()
{
    char uid[10+1];
    char tmpbuf[64];
    int iRet;
	char pwdtran_cgi[16+1];
	char repwdtran_cgi[16+1];
    char pwdtran_open[16+1];
    char pwdtran_ads[16+1];
    struct ST_AUTH_USER stUser;

    memset(uid,0x00,sizeof(uid));
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(pwdtran_cgi,0x00,sizeof(pwdtran_cgi));
    memset(repwdtran_cgi,0x00,sizeof(repwdtran_cgi));
    memset(pwdtran_open,0x00,sizeof(pwdtran_open));
    memset(pwdtran_ads,0x00,sizeof(pwdtran_ads));
    memset(&stUser,0x00,sizeof(struct ST_AUTH_USER));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/name",stUser.name,sizeof(stUser.name));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/pwd_tran",pwdtran_cgi,sizeof(pwdtran_cgi));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/pwd_tran_repeat",repwdtran_cgi,sizeof(repwdtran_cgi));
	
    /*元素判断*/
    if (strlen(stUser.name) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入用户名");
        err_msg("[%s:%d] 用户名为空",__FILE__,__LINE__);
        return (-1);
    }   

    if (strlen(pwdtran_cgi) == 0
            || strlen(repwdtran_cgi) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入交易密码");
        err_msg("[%s:%d] 用户密码为空",__FILE__,__LINE__);
        return (-1);
    } else if (strcmp(pwdtran_cgi,repwdtran_cgi) != 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_ERR_ELEM);
        strcpy(g_hostio.pub_errmsg,"两次输入密码不一致");
        err_msg("[%s:%d] 两次输入密码不一致",__FILE__,__LINE__);
        return (-1);
    }

    if(0 != CommAuthGetUidByName(stUser.name,stUser.uid))
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
        strcpy(g_hostio.pub_errmsg,"该用户名未注册");
        err_msg("[%s:%d] 该用户未注册 [%s]",__FILE__,__LINE__,stUser.name);
        return (-1);
    }

	ads_des_idstr_see("D",1,pwdtran_cgi,strlen(pwdtran_cgi),pwdtran_open);
    ads_des_idstr_see("E",11,pwdtran_open,strlen(pwdtran_open),pwdtran_ads);
    strcpy(stUser.pwd_tran,pwdtran_ads);

    /* 开启事务 */
    begin_trans();

	snprintf(sql,sizeof(sql),"SELECT Ftranspwd_status " \
					"FROM adsdb5.t_auth_user WHERE Fuid=\'%s\' FOR UPDATE",stUser.uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 name[%s] uid[%s]",
                __FILE__,__LINE__,stUser.name,stUser.uid);
        rollback_trans();
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户登陆信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 name[%s] uid[%s]",
                __FILE__,__LINE__,stUser.name,stUser.uid);
        rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
        err_msg("[%s:%d] 用户登录信息不存在 name[%s] uid[%s]",
                __FILE__,__LINE__,stUser.name,stUser.uid);
        rollback_trans();
        return (-1);
	} 

	adsxml_GetElement(g_xmlhandle,"/inbuf/root/transpwd_status",tmpbuf,sizeof(tmpbuf));
	stUser.transpwd_status = atoi(tmpbuf);

	if(stUser.transpwd_status == STATUS_BAND)
	{
			strcpy(g_hostio.pub_errcode,ERR_AUTH_PWDTRAN_STATUS);
			strcpy(g_hostio.pub_errmsg,"您已设置交易密码");
			err_msg("[%s:%d] 您已设置交易密码 name[%s] uid[%s]",
							__FILE__,__LINE__,stUser.name,stUser.uid);
			rollback_trans();
			return (-1);
	}
	stUser.transpwd_status = STATUS_BAND;
	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
					Fpwd_tran = \'%s\', \
					Ftranspwd_status = %d, \
					Fmodify_time  = NOW() \
					WHERE Fuid = \'%s\'",
					stUser.pwd_tran,
					stUser.transpwd_status,
					stUser.uid);

	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1) {
			strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
			strcpy(g_hostio.pub_errmsg,"更新用户登录信息失败");
			err_msg("[%s:%d] 更新用户登录信息失败"
							"name=[%s] uid=[%s] ",
							__FILE__,__LINE__,stUser.name,stUser.uid);
			rollback_trans();
			return (-1);
	}

	commit_trans();
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: auth_modify_pwd
 *      Desc: 第108号-修改密码
 *      Auth: Jerry
 *      Date: 2015-04-09
 *-----------------------------------------------------------------------*/
short auth_modify_pwd()
{
	char uid[10+1];
	char tmpbuf[64];
	char pwd_cgi[64+1];
    char repwd_cgi[64+1];
    char pwd_open[64+1];
    char pwd_ads[64+1];
    char oldpwd_cgi[64+1];
    char oldpwd_open[64+1];
    char oldpwd_ads[64+1];
    int iRet;
    int iOpType;
    struct ST_AUTH_USER stUser;

    memset(uid,0x00,sizeof(uid));
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(pwd_cgi,0x00,sizeof(pwd_cgi));
    memset(repwd_cgi,0x00,sizeof(repwd_cgi));
    memset(pwd_open,0x00,sizeof(pwd_open));
    memset(pwd_ads,0x00,sizeof(pwd_ads));
    memset(oldpwd_cgi,0x00,sizeof(oldpwd_cgi));
    memset(oldpwd_open,0x00,sizeof(oldpwd_open));
    memset(oldpwd_ads,0x00,sizeof(oldpwd_ads));
    memset(&stUser,0x00,sizeof(struct ST_AUTH_USER));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/name",stUser.name,sizeof(stUser.name));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/op_type",tmpbuf,sizeof(tmpbuf));
    iOpType = 1;
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/pwd_tran",oldpwd_cgi,sizeof(oldpwd_cgi));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/pwd_tran_repeat",pwd_cgi,sizeof(pwd_cgi));
    //adsxml_GetElement(g_xmlhandle,"/inbuf/root/repeat_pwd",repwd_cgi,sizeof(repwd_cgi));

    /*元素判断*/
    if (strlen(stUser.name) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入用户名");
        err_msg("[%s:%d] 用户名为空",__FILE__,__LINE__);
        return (-1);
    }  

    if (strlen(oldpwd_cgi) == 0 ||strlen(pwd_cgi) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入新旧密码");
        err_msg("[%s:%d] 用户密码为空",__FILE__,__LINE__);
        return (-1);
    } 

    /*判断是否注册用户*/
    if(0 != CommAuthGetUidByName(stUser.name,stUser.uid))
   {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
        strcpy(g_hostio.pub_errmsg,"该用户名未注册");
		err_msg("[%s:%d] 该用户未注册 [%s]",__FILE__,__LINE__,stUser.name);
		return (-1);
    }

	if(iOpType == 1)
	{
			ads_des_idstr_see("D",0,oldpwd_cgi,strlen(oldpwd_cgi),oldpwd_open);
			ads_des_idstr_see("E",10,oldpwd_open,strlen(oldpwd_open),oldpwd_ads);
	
			err_msg("[%s:%d] KKKKKKK oldpwd_cgi=%s,oldpwd_open=%s,oldpwd_ads=%s ",__FILE__,__LINE__,oldpwd_cgi,oldpwd_open,oldpwd_ads);
			ads_des_idstr_see("D",0,pwd_cgi,strlen(pwd_cgi),pwd_open);
			ads_des_idstr_see("E",10,pwd_open,strlen(pwd_open),pwd_ads);
			err_msg("[%s:%d] KKKKKKK pwd_cgi=%s,pwd_open=%s,pwd_ads=%s ",__FILE__,__LINE__,pwd_cgi,pwd_open,pwd_ads);
	}
	if(iOpType == 2)
	{
			ads_des_idstr_see("D",1,oldpwd_cgi,strlen(oldpwd_cgi),oldpwd_open);
			ads_des_idstr_see("E",11,oldpwd_open,strlen(oldpwd_open),oldpwd_ads);
	
			ads_des_idstr_see("D",1,pwd_cgi,strlen(pwd_cgi),pwd_open);
			ads_des_idstr_see("E",11,pwd_open,strlen(pwd_open),pwd_ads);
	}
    /* 开启事务 */
    begin_trans();

	 snprintf(sql,sizeof(sql),"SELECT Fpwd,Fpwd_tran,Fstate,Ftranspwd_status " \
            "FROM adsdb5.t_auth_user WHERE Fuid=\'%s\' FOR UPDATE",stUser.uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户登陆信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 name[%s] uid[%s]",
                __FILE__,__LINE__,stUser.name,stUser.uid);
        rollback_trans();
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户登陆信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 name[%s] uid[%s]",
                __FILE__,__LINE__,stUser.name,stUser.uid);
        rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
        err_msg("[%s:%d] 用户登录信息不存在 name[%s] uid[%s]",
                __FILE__,__LINE__,stUser.name,stUser.uid);
        rollback_trans();
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/state",tmpbuf,sizeof(tmpbuf));
		stUser.state = atoi(tmpbuf);
        adsxml_GetElement(g_xmlhandle,"/ret/root/pwd",stUser.pwd,sizeof(stUser.pwd));
        adsxml_GetElement(g_xmlhandle,"/ret/root/pwd_tran",stUser.pwd_tran,sizeof(stUser.pwd_tran));

		if(stUser.state == USERSTATE_UNNORMAL)
		{
                strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_STATUS);
                strcpy(g_hostio.pub_errmsg,"用户登陆异常，如需修改密码，请联系客服");
                err_msg("[%s:%d] 用户登陆异常，如需修改密码，请联系客服 name[%s] uid[%s]",
                        __FILE__,__LINE__,stUser.name,stUser.uid);
                rollback_trans();
                return (-1);
		}

        if(iOpType == 1 ){
            if(strcmp(stUser.pwd,oldpwd_ads) != 0){    
                strcpy(g_hostio.pub_errcode,ERR_AUTH_ERR_ELEM);
                strcpy(g_hostio.pub_errmsg,"原密码不正确");
                err_msg("[%s:%d] 原密码不正确 name[%s] uid[%s]",
                        __FILE__,__LINE__,stUser.name,stUser.uid);
                rollback_trans();
                return (-1);
            }    
            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                    Fpwd = \'%s\', \
                    Fmodify_time  = NOW() \
                    WHERE Fuid = \'%s\'",
                    pwd_ads,
                    stUser.uid);
        }
        else if(iOpType == 2){
            if(strcmp(stUser.pwd_tran,oldpwd_ads) != 0){
                strcpy(g_hostio.pub_errcode,ERR_AUTH_ERR_ELEM);
                strcpy(g_hostio.pub_errmsg,"原密码不正确");
                err_msg("[%s:%d] 原密码不正确 name[%s] uid[%s] db[%s] old[%s]",
                        __FILE__,__LINE__,stUser.name,stUser.uid,stUser.pwd_tran,oldpwd_ads);
                rollback_trans();
                return (-1);
            }
            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                    Fpwd_tran = \'%s\', \
                    Fmodify_time  = NOW() \
                    WHERE Fuid = \'%s\'",
                    pwd_ads,
                    stUser.uid);
        }

        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
            strcpy(g_hostio.pub_errmsg,"更新用户密码失败");
            err_msg("[%s:%d] 更新用户登录信息失败"
                    "name=[%s] uid=[%s] ",
                    __FILE__,__LINE__,stUser.name,stUser.uid);
            rollback_trans();
            return (-1);
        }
    }

    commit_trans();
    return 0;    
}

/*-----------------------------------------------------------------------
 * Function Name: auth_modify_app_pwd
 *      Desc: 第109号-修改APP用户密码
 *      Auth: leize
 *      Date: 2021-04-09
 *-----------------------------------------------------------------------*/
short auth_modify_app_pwd()
{
    char app_uid[10+1];
    char tmpbuf[64+1];
	char ads_pwd[32+1];
	char pwd_open[32+1];
	char pwd_tran[32+1];
	char old_data_pwd[64+1];
    int iRet;
	int state;
	char pwd_new[64+1];
	char pwd_old[64+1];

    memset(app_uid,0x00,sizeof(app_uid));
	memset(old_data_pwd,0x00,sizeof(old_data_pwd));
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(pwd_new,0x00,sizeof(pwd_new));
	memset(pwd_old,0x00,sizeof(pwd_old));
	memset(ads_pwd,0x00,sizeof(ads_pwd));
	memset(pwd_tran,0x00,sizeof(pwd_tran));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/app_uid",app_uid,sizeof(app_uid));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/pwd_new",pwd_new,sizeof(pwd_new));
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/pwd_tran",pwd_tran,sizeof(pwd_tran));

    /*元素判断*/
    if (strlen(app_uid) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入APP用户名");
        err_msg("[%s:%d] APP用户名为空",__FILE__,__LINE__);
        return (-1);
    }      

    /*元素判断*/
    if (strlen(pwd_new) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入新密码");
        err_msg("[%s:%d] 请输入新密码",__FILE__,__LINE__);
        return (-1);
    }

	if (strlen(pwd_tran) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入原密码");
        err_msg("[%s:%d] 请输入原密码",__FILE__,__LINE__);
        return (-1);
    }   

    /* 开启事务 */
    begin_trans();

	snprintf(sql,sizeof(sql),"SELECT Fpwd,Fstate " \
					"FROM adsdb5.t_app_user WHERE Fuid=\'%s\' FOR UPDATE",app_uid);

	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1) {
			strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
			strcpy(g_hostio.pub_errmsg,"获取APP用户注册信息失败");
			err_msg("[%s:%d] 用户注册信息失败 uid[%s]",
							__FILE__,__LINE__,app_uid);
			rollback_trans();
			return (-1);
	}

	strcpy(tmpbuf,"/ret/root/T1");
	iRet = adssql_fetch_resultxml_delF(tmpbuf);
	if (iRet == -1) {
			strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
			strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
			err_msg("[%s:%d] 查询用户登录信息失败 uid[%s]",
							__FILE__,__LINE__,app_uid);
			rollback_trans();
			return (-1);
	} else if (iRet == 0) {
			strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
			strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
			err_msg("[%s:%d] 用户登录信息不存在uid[%s]",
							__FILE__,__LINE__,app_uid);
			rollback_trans();
			return (-1);
	}
	
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/state",tmpbuf,sizeof(tmpbuf));
	state = atoi(tmpbuf);
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/pwd",old_data_pwd,sizeof(old_data_pwd));
	
	
	if(state != USERSTATE_NORMAL)
	{           
			strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_STATUS);
			strcpy(g_hostio.pub_errmsg,"APP用户异常");
			err_msg("[%s:%d] 用户异常 uid[%s]",
							__FILE__,__LINE__,app_uid);
			rollback_trans();
			return (-1);
	}
	//校验原来密码
	
    ads_des_idstr_see("D",0,pwd_tran,strlen(pwd_tran),pwd_old);
	ads_des_idstr_see("E",10,pwd_old,strlen(pwd_old),ads_pwd);
	err_msg("[%s:%d] 111111111KKKKKKK pwd_old=%s,old_data_pwd=%s,ads_pwd=%s ",__FILE__,__LINE__,pwd_old,old_data_pwd,ads_pwd);
    if(strcmp(old_data_pwd, ads_pwd) != 0) 
	{
		err_msg("[%s:%d] 原密码不正确", __FILE__,__LINE__);
        strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_STATUS);
        strcpy(g_hostio.pub_errmsg,"密码错误，请重新输入");
		rollback_trans();
		return (-1);
	}


	//更新新密码
    memset(pwd_open,0x00,sizeof(pwd_open));
	ads_des_idstr_see("D",0,pwd_new,strlen(pwd_new),pwd_open);
	ads_des_idstr_see("E",10,pwd_open,strlen(pwd_open),ads_pwd);
	err_msg("[%s:%d] KKKKKKK pwd_cgi=%s,pwd_open=%s,pwd_ads=%s ",__FILE__,__LINE__,pwd_new,pwd_open,ads_pwd);

	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_app_user SET \
                    Fpwd = \'%s\', \
                    Fmodify_time  = NOW() \
                    WHERE Fuid = \'%s\'",ads_pwd,app_uid);

	iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
        strcpy(g_hostio.pub_errmsg,"更新APP用户密码失败");
        err_msg("[%s:%d] 更新APP用户密码失败uid=[%s] ",__FILE__,__LINE__,app_uid);
        rollback_trans();
        return (-1);
    }

	commit_trans();
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: auth_set_new_pwd
 *      Desc: 第110号-密码找回
 *      Auth: Jerry
 *      Date: 2015-04-09
 *-----------------------------------------------------------------------*/
short auth_set_new_pwd()
{
	char uin[64+1];
	char tmpbuf[128];
	int  iOpType;
	int  iRet;
	int  iSecs;
	int  iDays;
	char pwd_cgi[64+1];
	char pwd_open[64+1];
	char pwd_ads[64+1];
	char sCurrentTime[24+1];
	char sTmpTime[24+1];
	char sVericode[6+1];
	char sBeginDays[8+1];
	char sEndDays[8+1];
	struct ST_AUTH_USER_VERICODE stUserVericode;
	struct ST_AUTH_USER stUser;

	memset(uin,0x00,sizeof(uin));
	memset(tmpbuf,0x00,sizeof(tmpbuf));
	memset(pwd_cgi,0x00,sizeof(pwd_cgi));
	memset(pwd_open,0x00,sizeof(pwd_open));
	memset(pwd_ads,0x00,sizeof(pwd_ads));
	memset(sCurrentTime,0x00,sizeof(sCurrentTime));
	memset(sTmpTime,0x00,sizeof(sTmpTime));
	memset(sBeginDays,0x00,sizeof(sBeginDays));
	memset(sEndDays,0x00,sizeof(sEndDays));
	memset(sVericode,0x00,sizeof(sVericode));
	memset(&stUserVericode,0x00,sizeof(stUserVericode));
	memset(&stUser,0x00,sizeof(stUser));

	adsxml_GetElement(g_xmlhandle,"/inbuf/root/uin",uin,sizeof(uin));
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/op_type",tmpbuf,sizeof(tmpbuf));
	iOpType = atoi(tmpbuf);
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/new_pwd",pwd_cgi,sizeof(pwd_cgi));
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/verify_code",sVericode,sizeof(sVericode));
	err_msg("[%s:%d] 新密码: CGI [%s]",__FILE__,__LINE__,pwd_cgi);

	if(strlen(uin) == 0) {
			strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
			strcpy(g_hostio.pub_errmsg,"请输入用户名");
			err_msg("[%s:%d] 用户登录名不允许为空",__FILE__,__LINE__);
			return (-1);
	}
	if(strlen(pwd_cgi) == 0 ) {
			strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
			strcpy(g_hostio.pub_errmsg,"请输入新密码");
			err_msg("[%s:%d] 用户新密码不允许为空",__FILE__,__LINE__);
			return (-1);
	}
	if(strlen(sVericode) == 0) {
			strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
			strcpy(g_hostio.pub_errmsg,"请输入验证码");
			err_msg("[%s:%d] 验证码不允许为空",__FILE__,__LINE__);
			return (-1);
	}

	if(strstr(uin, "@"))   /*email 登陆*/
	{
			if(0 != CommAuthGetUidByEmail(uin,stUser.uid))
			{
					strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
					strcpy(g_hostio.pub_errmsg,"用户名不存在，请重新输入");
					err_msg("[%s:%d] 用户名不存在，请重新输入 [%s]",__FILE__,__LINE__,uin);
					return (-1);
			}
	}
	else if(ads_isnum(uin)) /*手机号登陆*/
	{
			if(0 != CommAuthGetUidByMobile(uin,stUser.uid))
			{
					strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
					strcpy(g_hostio.pub_errmsg,"用户名不存在，请重新输入");
					err_msg("[%s:%d] 用户名不存在，请重新输入 [%s]",__FILE__,__LINE__,uin);
					return (-1);
			}
	}
	else /*用户名登陆*/
	{
			if(0 != CommAuthGetUidByName(uin,stUser.uid))
			{
					strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
					strcpy(g_hostio.pub_errmsg,"用户名不存在，请重新输入");
					err_msg("[%s:%d] 用户名不存在，请重新输入 [%s]",__FILE__,__LINE__,uin);
					return (-1);
			}
	}

	if(iOpType == 1)
	{
			ads_des_idstr_see("D",0,pwd_cgi,strlen(pwd_cgi),pwd_open);
			ads_des_idstr_see("E",10,pwd_open,strlen(pwd_open),pwd_ads);
	}
	if(iOpType == 2)
	{
			ads_des_idstr_see("D",1,pwd_cgi,strlen(pwd_cgi),pwd_open);
			ads_des_idstr_see("E",11,pwd_open,strlen(pwd_open),pwd_ads);
	}
	err_msg("[%s:%d] 新密码:open [%s]",__FILE__,__LINE__,pwd_open);
	err_msg("[%s:%d] 新密码:ads [%s]",__FILE__,__LINE__,pwd_ads);

	/* 开启事务 */
    begin_trans();

	 snprintf(sql,sizeof(sql),"SELECT Fmobile " \
            "FROM adsdb5.t_auth_user WHERE Fuid=\'%s\' ",stUser.uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        rollback_trans();
        return (-1);
    }    

    strcpy(tmpbuf,"/ret/root/T1");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
        err_msg("[%s:%d] 用户注册信息不存在 uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        rollback_trans();
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/mobile",
                stUserVericode.mobile,sizeof(stUserVericode.mobile));

        if(strlen(stUserVericode.mobile) == 0){
            strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
            strcpy(g_hostio.pub_errmsg,"请绑定用户手机号");
            err_msg("[%s:%d] 请绑定用户手机号 uin[%s] uid[%s]",
                    __FILE__,__LINE__,uin,stUser.uid);
            rollback_trans();
            return (-1);
        }

        /* 查询手机验证码表 */
        snprintf(sql,sizeof(sql),"SELECT Fuid,Fmobile,Ftotal,Fverify_code,Fstate, \
                Flast_fail_num,Flast_fail_min,Flast_fail_time,Flast_time \
                FROM adsdb5.t_auth_user_vericode \
                WHERE Fmobile= \'%s\' AND Fstate = 2 FOR UPDATE",stUserVericode.mobile);

        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取手机验证信息失败");
            err_msg("[%s:%d] 获取手机验证信息失败，手机号=[%s]",
                    __FILE__,__LINE__,stUserVericode.mobile);
            rollback_trans();
            return (-1);
        }


        strcpy(tmpbuf,"/ret/root/T2");
        iRet = adssql_fetch_resultxml_delF(tmpbuf);
        if(iRet == -1){
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取手机验证信息失败");
            err_msg("[%s:%d] 获取手机验证信息失败，手机号=[%s]",
                    __FILE__,__LINE__,stUserVericode.mobile);
            rollback_trans();
            return (-1);
        }
        else if(iRet == 0){
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"请发送手机验证码");
            err_msg("[%s:%d] 请发送手机验证码，手机号=[%s]",
                    __FILE__,__LINE__,stUserVericode.mobile);
            rollback_trans();
            return (-1);
        }
        else{//检查发送验证码次数
            adsxml_GetElement(g_xmlhandle,"/ret/root/T2/verify_code",
                    stUserVericode.verify_code,
                    sizeof(stUserVericode.verify_code));
            adsxml_GetElement(g_xmlhandle,"/ret/root/T2/state",tmpbuf,sizeof(tmpbuf));
            stUserVericode.state = atoi(tmpbuf);

            adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total",tmpbuf,sizeof(tmpbuf));
            stUserVericode.total = atoi(tmpbuf);
            stUserVericode.total++;

            adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_fail_num",tmpbuf,sizeof(tmpbuf));
            stUserVericode.last_fail_num = atoi(tmpbuf);
            stUserVericode.last_fail_num++;

            adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_fail_min",tmpbuf,sizeof(tmpbuf));
            stUserVericode.last_fail_min = atoi(tmpbuf);

            adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_time",tmpbuf,sizeof(tmpbuf));
            ads_translate_date(tmpbuf,sTmpTime);
            ads_get_current_time(sCurrentTime);

            iSecs = ads_diff_sec(sTmpTime,sCurrentTime);

            snprintf(sBeginDays,sizeof(sBeginDays) - 1, "%08s", sTmpTime);
            snprintf(sEndDays,sizeof(sEndDays) - 1, "%08s", sCurrentTime);
            iDays = ads_diff_day(sBeginDays,sEndDays);
			err_msg("iDays = [%d]", iDays);

            if(strcmp(stUserVericode.verify_code,sVericode) == 0) {
                /* 检测用户输入验证码是否已过期，超过1天后输入，则认为已过期 */
                if(iDays > 0){
                    stUserVericode.state =  VERICODE_EXPIRE;

                    strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_EXPIRE);
                    strcpy(g_hostio.pub_errmsg,"验证码已过期，请重新获取手机验证码");
                    err_msg("[%s:%d] 验证码已过期,手机号 =[%s], "
                            "验证码=[%s],错误验证失败时间=[%s]",
                            __FILE__,__LINE__,stUserVericode.mobile,
                            sVericode,tmpbuf);

                    snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user_vericode SET \
                            Fstate      = %d, \
                            Fmodify_time  = NOW() \
                            WHERE Fmobile = \'%s\' ",
                            stUserVericode.state,
                            stUserVericode.mobile
                        );

                    iRet = adssql_query(sql,strlen(sql));
                    if(iRet == -1) {
                        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                        strcpy(g_hostio.pub_errmsg,"更新手机验证信息失败");
                        err_msg("[%s:%d] 更新手机验证信息失败", __FILE__,__LINE__);
                        rollback_trans();
                        return -1;
                    }
                    commit_trans();
                    return 0;
                }
                else{
                    stUserVericode.state = VERICODE_USED;

                    err_msg("[%s:%d] 验证码输入正确,手机号 =[%s], "
                            "验证码=[%s],上次验证失败次数=[%d]",
                            __FILE__,__LINE__,stUserVericode.mobile,
                            sVericode,stUserVericode.last_fail_num);

                    snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user_vericode SET \
                            Fuid      = \'%s\', \
                            Fstate      = %d, \
                            Fmodify_time  = NOW() \
                            WHERE Fmobile = \'%s\' ",
                            stUser.uid,
                            stUserVericode.state,
                            stUserVericode.mobile
                        );

                    iRet = adssql_query(sql,strlen(sql));
                    if(iRet == -1) {
                        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                        strcpy(g_hostio.pub_errmsg,"更新手机验证信息失败");
                        err_msg("[%s:%d] 更新手机验证信息失败", __FILE__,__LINE__);
                        rollback_trans();
                        return -1;
                    }
                }
            }
            else {
                /* 检查输入验证码错误次数 */
                if(stUserVericode.last_fail_num >= MAX_VERICODE_NUM){
                    /* 次数超过10次，检查系统时间与上次验证失败时间的分钟数 */
                    if(iSecs <= 3600) {
                        stUserVericode.last_fail_min = 3600 - iSecs;

                        err_msg("stUserVericode.last_fail_min = [%d]",
                                stUserVericode.last_fail_min);

                        strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_NUM);
                        strcpy(g_hostio.pub_errmsg,"验证码输入已经达到上限，"
                                "请在1小时后重试");
                        err_msg("[%s:%d] 输入验证码次数过多,手机号 =[%s], "
                                "错误次数=[%d]",
                                __FILE__,__LINE__,
                                stUserVericode.mobile,
                                stUserVericode.last_fail_num);
                    }
                    else{
                        strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_NUM);
                        strcpy(g_hostio.pub_errmsg,"验证码输入频繁，请在24小时后重试");
                        err_msg("[%s:%d] 输入验证码次数过多,手机号 =[%s], "
                                "错误次数=[%d]",
                                __FILE__,__LINE__,
                                stUserVericode.mobile,
                                stUserVericode.last_fail_num);
                    }
                }
                else if(stUserVericode.last_fail_num >= MAX_VERICODE_NUM / 3){
                    if(iSecs <= 300){
                        stUserVericode.last_fail_min = 300 - iSecs;
                        err_msg("stUserVericode.last_fail_min = [%d]",
                                stUserVericode.last_fail_min);
                        strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_VALUE);
                        strcpy(g_hostio.pub_errmsg,"输入验证码错误，请等待5分钟");
                        err_msg("[%s:%d] 输入验证码次数频繁,手机号 =[%s], "
                                "错误次数=[%d]",
                                __FILE__,__LINE__,
                                stUserVericode.mobile,
                                stUserVericode.last_fail_num);
                    }
                    else{
                        strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_VALUE);
                        strcpy(g_hostio.pub_errmsg,"验证码输入频繁，请稍后重试");
                        err_msg("[%s:%d] 输入验证码次数频繁,手机号 =[%s], "
                                "错误次数=[%d]",
                                __FILE__,__LINE__,
                                stUserVericode.mobile,
                                stUserVericode.last_fail_num);
                    }
                }
                else {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_VALUE);
                    strcpy(g_hostio.pub_errmsg,"输入验证码错误");
                    err_msg("[%s:%d] 输入验证码错误,手机号 =[%s], "
                            "错误验证码=[%s],错误次数=[%d]",
                            __FILE__,__LINE__,stUserVericode.mobile,sVericode,
                            stUserVericode.last_fail_num);
                }
                adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_time",
                        stUserVericode.last_fail_time,
                        sizeof(stUserVericode.last_fail_time));

                snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user_vericode SET \
                        Flast_fail_num      = %d, \
                        Flast_fail_min      = %d, \
                        Flast_fail_time    = \'%s\', \
                        Flast_time    = NOW(), \
                        Fmodify_time  = NOW() \
                        WHERE Fmobile = \'%s\' ",
                        stUserVericode.last_fail_num,
                        stUserVericode.last_fail_min,
                        stUserVericode.last_fail_time,
                        stUserVericode.mobile
                    );

                iRet = adssql_query(sql,strlen(sql));
                if(iRet == -1) {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                    strcpy(g_hostio.pub_errmsg,"更新手机验证信息失败");
                    err_msg("[%s:%d] 更新手机验证信息失败", __FILE__,__LINE__);
                    rollback_trans();
                    return -1;
                }
                commit_trans();
                return 0;
            }
        }
    }

    if(iOpType == 1){
        snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                Fpwd      = \'%s\', \
                Fmodify_time  = NOW() \
                WHERE Fuid = \'%s\' ",
                pwd_ads,
                stUser.uid);

        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
            strcpy(g_hostio.pub_errmsg,"更新用户密码失败");
            err_msg("[%s:%d] 更新用户密码失败", __FILE__,__LINE__);
            rollback_trans();
            return -1;
        }    
    }
    else if(iOpType == 2){
        snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                Fpwd_tran     = \'%s\', \
                Fmodify_time  = NOW() \
                WHERE Fuid = \'%s\' ",
                pwd_ads,
                stUser.uid);

        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
            strcpy(g_hostio.pub_errmsg,"更新用户交易密码失败");
            err_msg("[%s:%d] 更新用户交易密码失败", __FILE__,__LINE__);
            rollback_trans();
            return -1;
        }    
    }

    commit_trans();
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: auth_set_app_new_pwd
 *      Desc: 第111号-APP密码找回
 *      Auth: leize
 *      Date: 2022-04-09
 *-----------------------------------------------------------------------*/
short auth_set_app_new_pwd()
{
	char app_uid[10+1];
    char tmpbuf[64+1];
	char ads_pwd[32+1];
	char pwd_open[32+1];
	char old_data_pwd[32+1];
    int iRet;
	int state;
	char pwd_new[64+1];
	char pwd_old[64+1];

    memset(app_uid,0x00,sizeof(app_uid));
	memset(old_data_pwd,0x00,sizeof(old_data_pwd));
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(pwd_new,0x00,sizeof(pwd_new));
	memset(pwd_old,0x00,sizeof(pwd_old));
	memset(ads_pwd,0x00,sizeof(ads_pwd));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/app_uid",app_uid,sizeof(app_uid));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/pwd_new",pwd_new,sizeof(pwd_new));

	/*元素判断*/
    if (strlen(app_uid) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入APP用户名");
        err_msg("[%s:%d] APP用户名为空",__FILE__,__LINE__);
        return (-1);
    }      

    /*元素判断*/
    if (strlen(pwd_new) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入新密码pwd_new");
        err_msg("[%s:%d] 请输入新密码pwd_new",__FILE__,__LINE__);
        return (-1);
    }

	/* 开启事务 */
    begin_trans();

	snprintf(sql,sizeof(sql),"SELECT Fpwd,Fstate " \
					"FROM adsdb5.t_app_user WHERE Fuid=\'%s\' FOR UPDATE",app_uid);

	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1) {
			strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
			strcpy(g_hostio.pub_errmsg,"获取APP用户注册信息失败");
			err_msg("[%s:%d] 用户注册信息失败 uid[%s]",
							__FILE__,__LINE__,app_uid);
			rollback_trans();
			return (-1);
	}

	strcpy(tmpbuf,"/ret/root/T1");
	iRet = adssql_fetch_resultxml_delF(tmpbuf);
	if (iRet == -1) {
			strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
			strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
			err_msg("[%s:%d] 查询用户登录信息失败 uid[%s]",
							__FILE__,__LINE__,app_uid);
			rollback_trans();
			return (-1);
	} else if (iRet == 0) {
			strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
			strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
			err_msg("[%s:%d] 用户登录信息不存在uid[%s]",
							__FILE__,__LINE__,app_uid);
			rollback_trans();
			return (-1);
	}
	
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/state",tmpbuf,sizeof(tmpbuf));
	state = atoi(tmpbuf);
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/pwd",old_data_pwd,sizeof(old_data_pwd));
	
	
	if(state != USERSTATE_NORMAL)
	{           
			strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_STATUS);
			strcpy(g_hostio.pub_errmsg,"APP用户异常");
			err_msg("[%s:%d] 用户异常 uid[%s]",
							__FILE__,__LINE__,app_uid);
			rollback_trans();
			return (-1);
	}

	//更新新密码
    memset(pwd_open,0x00,sizeof(pwd_open));
	ads_des_idstr_see("D",0,pwd_new,strlen(pwd_new),pwd_open);
	ads_des_idstr_see("E",10,pwd_open,strlen(pwd_open),ads_pwd);
	err_msg("[%s:%d] KKKKKKK pwd_cgi=%s,pwd_open=%s,pwd_ads=%s ",__FILE__,__LINE__,pwd_new,pwd_open,ads_pwd);

	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_app_user SET \
                    Fpwd = \'%s\', \
                    Fmodify_time  = NOW() \
                    WHERE Fuid = \'%s\'",ads_pwd,app_uid);

	iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
        strcpy(g_hostio.pub_errmsg,"重置APP用户密码失败");
        err_msg("[%s:%d] 重置APP用户密码失败uid=[%s] ",__FILE__,__LINE__,app_uid);
        rollback_trans();
        return (-1);
    }

	commit_trans();

	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: auth_set_auth_email
 *      Desc: 第113号-设置邮箱
 *      Auth: Jerry
 *      Date: 2015-04-13
 *-----------------------------------------------------------------------*/
short auth_set_auth_email()
{
    char tmpbuf[128];
    int  iRet;
    char name[25+1];
    char email[64+1];
    struct ST_AUTH_USER stUser;

    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(name,0x00,sizeof(name));
    memset(email,0x00,sizeof(email));
    memset(&stUser,0x00,sizeof(stUser));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/name",name,sizeof(name));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/email",email,sizeof(email));

    if (strlen(name) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入用户名");
        err_msg("[%s:%d] 用户名为空",__FILE__,__LINE__);
        return (-1);
    }   

    if (strlen(email) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入邮箱地址");
        err_msg("[%s:%d] 邮箱地址为空",__FILE__,__LINE__);
        return (-1);
    }   

    if(0 != CommAuthGetUidByName(name,stUser.uid))
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
        strcpy(g_hostio.pub_errmsg,"该用户名未注册");
        err_msg("[%s:%d] 该用户名未注册 [%s]",__FILE__,__LINE__,name);
        return (-1);
    }

    begin_trans();

	snprintf(sql,sizeof(sql),"SELECT Femail_status " \
            "FROM adsdb5.t_auth_user WHERE Fuid=\'%s\' FOR UPDATE",stUser.uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 name[%s] uid[%s]",
                __FILE__,__LINE__,name,stUser.uid);
        rollback_trans();
        return (-1);
    }  

    strcpy(tmpbuf,"/ret/root/T1");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 name=[%s] uid[%s]",
                __FILE__,__LINE__,name,stUser.uid);
        return (-1);
    } else if (iRet == 0) {    
        strcpy(g_hostio.pub_errcode,ERR_AUTH_QUERY_NO_RECORD);
        strcpy(g_hostio.pub_errmsg,"此用户注册信息不存在");
        err_msg("[%s:%d] 用户注册信息不存在 name[%s] uid[%s]",
                __FILE__,__LINE__,name,stUser.uid);
        rollback_trans();
        return (-1);
    }
    else{
			adsxml_GetElement(g_xmlhandle,"/ret/root/T1/email_status",tmpbuf,sizeof(tmpbuf));
			stUser.email_status = atoi(tmpbuf);
			if(stUser.email_status == STATUS_BAND)
			{
					strcpy(g_hostio.pub_errcode,ERR_AUTH_EMAIL_STATUS);
					strcpy(g_hostio.pub_errmsg,"您已绑定邮箱，请返回");
					err_msg("[%s:%d] 用户已绑定邮箱 name[%s] uid[%s]",
									__FILE__,__LINE__,name,stUser.uid);
					rollback_trans();
					return (-1);
			}

		stUser.email_status = STATUS_BAND;
        snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                Femail = \'%s\', \
                Femail_status = %d, \
                Fmodify_time  = NOW() \
                WHERE Fuid = \'%s\'",
                email,
				stUser.email_status,
                stUser.uid);

        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
            strcpy(g_hostio.pub_errmsg,"更新用户信息失败");
            err_msg("[%s:%d] 更新用户注册信息失败"
                    "name=[%s] uid=[%s] ",
                    __FILE__,__LINE__,name,stUser.uid);
            rollback_trans();
            return (-1);
        }
    }

    snprintf(sql,sizeof(sql),"SELECT Fuid,Femail,Femail_bak FROM adsdb5.t_auth_user_email \
            WHERE Femail= \'%s\'",email);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户邮箱信息失败");
        err_msg("[%s:%d] 获取用户邮箱信息失败 email=[%s]",
                __FILE__,__LINE__,email);
        rollback_trans();
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if(iRet == -1){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户邮箱信息失败");
        err_msg("[%s:%d] 获取用户邮箱信息失败 email=[%s]",
                __FILE__,__LINE__,email);
        rollback_trans();
        return (-1);
    }else if(iRet != 0){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_QUERY_HAS_RECORD);
        strcpy(g_hostio.pub_errmsg,"该邮箱已被绑定");
        err_msg("[%s:%d] 该邮箱已被绑定 email=[%s]",
                __FILE__,__LINE__,email);
        rollback_trans();
        return (-1);
    }else {
        snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_user_email SET \
                Femail= \'%s\', Fuid  = \'%s\', Femail_bak = ' ',Fcreate_time  = NOW()",
                email,stUser.uid);

        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            strcpy(g_hostio.pub_errmsg,"新增用户邮箱信息失败");
            err_msg("[%s:%d] 新增用户邮箱信息失败 name=[%s],email=[%s]",
                    __FILE__,__LINE__,name,email);

            rollback_trans();
            return (-1);
        }
    }

    commit_trans();
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: auth_set_auth_mobile
 *      Desc: 第114号-手机号绑定或解绑
 *      Auth: Jerry
 *      Date: 2015-04-13
 *-----------------------------------------------------------------------*/
short auth_set_auth_mobile()
{
    char tmpbuf[128];
    char name[25+1];
    int  iOpType;
    char sMobile[20+1];
    char sVericode[6+1];
    int  iRet;
    int iSecs;
    int iDays;
    char sTmpTime[24+1];
    char sCurrentTime[24+1];
    char sLocateTime[24+1];
    char sBeginDays[8+1];
    char sEndDays[8+1];
    struct ST_AUTH_USER stUser;
    struct ST_AUTH_USER_VERICODE stUserVericode;

	memset(sTmpTime,0x00,sizeof(sTmpTime));
    memset(sCurrentTime,0x00,sizeof(sCurrentTime));
    memset(sLocateTime,0x00,sizeof(sLocateTime));
    memset(sBeginDays,0x00,sizeof(sBeginDays));
    memset(sEndDays,0x00,sizeof(sEndDays));
    memset(tmpbuf,0x00,sizeof(tmpbuf));    
    memset(name,0x00,sizeof(name));    
    memset(sMobile,0x00,sizeof(sMobile));    
    memset(sVericode,0x00,sizeof(sVericode));    
    memset(&stUser,0x00,sizeof(stUser));    
    memset(&stUserVericode,0x00,sizeof(stUserVericode));    

	ads_get_locate_time(sLocateTime);
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/name",name,sizeof(name));    
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/op_type",tmpbuf,sizeof(tmpbuf));    
    iOpType = atoi(tmpbuf);
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/mobile",sMobile,sizeof(sMobile));    
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/vericode",sVericode,sizeof(sVericode));    

    if (strlen(name) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入用户名");
        err_msg("[%s:%d] 用户名为空",__FILE__,__LINE__);
        return (-1);
    }   

    if (iOpType != 1 && iOpType != 2)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_ERR_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入正确的类型");
        err_msg("[%s:%d] 操作类型错误 op_type=[%d]",__FILE__,__LINE__,iOpType);
        return (-1);
    }   

    if (strlen(sMobile) == 0 && iOpType == 1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入用户手机号");
        err_msg("[%s:%d] 用户手机号为空",__FILE__,__LINE__);
        return (-1);
    }   
	if (strlen(sVericode) == 0)
	{
			strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
			strcpy(g_hostio.pub_errmsg,"请输入手机验证码");
			err_msg("[%s:%d] 手机验证码为空",__FILE__,__LINE__);
			return (-1);
	}   

	if(0 != CommAuthGetUidByName(name,stUser.uid))
	{
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
        strcpy(g_hostio.pub_errmsg,"该用户名未注册");
        err_msg("[%s:%d] 该用户名已注册 name=[%s]",__FILE__,__LINE__,name);
        return (-1);
    }

    begin_trans();

	snprintf(sql,sizeof(sql),"SELECT Fmobile,Fmobile_status " \
            "FROM adsdb5.t_auth_user WHERE Fuid=\'%s\' FOR UPDATE",stUser.uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 name[%s] uid[%s]",
                __FILE__,__LINE__,name,stUser.uid);
		rollback_trans();
        return (-1);
    }    

    strcpy(tmpbuf,"/ret/root/T1");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if(iRet == -1){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 获取用户注册信息失败 name=[%s] uid=[%s]",
                __FILE__,__LINE__,name,stUser.uid);
		rollback_trans();
        return (-1);
    }
    else if(iRet == 0 ){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_QUERY_NO_RECORD);
        strcpy(g_hostio.pub_errmsg,"此用户注册信息不存在");
        err_msg("[%s:%d] 用户注册信息不存在 name[%s] uid[%s]",
                __FILE__,__LINE__,name,stUser.uid);
		rollback_trans();
        return (-1);
    }

	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/mobile",stUser.mobile,sizeof(stUser.mobile));
	if(iOpType == 1){
			strcpy(stUserVericode.mobile,sMobile);
	} else{
			strcpy(stUserVericode.mobile,stUser.mobile);
	}

	
	snprintf(sql,sizeof(sql),"SELECT Fuid,Fverify_code,Fstate,Flast_fail_num," \
                    "Flast_fail_min,Flast_fail_time,Flast_time " \
                    "FROM adsdb5.t_auth_user_vericode " \
                    "WHERE Fmobile = \'%s\' AND Fstate = 2 FOR UPDATE",stUserVericode.mobile);
	
	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1) {
			strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取手机验证信息失败");
        err_msg("[%s:%d] 获取手机验证信息失败，手机号=[%s]",
                __FILE__,__LINE__,stUserVericode.mobile);
        rollback_trans();
        return (-1);
    }
		
	strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if(iRet == -1){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取手机验证信息失败");
        err_msg("[%s:%d] 获取手机验证信息失败，手机号=[%s]",
                __FILE__,__LINE__,stUserVericode.mobile);
        rollback_trans();
        return (-1);
    }
    else if(iRet == 0){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"请发送手机验证码");
        err_msg("[%s:%d] 请发送手机验证码，手机号=[%s]",
                __FILE__,__LINE__,stUserVericode.mobile);
        rollback_trans();
        return (-1);
    }

	adsxml_GetElement(g_xmlhandle,"/ret/root/T2/verify_code",stUserVericode.verify_code,
					sizeof(stUserVericode.verify_code));
	adsxml_GetElement(g_xmlhandle,"/ret/root/T2/state",tmpbuf, sizeof(tmpbuf));
	stUserVericode.state = atoi(tmpbuf);

	adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total",tmpbuf, sizeof(tmpbuf));
	stUserVericode.total = atoi(tmpbuf);
	stUserVericode.total++;

	adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_fail_num",tmpbuf, sizeof(tmpbuf));
	stUserVericode.last_fail_num = atoi(tmpbuf);
	stUserVericode.last_fail_num++;

	adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_fail_min",tmpbuf, sizeof(tmpbuf));
	stUserVericode.last_fail_min = atoi(tmpbuf);

	adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_time",tmpbuf,sizeof(tmpbuf));
	ads_translate_date(tmpbuf,sTmpTime);
	ads_get_current_time(sCurrentTime);
	iRet = ads_diff_sec(sTmpTime,sCurrentTime);
	err_msg("sTmpTime=[%s]",sTmpTime);
	err_msg("sCurrentTime=[%s]",sCurrentTime);
	iSecs = ads_diff_sec(sTmpTime,sCurrentTime);
	err_msg("iSecs = [%d]",iSecs);

	snprintf(sBeginDays,sizeof(sBeginDays) - 1, "%08s", sTmpTime);
	snprintf(sEndDays,sizeof(sEndDays) - 1, "%08s", sCurrentTime);
	iDays = ads_diff_day(sBeginDays,sEndDays);
	err_msg("iDays = [%d]", iDays);

	err_msg("sVericode = [%s]", sVericode);
	err_msg("verify_code = [%s]", stUserVericode.verify_code);
    if(strcmp(stUserVericode.verify_code,sVericode) == 0) {
            /* 检测用户输入验证码是否已过期，超过1天后输入，则认为已过期 */
            if(iDays > 0){
                stUserVericode.state =  VERICODE_EXPIRE;

                strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_EXPIRE);
                strcpy(g_hostio.pub_errmsg,"验证码已过期，请重新获取手机验证码");
                err_msg("[%s:%d] 验证码已过期,手机号 =[%s], "
                        "验证码=[%s],错误验证失败时间=[%s]",
                        __FILE__,__LINE__,stUserVericode.mobile,
                        sVericode,tmpbuf);

                snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user_vericode SET \
                        Fstate      = %d, \
                        Fmodify_time  = NOW() \
                        WHERE Fmobile = \'%s\' ",
                        stUserVericode.state,
                        stUserVericode.mobile
                    );

                iRet = adssql_query(sql,strlen(sql));
                if(iRet == -1) {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                    strcpy(g_hostio.pub_errmsg,"更新手机验证信息失败");
                    err_msg("[%s:%d] 更新手机验证信息失败", __FILE__,__LINE__);
                    rollback_trans();
                    return -1;
                }
                commit_trans();
                return 0;
            }
            else{

                err_msg("[%s:%d] 验证码输入正确,手机号 =[%s], "
                        "验证码=[%s],上次验证失败次数=[%d]",
                        __FILE__,__LINE__,stUserVericode.mobile,
                        sVericode,stUserVericode.last_fail_num);
				if(iOpType == 1){ /*绑定手机号 */
						stUserVericode.state = VERICODE_USED;

						snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user_vericode SET \
										Fuid      = \'%s\', \
										Fstate      = %d, \
										Fmodify_time  = NOW() \
										WHERE Fmobile = \'%s\' ",
										stUser.uid,
										stUserVericode.state,
										stUserVericode.mobile
								);

						iRet = adssql_query(sql,strlen(sql));
						if(iRet == -1) {
								strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
								strcpy(g_hostio.pub_errmsg,"更新手机验证信息失败");
								err_msg("[%s:%d] 更新手机验证信息失败", __FILE__,__LINE__);
								rollback_trans();
								return -1;
						}
						
						stUser.mobile_status = STATUS_BAND;
                        snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                                        Fmobile      = \'%s\', \
                                        Fmobile_status= %d, \
                                        Fmodify_time  = NOW() \
                                        WHERE Fuid = \'%s\' ",
                                        stUserVericode.mobile,
                                        stUser.mobile_status,
                                        stUser.uid
                                );

                        iRet = adssql_query(sql,strlen(sql));
                        if(iRet == -1) {
                                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                                strcpy(g_hostio.pub_errmsg,"更新用户信息失败");
                                err_msg("[%s:%d] 更新用户信息失败", __FILE__,__LINE__);
                                rollback_trans();
                                return -1;
                        }
				}
				else if(iOpType == 2){ /* 解绑手机号 */
						snprintf(sql,sizeof(sql),"DELETE FROM adsdb5.t_auth_user_vericode \
										WHERE Fmobile  = \'%s\' ",stUserVericode.mobile);

						iRet = adssql_query(sql,strlen(sql));
						if(iRet == -1){
								strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_DELETE);
								strcpy(g_hostio.pub_errmsg,"解绑手机失败");
								err_msg("[%s:%d] 解绑手机失败", __FILE__,__LINE__);
								rollback_trans();
								return (-1);
						}

						stUser.mobile_status = STATUS_UNBAND;
                        snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                                        Fmobile      =  '', \
                                        Fmobile_status= %d, \
                                        Fmodify_time  = NOW() \
                                        WHERE Fuid = \'%s\' ",
                                        stUser.mobile_status,
                                        stUser.uid
                                );

                        iRet = adssql_query(sql,strlen(sql));
                        if(iRet == -1) {
                                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                                strcpy(g_hostio.pub_errmsg,"更新用户信息失败");
                                err_msg("[%s:%d] 更新用户信息失败", __FILE__,__LINE__);
                                rollback_trans();
                                return -1;
                        }
				}
			}
	}
	else {
			/* 检查输入验证码错误次数 */
            if(stUserVericode.last_fail_num >= MAX_VERICODE_NUM){
                /* 次数超过10次，检查系统时间与上次验证失败时间的分钟数 */
                if(iSecs <= 3600) {
                    stUserVericode.last_fail_min = 3600 - iSecs;

                    err_msg("stUserVericode.last_fail_min = [%d]",
                            stUserVericode.last_fail_min);

                    strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_NUM);
                    strcpy(g_hostio.pub_errmsg,"验证码输入已经达到上限，"
                            "请在1小时后重试");
                    err_msg("[%s:%d] 输入验证码次数过多,手机号 =[%s], "
                            "错误次数=[%d]",
                            __FILE__,__LINE__,
                            stUserVericode.mobile,
                            stUserVericode.last_fail_num);
                }
            }
            else if(stUserVericode.last_fail_num >= MAX_VERICODE_NUM / 3){
                if(iSecs <= 300){
                    stUserVericode.last_fail_min = 300 - iSecs;
                    err_msg("stUserVericode.last_fail_min = [%d]",
                            stUserVericode.last_fail_min);
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_VALUE);
                    strcpy(g_hostio.pub_errmsg,"输入验证码错误，请等待5分钟");
                    err_msg("[%s:%d] 输入验证码次数频繁,手机号 =[%s], "
                            "错误次数=[%d]",
                            __FILE__,__LINE__,
                            stUserVericode.mobile,
                            stUserVericode.last_fail_num);
                }
                else{
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_VALUE);
                    strcpy(g_hostio.pub_errmsg,"验证码输入频繁，请稍后重试");
                    err_msg("[%s:%d] 输入验证码次数频繁,手机号 =[%s], "
                            "错误次数=[%d]",
                            __FILE__,__LINE__,
                            stUserVericode.mobile,
                            stUserVericode.last_fail_num);
                }
            }
            else {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_VALUE);
                strcpy(g_hostio.pub_errmsg,"输入验证码错误");
                err_msg("[%s:%d] 输入验证码错误,手机号 =[%s], "
                        "错误验证码=[%s],错误次数=[%d]",
                        __FILE__,__LINE__,stUserVericode.mobile,sVericode,
                        stUserVericode.last_fail_num);
            }
            adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_time",
                    stUserVericode.last_fail_time,
                    sizeof(stUserVericode.last_fail_time));

            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user_vericode SET \
                    Flast_fail_num      = %d, \
                    Flast_fail_min      = %d, \
                    Flast_fail_time    = \'%s\', \
                    Flast_time    = \'%s\', \
                    Fmodify_time  = NOW() \
                    WHERE Fmobile = \'%s\' ",
                    stUserVericode.last_fail_num,
                    stUserVericode.last_fail_min,
                    stUserVericode.last_fail_time,
                    sLocateTime,
                    stUserVericode.mobile
                );

            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1) {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                strcpy(g_hostio.pub_errmsg,"更新手机验证信息失败");
                err_msg("[%s:%d] 更新手机验证信息失败", __FILE__,__LINE__);
                rollback_trans();
                return -1;
            } 

            commit_trans();
            return 0;
        }

	if(iOpType == 1){/* 绑定手机 */
			snprintf(sql,sizeof(sql),"SELECT Fuid,Fmobile,Fmobile_bak FROM adsdb5.t_auth_user_mobile \
							WHERE Fmobile= \'%s\'",sMobile);

			iRet = adssql_query(sql,strlen(sql));
			if(iRet == -1) {
					strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
					strcpy(g_hostio.pub_errmsg,"获取手机号信息失败");
					err_msg("[%s:%d] 获取手机号信息失败,手机号=[%s]",
									__FILE__,__LINE__,sMobile);
					rollback_trans();
					return (-1);
			}

			strcpy(tmpbuf,"/ret/root/T3");
			iRet = adssql_fetch_resultxml_delF(tmpbuf);
			if(iRet == -1){
					strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
					strcpy(g_hostio.pub_errmsg,"获取手机号信息失败");
					err_msg("[%s:%d] 获取手机号信息失败,手机号=[%s]",
									__FILE__,__LINE__,sMobile);
					rollback_trans();
					return (-1);
			}
			else if(iRet == 0){
					snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_user_mobile SET \
									Fmobile= \'%s\', \
									Fmobile_bak = ' ', \
									Fuid  = \'%s\', \
									Fcreate_time  = NOW()",
									sMobile,
									stUser.uid);

					iRet = adssql_query(sql,strlen(sql));
					if(iRet == -1) {
							strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
							strcpy(g_hostio.pub_errmsg,"绑定手机号失败");
							err_msg("[%s:%d] 新增手机号信息失败 name=[%s] mobile=[%s]",
											__FILE__,__LINE__,name,sMobile);
							rollback_trans();
							return (-1);
					}
			}
			else{
							strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
							strcpy(g_hostio.pub_errmsg,"该手机号已被绑定");
							err_msg("[%s:%d] 该手机号已被绑定 name=[%s] mobile=[%s]",
											__FILE__,__LINE__,name,sMobile);
							rollback_trans();
							return (-1);
			}
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/mobile",sMobile);
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/op_type","1");
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/op_stat","1");//已绑定手机
		}
		else if(iOpType == 2) {/* 解绑手机号 */
				snprintf(sql,sizeof(sql),"DELETE FROM adsdb5.t_auth_user_mobile \
								WHERE Fmobile = \'%s\'",stUser.mobile);

            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1) {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_DELETE);
                strcpy(g_hostio.pub_errmsg,"解绑用户手机失败");
                err_msg("[%s:%d] 解绑用户手机失败"
                        "name=[%s] uid=[%s] ",
                        __FILE__,__LINE__,name,stUser.uid);
                rollback_trans();
                return (-1);
            }       
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/mobile",stUser.mobile);
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/op_type","1");
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/op_stat","2");//解绑手机
	}
    commit_trans();
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: auth_query_login_info
 *      Desc: 第115号-查询用户登录信息
 *      Auth: Jerry
 *      Date: 2015-04-13
 *-----------------------------------------------------------------------*/
short auth_query_login_info()
{
    char uin[64+1];
    char uid[10+1];
    char countbuf[8];
    char tmpbuf[128];
    int  iRet;
	int  iStatus;
    struct ST_AUTH_USER stUser;

    memset(uin,0x00,sizeof(uin));
    memset(uid,0x00,sizeof(uid));
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(&stUser,0x00,sizeof(stUser));
    memset(countbuf,0x00,sizeof(countbuf));
    strcpy(countbuf,"0");

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/uin",uin,sizeof(uin));

    if ( strlen(uin) == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
        strcpy(g_hostio.pub_errmsg,"用户登录名为空");
        err_msg("[%s:%d] 用户登录名不允许为空",__FILE__,__LINE__);
        return (-1);
    }    

    if(strstr(uin, "@"))   /*email 登陆*/
    {
        if(0==CommAuthGetUidByEmail(uin,stUser.uid))
        {
            /*
               strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
               strcpy(g_hostio.pub_errmsg,"该邮箱名已注册");
               err_msg("[%s:%d] 该邮箱名已注册 [%s]",__FILE__,__LINE__,uin);
               return (-1);
               */
            strcpy(countbuf,"1");
            err_msg("[%s:%d] 该邮箱名已注册 [%s]",__FILE__,__LINE__,uin);
        }    
    }
    else if(ads_isnum(uin)) /*手机号登陆*/
    {
        if(0==CommAuthGetUidByMobile(uin,stUser.uid))
        {
            /*
               strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
               strcpy(g_hostio.pub_errmsg,"该手机号已注册");
               err_msg("[%s:%d] 该手机号已注册 [%s]",__FILE__,__LINE__,uin);
               return (-1);
               */
            strcpy(countbuf,"1");
            err_msg("[%s:%d] 该手机号已注册 [%s]",__FILE__,__LINE__,uin);
        }    
    }
    else /*用户名登陆*/
    {
        if(0==CommAuthGetUidByName(uin,stUser.uid))
        {
            /*
               strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
               strcpy(g_hostio.pub_errmsg,"该用户名已注册");
               err_msg("[%s:%d] 该用户名已注册 [%s]",__FILE__,__LINE__,uin);
               return (-1);
               */
            strcpy(countbuf,"1");
            err_msg("[%s:%d] 该用户名已注册 [%s]",__FILE__,__LINE__,uin);
        }    
    }

	snprintf(sql,sizeof(sql),"SELECT Fpwd,Fpwd_tran,Fname,Fmobile,Femail,Fcard_no," \
            "Fstate,Ftruename_status,Ftranspwd_status,Fmobile_status,Femail_status," \
            "Fcard_status,Flogin_status,Fanswer_status,Fcmer_status," \
            "Flast_fail_num,Flast_fail_min,Flast_fail_time," \
            "Flast_fail_ip,Flast_ip,Flast_time,Floading_ip,Floading_time " \
            "FROM adsdb5.t_auth_user WHERE Fuid=\'%s\'",stUser.uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T1");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        return (-1);
    } else if (iRet != 0) {

        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/last_ip",stUser.last_ip,sizeof(stUser.last_ip));
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/last_ip",stUser.last_ip);

        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/last_time",stUser.last_time,sizeof(stUser.last_time));
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/last_time",stUser.last_time);

        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/transpwd_status",tmpbuf,sizeof(tmpbuf));
		adsxml_SetElement(g_xmlhandle,"/outbuf/root/transpwd_status",tmpbuf);

        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/truename_status",tmpbuf,sizeof(tmpbuf));
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/truename_status",tmpbuf);

        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/card_status",tmpbuf,sizeof(tmpbuf));
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/card_status",tmpbuf);
		iStatus = atoi(tmpbuf);
		if(iStatus == 1){
			adsxml_GetElement(g_xmlhandle,"/ret/root/T1/card_no",stUser.card_no,sizeof(stUser.card_no));
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/card_no",stUser.card_no);
		}	

        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/email_status",tmpbuf,sizeof(tmpbuf));
		adsxml_SetElement(g_xmlhandle,"/outbuf/root/email_status",tmpbuf);
		iStatus = atoi(tmpbuf);
		if(iStatus == 1){
            adsxml_GetElement(g_xmlhandle,"/ret/root/T1/email",stUser.email,sizeof(stUser.email));
            adsxml_SetElement(g_xmlhandle,"/outbuf/root/email",stUser.email);
        }   

        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/mobile_status",tmpbuf,sizeof(tmpbuf));
		adsxml_SetElement(g_xmlhandle,"/outbuf/root/mobile_status",tmpbuf);
		iStatus = atoi(tmpbuf);
        if(iStatus == 1){
            adsxml_GetElement(g_xmlhandle,"/ret/root/T1/mobile",stUser.mobile,sizeof(stUser.mobile));
            adsxml_SetElement(g_xmlhandle,"/outbuf/root/mobile",stUser.mobile);
        }  

        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/answer_status",tmpbuf,sizeof(tmpbuf));
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/answer_status",tmpbuf);
        
        // Modify By WangYi 2016-12-7    
        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/cmer_status",tmpbuf,sizeof(tmpbuf));
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/cmer_status",tmpbuf);
      
		adsxml_SetElement(g_xmlhandle,"/outbuf/root/name",uin);
    } 
	
	snprintf(sql,sizeof(sql),"SELECT Fid_no FROM adsdb5.t_auth_user_id WHERE Fuid=\'%s\'",stUser.uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户身份证信息失败");
        err_msg("[%s:%d] 查询用户身份证信息失败 uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        return (-1);
    }

	strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户身份证信息失败");
        err_msg("[%s:%d] 查询用户身份证信息失败  uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        return (-1);
    } else if (iRet != 0) {
		adsxml_GetElement(g_xmlhandle,"/ret/root/T2/id_no",tmpbuf,sizeof(tmpbuf));
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/id_no",tmpbuf);
	}

	/*
	snprintf(sql,sizeof(sql),"SELECT Freal_name FROM adsdb5.t_auth_real_name WHERE Fuid=\'%s\'",stUser.uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户实名信息失败");
        err_msg("[%s:%d] 查询用户实名信息失败 uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户实名信息失败");
        err_msg("[%s:%d] 查询用户实名信息失败  uin[%s] uid[%s]",
                __FILE__,__LINE__,uin,stUser.uid);
        return (-1);
    } else if (iRet != 0) {
        adsxml_GetElement(g_xmlhandle,"/ret/root/real_name",tmpbuf,sizeof(tmpbuf));
        adsxml_SetElement(g_xmlhandle,"/outbuf/root/real_name",tmpbuf);
    }
	*/
    adsxml_SetElement(g_xmlhandle,"/outbuf/root/ret_num",countbuf);

    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: auth_modify_email
 *      Desc: 第116号-修改邮箱
 *      Auth: Jerry
 *      Date: 2015-04-13
 *-----------------------------------------------------------------------*/
short auth_modify_email()
{
    char tmpbuf[128];
    int  iRet;
    char name[25+1];
    char email[64+1];
    char sEmailBak[128+1];
    char sVericode[6+1];
    char sOldEmail[64+1];

    struct ST_AUTH_USER stUser;

    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(name,0x00,sizeof(name));
    memset(email,0x00,sizeof(email));
    memset(sOldEmail,0x00,sizeof(sOldEmail));
    memset(sVericode,0x00,sizeof(sVericode));
    memset(&stUser,0x00,sizeof(stUser));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/name",name,sizeof(name));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/email",email,sizeof(email));

    if (strlen(name) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入用户名");
        err_msg("[%s:%d] 用户名为空",__FILE__,__LINE__);
        return (-1);
    }  

    if (strlen(email) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入用户邮箱");
        err_msg("[%s:%d] 用户名为空",__FILE__,__LINE__);
        return (-1);
    }  

    if(0 != CommAuthGetUidByName(name,stUser.uid))
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
        strcpy(g_hostio.pub_errmsg,"该用户名未注册");
        err_msg("[%s:%d] 该用户名未注册 [%s]",__FILE__,__LINE__,name);
        return (-1);
    }

    begin_trans();

	snprintf(sql,sizeof(sql),"SELECT Femail_status " \
            "FROM adsdb5.t_auth_user WHERE Fuid=\'%s\' FOR UPDATE",stUser.uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 name[%s] uid[%s]",
                __FILE__,__LINE__,name,stUser.uid);
        rollback_trans();
        return (-1);
    } 

    strcpy(tmpbuf,"/ret/root/T1");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 name=[%s] uid[%s]",
                __FILE__,__LINE__,name,stUser.uid);
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_QUERY_NO_RECORD);
        strcpy(g_hostio.pub_errmsg,"此用户注册信息不存在");
        err_msg("[%s:%d] 用户注册信息不存在 name[%s] uid[%s]",
                __FILE__,__LINE__,name,stUser.uid);
        rollback_trans();
        return (-1);
    }
    else{
        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/email_status",tmpbuf,sizeof(tmpbuf));
		stUser.email_status = atoi(tmpbuf);
		if(stUser.email_status != STATUS_BAND)
		{
				strcpy(g_hostio.pub_errcode,ERR_AUTH_EMAIL_STATUS);
				strcpy(g_hostio.pub_errmsg,"您未绑定邮箱，请返回");
				err_msg("[%s:%d] 用户未绑定邮箱 name[%s] uid[%s]",
								__FILE__,__LINE__,name,stUser.uid);
				rollback_trans();
				return (-1);
		}
        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/email",sOldEmail,sizeof(sOldEmail));
        snprintf(sEmailBak,sizeof(sEmailBak),"%s",sOldEmail);
		stUser.email_status = STATUS_BAND;
        snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET \
                Femail = \'%s\', \
                Femail_status = %d, \
                Fmodify_time  = NOW() \
                WHERE Fuid = \'%s\'",
                email,
				stUser.email_status,
                stUser.uid);

        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
            strcpy(g_hostio.pub_errmsg,"更新用户信息失败");
            err_msg("[%s:%d] 更新用户注册信息失败"
                    "name=[%s] uid=[%s] ",
                    __FILE__,__LINE__,name,stUser.uid);
            rollback_trans();
            return (-1);
        }
    }

    snprintf(sql,sizeof(sql),"SELECT Fuid,Femail,Femail_bak FROM adsdb5.t_auth_user_email \
            WHERE Femail= \'%s\'",email);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户邮箱信息失败");
        err_msg("[%s:%d] 获取用户邮箱信息失败 email=[%s]",
                __FILE__,__LINE__,email);
        rollback_trans();
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if(iRet == -1){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户邮箱信息失败");
        err_msg("[%s:%d] 获取用户邮箱信息失败 email=[%s]",
                __FILE__,__LINE__,email);
        rollback_trans();
        return (-1);
    }else if(iRet != 0){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_QUERY_HAS_RECORD);
        strcpy(g_hostio.pub_errmsg,"该邮箱已被绑定，请返回");
        err_msg("[%s:%d] 该邮箱已被绑定 email=[%s]",
                __FILE__,__LINE__,email);
        rollback_trans();
        return (-1);
    }else {

        snprintf(sql,sizeof(sql),"DELETE FROM adsdb5.t_auth_user_email \
                WHERE Femail = '\%s\'",sOldEmail);    

            iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            strcpy(g_hostio.pub_errmsg,"删除用户邮箱信息失败");
            err_msg("[%s:%d] 删除用户邮箱信息失败 name=[%s],old_email=[%s]",
                    __FILE__,__LINE__,name,sOldEmail);

            rollback_trans();
            return (-1);
        }

        snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_user_email SET \
                Femail= \'%s\', Fuid  = \'%s\', Femail_bak = \'%s\',Fcreate_time  = NOW()",
                email,stUser.uid,sEmailBak);

        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
            strcpy(g_hostio.pub_errmsg,"新增用户邮箱信息失败");
            err_msg("[%s:%d] 新增用户邮箱信息失败 name=[%s],email=[%s]",
                    __FILE__,__LINE__,name,email);

            rollback_trans();
            return (-1);
        }
    }

    commit_trans();
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: auth_get_photo_vericode
 *      Desc: 第117号-生成图片验证码
 *      Auth: Jerry
 *      Date: 2015-04-13
 *-----------------------------------------------------------------------*/
short auth_get_photo_vericode()
{
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: auth_check_phone_vericode
 *      Desc: 第119号-手机验证码校验
 *      Auth: Jerry
 *      Date: 2015-04-13
 *-----------------------------------------------------------------------*/
short auth_check_phone_vericode()
{
    char tmpbuf[64];
    char sVericode[6+1];
	char uin[64+1];
	char uid[10+1];
    int iRet;
    int iSecs;
    int iDays;
    char sTmpTime[24+1];
    char sCurrentTime[24+1];
    char sBeginDays[8+1];
    char sEndDays[8+1];
    struct ST_AUTH_USER stUser;
    struct ST_AUTH_USER_VERICODE stUserVericode;

    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(uin,0x00,sizeof(uin));
    memset(uid,0x00,sizeof(uid));
    memset(sVericode,0x00,sizeof(sVericode));
    memset(sTmpTime,0x00,sizeof(sTmpTime));
    memset(sCurrentTime,0x00,sizeof(sCurrentTime));
    memset(sBeginDays,0x00,sizeof(sBeginDays));
    memset(sEndDays,0x00,sizeof(sEndDays));
    memset(&stUser,0x00,sizeof(struct ST_AUTH_USER));
    memset(&stUserVericode,0x00,sizeof(struct ST_AUTH_USER_VERICODE));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/uin",uin,sizeof(uin));
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/verify_code",sVericode,sizeof(sVericode));

    /*元素判断*/
	 if ( strlen(uin) == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
        strcpy(g_hostio.pub_errmsg,"用户登录名为空");
        err_msg("[%s:%d] 用户登录名不允许为空",__FILE__,__LINE__);
        return (-1);
    }

    if (strlen(sVericode) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"请输入手机验证码");
        err_msg("[%s:%d] 手机验证码为空",__FILE__,__LINE__);
        return (-1);
    }

    if(strstr(uin, "@"))   /*email 登陆*/
    {
        if(0!=CommAuthGetUidByEmail(uin,uid))
        {
               strcpy(g_hostio.pub_errcode,ERR_AUTH_ERR_ELEM);
               strcpy(g_hostio.pub_errmsg,"该邮箱名未注册" );
               err_msg("[%s:%d] 该邮箱名未注册 [%s]",__FILE__,__LINE__,uin);
               return (-1);
        }
    }
    else if(ads_isnum(uin)) /*手机号登陆*/
    {
        if(0!=CommAuthGetUidByMobile(uin,uid))
        {
               strcpy(g_hostio.pub_errcode,ERR_AUTH_ERR_ELEM);
               strcpy(g_hostio.pub_errmsg,"该手机号未注册");
               err_msg("[%s:%d] 该手机号未注册 [%s]",__FILE__,__LINE__,uin);
               return (-1);
        }
    }
    else /*用户名登陆*/
    {
        if(0!=CommAuthGetUidByName(uin,uid))
        {
               strcpy(g_hostio.pub_errcode,ERR_AUTH_ERR_ELEM);
               strcpy(g_hostio.pub_errmsg,"该用户名未注册");
               err_msg("[%s:%d] 该用户名未注册 [%s]",__FILE__,__LINE__,uin);
               return (-1);
        }
        /* ------ 先屏蔽这段信息，给其它用户登录使用
        else if(0!=memcmp(uin,"cdh_",4))
        {
               strcpy(g_hostio.pub_errcode,ERR_AUTH_ERR_ELEM);
               strcpy(g_hostio.pub_errmsg,"该用户名未注册");
               err_msg("[%s:%d] 该用户名未注册 [%s]",__FILE__,__LINE__,uin);
               return (-1);
        }
		else
		{
            strcpy(uid,"8888888888");
		}
        */
    }


    begin_trans();

	 snprintf(sql,sizeof(sql),"SELECT Fpwd,Fpwd_tran,Fname,Fmobile,Femail,Fcard_no," \
            "Fstate,Ftruename_status,Ftranspwd_status,Fmobile_status,Femail_status," \
            "Fcard_status,Flogin_status,Fanswer_status," \
            "Flast_fail_num,Flast_fail_min,Flast_fail_time," \
            "Flast_fail_ip,Flast_ip,Flast_time,Floading_ip,Floading_time " \
            "FROM adsdb5.t_auth_user WHERE Fuid=\'%s\' FOR UPDATE",uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 uin=[%s] uid[%s]",
                __FILE__,__LINE__,uin,uid);
        rollback_trans();
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T1");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败 uin=[%s] uid[%s]",
                __FILE__,__LINE__,uin,uid);
        rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
        err_msg("[%s:%d] 用户注册信息不存在 uin=[%s] uid[%s]",
                __FILE__,__LINE__,uin,uid);
        rollback_trans();
        return (-1);
    } 

    adsxml_GetElement(g_xmlhandle,"/ret/root/T1/mobile",stUser.mobile,sizeof(stUser.mobile));
    if(strlen(stUser.mobile) == 0){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_UNBIND_MOBILE);
        strcpy(g_hostio.pub_errmsg,"此账户未绑定手机号，验证码校验失败");
        err_msg("[%s:%d] 此账户未绑定手机号，验证码校验失败 uin=[%s] uid[%s]",
                __FILE__,__LINE__,uin,uid);
        rollback_trans();
        return (-1);
    }

    memcpy(stUserVericode.mobile,stUser.mobile,sizeof(stUserVericode.mobile));
    /* 查询手机验证码表 */
    snprintf(sql,sizeof(sql),"SELECT Fuid,Fmobile,Ftotal,Fverify_code,Fstate, \
            Flast_fail_num,Flast_fail_min,Flast_fail_time,Flast_time \
            FROM adsdb5.t_auth_user_vericode \
            WHERE Fmobile= \'%s\' AND Fstate = 2 FOR UPDATE",stUserVericode.mobile);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取手机验证信息失败");
        err_msg("[%s:%d] 获取手机验证信息失败，手机号=[%s]",
                __FILE__,__LINE__,stUserVericode.mobile);
        rollback_trans();
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if(iRet == -1){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取手机验证信息失败");
        err_msg("[%s:%d] 获取手机验证信息失败，手机号=[%s]",
                __FILE__,__LINE__,stUserVericode.mobile);
        rollback_trans();
        return (-1);
    }
    else if(iRet == 0){
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"请发送手机验证码");
        err_msg("[%s:%d] 请发送手机验证码，手机号=[%s]",
                __FILE__,__LINE__,stUserVericode.mobile);
        rollback_trans();
        return (-1);
    }
    else{
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/verify_code",stUserVericode.verify_code,
                sizeof(stUserVericode.verify_code));
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/state",tmpbuf, sizeof(tmpbuf));
        stUserVericode.state = atoi(tmpbuf);

        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total",tmpbuf, sizeof(tmpbuf));
        stUserVericode.total = atoi(tmpbuf);
        stUserVericode.total++;

        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_fail_num",tmpbuf, sizeof(tmpbuf));
        stUserVericode.last_fail_num = atoi(tmpbuf);
        stUserVericode.last_fail_num++;

        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_fail_min",tmpbuf, sizeof(tmpbuf));
        stUserVericode.last_fail_min = atoi(tmpbuf);

        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_time",tmpbuf,sizeof(tmpbuf));
        ads_translate_date(tmpbuf,sTmpTime);
        ads_get_current_time(sCurrentTime);

        iSecs = ads_diff_sec(sTmpTime,sCurrentTime);

        snprintf(sBeginDays,sizeof(sBeginDays) - 1, "%08s", sTmpTime);
        snprintf(sEndDays,sizeof(sEndDays) - 1, "%08s", sCurrentTime);
        iDays = ads_diff_day(sBeginDays,sEndDays);
		err_msg("iDays = [%d]", iDays);

        if(strcmp(stUserVericode.verify_code,sVericode) == 0) {
            /* 检测用户输入验证码是否已过期，超过1天后输入，则认为已过期 */
            if(iDays > 0){
                stUserVericode.state =  VERICODE_EXPIRE;

                strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_EXPIRE);
                strcpy(g_hostio.pub_errmsg,"验证码已过期，请重新获取手机验证码");
                err_msg("[%s:%d] 验证码已过期,手机号 =[%s], "
                        "验证码=[%s],错误验证失败时间=[%s]",
                        __FILE__,__LINE__,stUserVericode.mobile,
                        sVericode,tmpbuf);

                snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user_vericode SET \
                        Fstate      = %d, \
                        Fmodify_time  = NOW() \
                        WHERE Fmobile = \'%s\' ",
                        stUserVericode.state,
                        stUserVericode.mobile
                    );

                iRet = adssql_query(sql,strlen(sql));
                if(iRet == -1) {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                    strcpy(g_hostio.pub_errmsg,"更新手机验证信息失败");
                    err_msg("[%s:%d] 更新手机验证信息失败", __FILE__,__LINE__);
                    rollback_trans();
                    return -1;
                }
                commit_trans();
                return 0;
            }
            else{
                stUserVericode.state = VERICODE_USED;

                err_msg("[%s:%d] 验证码输入正确,手机号 =[%s], "
                        "验证码=[%s],上次验证失败次数=[%d]",
                        __FILE__,__LINE__,stUserVericode.mobile,
                        sVericode,stUserVericode.last_fail_num);

                snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user_vericode SET \
                        Fuid      = \'%s\', \
                        Fstate      = %d, \
                        Fmodify_time  = NOW() \
                        WHERE Fmobile = \'%s\' ",
                        stUser.uid,
                        stUserVericode.state,
                        stUserVericode.mobile
                    );

                iRet = adssql_query(sql,strlen(sql));
                if(iRet == -1) {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                    strcpy(g_hostio.pub_errmsg,"更新手机验证信息失败");
                    err_msg("[%s:%d] 更新手机验证信息失败", __FILE__,__LINE__);
                    rollback_trans();
                    return -1;
                }
                commit_trans();
                return 0;
            }
        }
        else {
            /* 检查输入验证码错误次数 */
            if(stUserVericode.last_fail_num >= MAX_VERICODE_NUM){
                /* 次数超过10次，检查系统时间与上次验证失败时间的分钟数 */
                if(iSecs <= 3600) {
                    stUserVericode.last_fail_min = 3600 - iSecs;

                    err_msg("stUserVericode.last_fail_min = [%d]",
                            stUserVericode.last_fail_min);

                    strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_NUM);
                    strcpy(g_hostio.pub_errmsg,"验证码输入已经达到上限，"
                            "请在1小时后重试");
                    err_msg("[%s:%d] 输入验证码次数过多,手机号 =[%s], "
                            "错误次数=[%d]",
                            __FILE__,__LINE__,
                            stUserVericode.mobile,
                            stUserVericode.last_fail_num);
                }
                else{
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_NUM);
                    strcpy(g_hostio.pub_errmsg,"验证码输入频繁，请在24小时后重试");
                    err_msg("[%s:%d] 输入验证码次数过多,手机号 =[%s], "
                            "错误次数=[%d]",
                            __FILE__,__LINE__,
                            stUserVericode.mobile,
                            stUserVericode.last_fail_num);
                }
            }
            else if(stUserVericode.last_fail_num >= MAX_VERICODE_NUM / 3){
                if(iSecs <= 300){
                    stUserVericode.last_fail_min = 300 - iSecs;
                    err_msg("stUserVericode.last_fail_min = [%d]",
                            stUserVericode.last_fail_min);
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_VALUE);
                    strcpy(g_hostio.pub_errmsg,"输入验证码错误，请等待5分钟");
                    err_msg("[%s:%d] 输入验证码次数频繁,手机号 =[%s], "
                            "错误次数=[%d]",
                            __FILE__,__LINE__,
                            stUserVericode.mobile,
                            stUserVericode.last_fail_num);
                }
                else{
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_VALUE);
                    strcpy(g_hostio.pub_errmsg,"验证码输入频繁，请稍后重试");
                    err_msg("[%s:%d] 输入验证码次数频繁,手机号 =[%s], "
                            "错误次数=[%d]",
                            __FILE__,__LINE__,
                            stUserVericode.mobile,
                            stUserVericode.last_fail_num);
                }
            }
            else {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_VERICODE_VALUE);
                strcpy(g_hostio.pub_errmsg,"输入验证码错误");
                err_msg("[%s:%d] 输入验证码错误,手机号 =[%s], "
                        "错误验证码=[%s],错误次数=[%d]",
                        __FILE__,__LINE__,stUserVericode.mobile,sVericode,
                        stUserVericode.last_fail_num);
            }
            adsxml_GetElement(g_xmlhandle,"/ret/root/T2/last_time",
                    stUserVericode.last_fail_time,
                    sizeof(stUserVericode.last_fail_time));


            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user_vericode SET \
                    Flast_fail_num      = %d, \
                    Flast_fail_min      = %d, \
                    Flast_fail_time    = \'%s\', \
                    Flast_time    = NOW(), \
                    Fmodify_time  = NOW() \
                    WHERE Fmobile = \'%s\' ",
                    stUserVericode.last_fail_num,
                    stUserVericode.last_fail_min,
                    stUserVericode.last_fail_time,
                    stUserVericode.mobile
                );

            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1) {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
                strcpy(g_hostio.pub_errmsg,"更新手机验证信息失败");
                err_msg("[%s:%d] 更新手机验证信息失败", __FILE__,__LINE__);
                rollback_trans();
                return -1;
            }

            commit_trans();
            return 0;
        }        
    }
    commit_trans();
    return 0;
}

short auth_App_user_Login()
{
    char tmpbuf[128];
    char name[128];
	char uid[10+1];
    char pwd_cgi[64+1];
    char pwd_open[64+1];
    char pwd_ads[64+1];
	char pwd_data[64+1];
	char factory[128+1];
	char cState[1+1];
	int  state;
    int  iRet;
    char sTmpTime[24+1];
   
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(name);
	F_CLR_MEM(pwd_cgi);
	F_CLR_MEM(pwd_data);
	F_CLR_MEM(uid);
   
	F_GET_XML_CGI(name,name);
	F_GET_XML_CGI(pwd,pwd_cgi);

	F_CHECK_PUT(name,"用户名",ERR_AUTH_NO_ELEM);
    F_CHECK_PUT(pwd_cgi,"密码",ERR_AUTH_NO_ELEM);

    /* 开启事务 */
    begin_trans();

	snprintf(sql,sizeof(sql),"SELECT Fuid,Fname,Fpwd,Factory,Fstate " \
            "FROM adsdb5.t_app_user WHERE Fname=\'%s\' FOR UPDATE",name);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 name[%s]",
                __FILE__,__LINE__,name);
        rollback_trans();
        return (-1);
    }
	strcpy(tmpbuf,"/ret/root");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 name[%s]",
                __FILE__,__LINE__,name);
        rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
        err_msg("[%s:%d] 用户登录信息不存在 name[%s]",
                __FILE__,__LINE__,name);
        rollback_trans();
        return (-1);
    } else {

		F_GET_XML("/ret/root/state",tmpbuf);
        state = atoi(tmpbuf);
		if(state == 2)
		{
			strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_FREEZE);
			strcpy(g_hostio.pub_errmsg,"该用户被冻结");
			err_msg("[%s:%d] 该用户被冻结 name[%s]",
                __FILE__,__LINE__,name);
			rollback_trans();
			return (-1);
		}

		F_GET_XML("/ret/root/pwd",pwd_data);
		F_GET_XML("/ret/root/actory",factory);
		F_GET_XML("/ret/root/uid",uid);

		err_msg("[%s:%d] uid = ", __FILE__,__LINE__,uid);
        memset(pwd_open,0x00,sizeof(pwd_open));
        memset(pwd_ads,0x00,sizeof(pwd_ads));
        ads_des_idstr_see("D",0,pwd_cgi,strlen(pwd_cgi),pwd_open);
        ads_des_idstr_see("E",10,pwd_open,strlen(pwd_open),pwd_ads);
		err_msg("pwd_cgi=[%s] pwd_open=[%s] pwd_ads=[%s],stUser.pwd=[%s]",pwd_cgi,pwd_open,pwd_ads,pwd_data);
        if(strcmp(pwd_data, pwd_ads) == 0) 
		{
			F_SET_XML("/outbuf/root/uid",uid);
			F_SET_XML("/outbuf/root/factory",factory);

			sprintf(cState,"%d",state);
			F_SET_XML("/outbuf/root/state",cState);
 
        }
        else
		{
			strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_FREEZE);
			strcpy(g_hostio.pub_errmsg,"密码错误");
			err_msg("[%s:%d] 密码错误 正确:pwd_data[%s],pwd_ads[%s]",
                __FILE__,__LINE__,pwd_data,pwd_ads);
			rollback_trans();
			return (-1);
        }
	}

    commit_trans();
	return 0;
}


short auth_App_user_Create()
{
    char tmpbuf[128];
    char name[128];
    char pwd_cgi[64+1];
    char pwd_open[64+1];
    char pwd_ads[64+1];
	char pwd_data[64+1];
	char factory[128+1];
	char factory_id[16+1];
	char repwd_cgi[64+1];
	char uid[10+1];
    int  iRet;
    char sTmpTime[24+1];
   
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(name);
	F_CLR_MEM(pwd_cgi);
	F_CLR_MEM(pwd_data);
	F_CLR_MEM(repwd_cgi);
	F_CLR_MEM(factory);
	F_CLR_MEM(factory_id);
	F_CLR_MEM(uid);
   
	F_GET_XML_CGI(name,name);
	F_GET_XML_CGI(pwd,pwd_cgi);
	F_GET_XML_CGI(pwd_repeat,repwd_cgi);
	F_GET_XML_CGI(factory,factory);
	F_GET_XML_CGI(factory_id,factory_id);

	F_CHECK_PUT(name,"用户名",ERR_AUTH_NO_ELEM);
    F_CHECK_PUT(pwd_cgi,"密码",ERR_AUTH_NO_ELEM);
	F_CHECK_PUT(repwd_cgi,"重复密码",ERR_AUTH_NO_ELEM);
	F_CHECK_PUT(factory_id,"工厂ID",ERR_AUTH_NO_ELEM);

	if(strcmp(pwd_cgi,repwd_cgi) != 0)
	{
		strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
		strcpy(g_hostio.pub_errmsg,"两次输入密码不一致");
		err_msg("[%s:%d] 两次输入密码不一致",__FILE__,__LINE__);
		return (-1);
	}

	ads_des_idstr_see("D",0,pwd_cgi,strlen(pwd_cgi),pwd_open);
	ads_des_idstr_see("E",10,pwd_open,strlen(pwd_open),pwd_ads);
	strcpy(pwd_data,pwd_ads);

	/*用户名检查*/
	if(ads_isnum(name))
	{
		strcpy(g_hostio.pub_errcode,ERR_AUTH_ERR_ELEM);
		strcpy(g_hostio.pub_errmsg,"用户名不能全数字");
		err_msg("[%s:%d] 用户名不能全数字",__FILE__,__LINE__);
		return -1;
	}
    if(0 == CommAppAuthGetUidByName(name))
	{
		strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
		strcpy(g_hostio.pub_errmsg,"该用户名已被注册");
		err_msg("[%s:%d] 该用户名已注册 [%s]",__FILE__,__LINE__,name);
	}
	/*获取工厂名称*/
	if(0 != CommGetFactoryById(factory_id,factory))
	{
		strcpy(g_hostio.pub_errcode,ERR_AUTH_UIN_EXIST);
		strcpy(g_hostio.pub_errmsg,"获取工厂名称失败");
		err_msg("[%s:%d] 获取工厂名称失败 factory_id[%s]",__FILE__,__LINE__,factory_id);
	}

	/*生成uid*/
	snprintf(uid,sizeof(uid),"8%09d",ads_get_seq(2, 1));

	begin_trans();
	/* 增加App用户*/
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_app_user SET \
			Fuid          = \'%s\', \
            Fpwd          = \'%s\', \
            Factory       = \'%s\', \
			Factory_id       = \'%s\', \
            Fname         = \'%s\', \
			Fstate        = 1, \
			Fcreate_time  = NOW(), \
			Fmodify_time  = NOW()",
			uid,pwd_data,factory,factory_id,name);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"新增APP用户失败");
		err_msg("[%s:%d] 用户失败 name=[%s]",
			__FILE__,__LINE__,name);
		rollback_trans();
		return (-1);
	}

    commit_trans();
	return 0;
}


short auth_App_update_state()
{
	char uid[10+1];
	char tmpbuf[128];
	int  iRet,dataState;
	int state=0;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(uid);

	F_GET_XML_CGI(app_uid,uid);
	F_GET_XML_CGI(update_state,tmpbuf);
	state = atoi(tmpbuf);

	F_CHECK_PUT(uid,"app_uid",ERR_AUTH_NO_ELEM);
    if(state == 0)
	{
		strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_ELEM);
		strcpy(g_hostio.pub_errmsg,"更新状态字段缺少");
		err_msg("[%s:%d] 更新状态字段缺少",__FILE__,__LINE__);
		return (-1);
	}

	memset(tmpbuf,0x00,sizeof(tmpbuf));
	begin_trans();

	snprintf(sql,sizeof(sql),"SELECT Fuid,Fname,Fpwd,Factory,Fstate " \
            "FROM adsdb5.t_app_user WHERE Fuid=\'%s\' FOR UPDATE",uid);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 uid[%s]",
                __FILE__,__LINE__,uid);
        rollback_trans();
        return (-1);
    }
	strcpy(tmpbuf,"/ret/root");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户登录信息失败 uid[%s]",
                __FILE__,__LINE__,uid);
        rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"该用户注册信息不存在");
        err_msg("[%s:%d] 用户登录信息不存在 uid[%s]",
                __FILE__,__LINE__,uid);
        rollback_trans();
        return (-1);
    } else {
		F_GET_XML("/ret/root/state",tmpbuf);
        dataState = atoi(tmpbuf);
		if(dataState == state)
		{
			strcpy(g_hostio.pub_errcode,ERR_AUTH_USER_STATE);
			strcpy(g_hostio.pub_errmsg,"该用户状态已更新");
			err_msg("[%s:%d] 该用户状态已更新 uid[%s]",
					__FILE__,__LINE__,uid);
			rollback_trans();
			return (-1);
		}

		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_app_user SET " \
			"Fstate=%d WHERE Fuid=\'%s\' ",state,uid);

		iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_UPDATE);
            strcpy(g_hostio.pub_errmsg,"更新APP用户状态失败");
            err_msg("[%s:%d] 用户状态失败", __FILE__,__LINE__);
            rollback_trans();
            return -1;
        }
	}

    commit_trans();
	return 0;
}

