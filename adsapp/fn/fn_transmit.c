#include "ads_head.h"
#include "fn_transmit.h"
#include "fn_all.h"
#include "err_transmit.h"
#include "comm_adsm.h"


short UpdateTestState()
{
	char tmpbuf[128];
	char error_desc[256+1];
	char solve[512+1];
	int code = 0;
	int iRet;

	F_CLR_MEM(error_desc);
	F_CLR_MEM(solve);
	F_CLR_MEM(tmpbuf);
	
	F_GET_XML_CGI(code,tmpbuf);
	code = atoi(tmpbuf);
	F_GET_XML_CGI(error_desc,error_desc);
	F_GET_XML_CGI(solve,solve);
	
	err_msg("[%s:%d] error_desc = [%d]!",__FILE__,__LINE__,error_desc);

	begin_trans();

	
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_test_update SET \
			Fcode          = %d ,\
			Ferror_desc    =\'%s\' ,\
			Fsolve         =\'%s\' ;",
			code,error_desc,solve);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"新增记录表失败");
		err_msg("[%s:%d] 新增生产表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}
	commit_trans();

	return 0;
}

int strTobcd(unsigned char* dest ,const char* src)
{
	int i;
	unsigned char hbit,lbit;
	int len = strlen(src);

	for(i = 0;i < len;i+=2)
	{
		hbit = (src[i] > '9')?((src[i]&0x0F)+9):(src[i]&0x0F);
		lbit = (src[i+1]>'9')?((src[i+1]&0x0F)+9):(src[i+1]&0x0F);
		dest[i/2]= (hbit << 4)|lbit;
	}
	return 0;
}

char* Hex2Str(const unsigned char *hex, char *str, int hLen)
{
	int i;
    if(hex == NULL || str == NULL)
    {
        return NULL;
    }

	memset(str,0,hLen*2+1);
	for (i=0; i<hLen; i++)
	{
		sprintf((char *)&str[i*2], "%02X", (unsigned char)hex[i]);
	}
	str[hLen*2]='\0';
	return str;
}
//200号函数开始
/*-----------------------------------------------------------------------
 * Function Name: trans_kms_dll
 *      Desc: 第200号-PAS系统转发处理
 *      Auth: leize
 *      Date: 2022-06-17
 *-----------------------------------------------------------------------*/

short trans_kms_dll()
{
	char tmpsafe[256];
    char context[4096];
	char p_buf_in[6144];
	char tmp_dataBuf[1024];
	char putBuf[4096];
	char p_buf_ref[6144];
	unsigned char hexContext[4096];
	int nSendKMS = 0;
	int nExtra = 0;
	struct timeval tv;
	fd_set rd;
	int nRet = 0;
	int nRecvLen = 0;

	memset(tmp_dataBuf,0x00,sizeof(tmp_dataBuf));
	memset(tmpsafe,0x00,sizeof(tmpsafe));
	memset(context,0x00,sizeof(context));
	memset(p_buf_in,0x00,sizeof(p_buf_in));
	memset(p_buf_ref,0x00,sizeof(p_buf_ref));
	memset(hexContext,0x00,sizeof(tmpsafe));
	memset(putBuf,0x00,sizeof(putBuf));

	adsxml_GetElement(g_xmlhandle,"/inbuf/root/safe_addr",tmpsafe,sizeof(tmpsafe));
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/context",context,sizeof(context));

	nSendKMS = strlen(context)/2;
	if(nSendKMS == 0)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"缺少转发数据");
        err_msg("[%s:%d] 缺少转发数据",__FILE__,__LINE__);
        return (-1);
	}
	if(strTobcd(hexContext,context) != 0)
	{
	    strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"转BCD码失败");
        err_msg("[%s:%d] 转BCD码失败",__FILE__,__LINE__);
        return (-1);
	}

	if (strlen(tmpsafe) == 0 )
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"转发渠道缺少");
        err_msg("[%s:%d] 转发渠道缺少",__FILE__,__LINE__);
        return (-1);
    }
	

	for(i=0;i<x_param->SAFE_count;i++)
	{
		if(strcmp(x_param->SAFE_ADDR[i].id,tmpsafe)==0)
		{
			if(ads_xconnect(x_param->SAFE_ADDR[i].ip,x_param->SAFE_ADDR[i].port,&g_kms_soket))
			{
				strcpy(g_hostio.pub_errcode,ERR_TRANS_CONN_KMS_FAIL);
				strcpy(g_hostio.pub_errmsg,"连接安全中心失败");
				err_msg("[%s:%d] Connect Safe server faile[%s,%d]", __FILE__,__LINE__,x_param->SAFE_ADDR[i].ip,x_param->SAFE_ADDR[i].port);
				return -1;
			}
			
			break;
		}

	}
	err_msg("[%s:%d g_kms_soket = %d",__FILE__,__LINE__,g_kms_soket);
	if(send(g_kms_soket,hexContext,nSendKMS,0)< nSendKMS)
	{
		err_msg("[%s:%d] Send to HOST error[%d]!",__FILE__,__LINE__,errno);
        close(g_kms_soket);
		return -1;
	}
	
	tv.tv_sec = 0;
    tv.tv_usec = 3000*1000;

	FD_ZERO(&rd);
    FD_SET(g_kms_soket, &rd);

	nRet = select(g_kms_soket+1,&rd,NULL,NULL,&tv);
	if(nRet > 0 )
	{
		nRecvLen = recv(g_kms_soket, p_buf_in, sizeof(p_buf_in), 0);
		if(nRecvLen < 1)
		{
			err_msg("[%s:%d] Receive from KMS error[%d]!",__FILE__,__LINE__,errno);
			close(g_kms_soket);
			return -1;
		}
	}
	else
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_RECV_ERROR);
		strcpy(g_hostio.pub_errmsg,"接收KMS超时");
		err_msg("[%s:%d] Receive from KMS timeout[%d]!",__FILE__,__LINE__,errno);
		return -1;
	}

	if(nRecvLen > 1100)//大包会断，再接收一次
	{
		tv.tv_sec = 0;
		tv.tv_usec = 1000*60;
		nRet = select(g_kms_soket+1,&rd,NULL,NULL,&tv);
		if(nRet > 0 )
		{
			err_msg("[%s:%d] Extra Receive from KMS !",__FILE__,__LINE__);
			nExtra = recv(g_kms_soket, tmp_dataBuf, sizeof(tmp_dataBuf), 0);
			if(nExtra > 0)
			{
				memcpy(p_buf_in+nRecvLen,tmp_dataBuf,nExtra);
				nRecvLen += nExtra;
			}
		}
	}

	err_msg("[%s:%d] Receive from KMS len[%d]!",__FILE__,__LINE__,nRecvLen);
	if(ads_asctohex(p_buf_in,nRecvLen,p_buf_ref,sizeof(p_buf_ref)) == 0 )
	{
		err_msg("[%s:%d] ads_asctohex error[%d]!",__FILE__,__LINE__,errno);
		close(g_kms_soket);
        return -1;
	}
	if(g_kms_soket > 0)
		close(g_kms_soket);
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/rebuf",p_buf_ref);

	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: trans_kms_dll
 *      Desc: 第201号-PAS系统MES结果上送处理
 *      Auth: leize
 *      Date: 2022-06-17
 *-----------------------------------------------------------------------*/
short record_log()
{
	char tmpbuf[128];
	char uid[10+1];
	char posSn[11+1];
	char log_id[16+1];
	char message[64];
	char cupID[64];
	char flashID[128+1];
	char IMEI[32+1];
	char macId[20];
	char days[11];
	char factory[64+1];
	char trans_id[17];
	char pos_name[16+1];
	char tu_sn[30+1];
	char order[16+1];
	char factory_id[16+1];
	int  result = 0;
	int  log_type = 0;
	int iRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(factory_id);
	F_CLR_MEM(uid);
	F_CLR_MEM(posSn);
	F_CLR_MEM(log_id);
	F_CLR_MEM(message);
	F_CLR_MEM(cupID);
	F_CLR_MEM(flashID);
	F_CLR_MEM(IMEI);
	F_CLR_MEM(macId);
	F_CLR_MEM(days);
	F_CLR_MEM(trans_id);
	F_CLR_MEM(factory);
	F_CLR_MEM(pos_name);
	F_CLR_MEM(tu_sn);
	F_CLR_MEM(order);

	F_GET_XML_CGI(uid,uid);
	F_GET_XML_CGI(sn,posSn);
	F_GET_XML_CGI(log_id,log_id);
	F_GET_XML_CGI(cpu_id,cupID);
	F_GET_XML_CGI(flash_id,flashID);
	F_GET_XML_CGI(imei,IMEI);
	F_GET_XML_CGI(mac_id,macId);
	F_GET_XML_CGI(pos_name,pos_name);
	F_GET_XML_CGI(tu_sn,tu_sn);
	F_GET_XML_CGI(order,order);
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/result",tmpbuf,sizeof(tmpbuf));
    result = atoi(tmpbuf);
	if(result != 0)
	{
		F_GET_XML_CGI(message,message);
		F_CHECK_PUT(message,"失败原因未填写",ERR_TRANS_NO_ELEM);
	}

	memset(tmpbuf,0x00,sizeof(tmpbuf));
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/log_type",tmpbuf,sizeof(tmpbuf));
	log_type = atoi(tmpbuf);
	if(log_type == 0)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"缺少日志类型");
        err_msg("[%s:%d] 缺少日志类型",__FILE__,__LINE__);
        return (-1);
	}

	F_CHECK_PUT(uid,"用户ID",ERR_TRANS_NO_ELEM);
    //F_CHECK_PUT(posSn,"机身号",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(log_id,"日志ID",ERR_TRANS_NO_ELEM);

	begin_trans();

	//查询uid所属工厂
	snprintf(sql,sizeof(sql),"SELECT Factory ,Factory_id " \
            "FROM adsdb5.t_app_user WHERE Fuid=\'%s\'",uid);
	iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户注册信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败uid[%s]",
                __FILE__,__LINE__,uid);
        rollback_trans();
        return (-1);
    } 

	memset(tmpbuf,0x00,sizeof(tmpbuf));
    strcpy(tmpbuf,"/ret/root/T1");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
	if (iRet == -1) 
	{
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取APP用户信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败uid[%s]",
			__FILE__,__LINE__,uid);
        return (-1);
    } else if (iRet == 0) 
	{
        strcpy(g_hostio.pub_errcode,ERR_TRANS_APP_USER_NO_RECORD);
        strcpy(g_hostio.pub_errmsg,"此APP用户信息不存在");
        err_msg("[%s:%d] 用户注册信息不存在 uid[%s]",
                __FILE__,__LINE__,uid);
        rollback_trans();
        return (-1);
    }
	else
	{
		adsxml_GetElement(g_xmlhandle,"/ret/root/T1/actory",factory,sizeof(factory));
		adsxml_GetElement(g_xmlhandle,"/ret/root/T1/actory_id",factory_id,sizeof(factory_id));
	}

	ads_getdate(days);
    //申请生成流水号 
    snprintf(trans_id,sizeof(trans_id),"%08s%08d",days,ads_get_seq(11, 1)); 
	err_msg("[%s:%d] trans_id = [%s]",__FILE__,__LINE__,trans_id);
	// 入生产记录表
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_log_record SET \
			Fapp_uid          = \'%s\', \
            Fpos_sn          = \'%s\', \
            Flog_id       = \'%s\', \
            Fresult         = %d, \
			Fmessage         = \'%s\', \
			Fcpu_id         = \'%s\', \
			Flash_id         = \'%s\', \
			Fmac_id         = \'%s\', \
			Fimei         = \'%s\', \
			Flog_type         = %d, \
			Forder         = \'%s\', \
			Fpos_name         = \'%s\', \
			Ftu_sn         = \'%s\', \
			Factory         = \'%s\', \
			Factory_id         = \'%s\', \
			Fid         = \'%s\', \
			Fcreate_time  = NOW()",
			uid,posSn,log_id,result,message,cupID,flashID,macId,IMEI,log_type,order,pos_name,tu_sn,factory,factory_id,trans_id);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"新增生产记录表失败");
		err_msg("[%s:%d] 新增生产记录表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}
	commit_trans();

	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: save_dll_file
 *      Desc: 第202号-保存DLL文件
 *      Auth: leize
 *      Date: 2022-06-17
 *-----------------------------------------------------------------------*/
short save_dll_file()
{
	char tmpbuf[128];
	char fileDownPath[128];
	char uidFileName[40+1];
	char szFileName[32+1];
	char version[10];
	char record_id[10+1];
	char reMark[64+1];
	char md5value[32+1];
	int nSize = 0;
	int nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(record_id);
	F_CLR_MEM(fileDownPath);
	F_CLR_MEM(uidFileName);
	F_CLR_MEM(szFileName);
	F_CLR_MEM(version);
	F_CLR_MEM(reMark);
	F_CLR_MEM(md5value);

	F_GET_XML_CGI(file_donwn_path,fileDownPath);
	F_GET_XML_CGI(szFileName,szFileName);
	F_GET_XML_CGI(version,version);
	F_GET_XML_CGI(remark,reMark);
	F_GET_XML_CGI(md5value,md5value);
	F_GET_XML_CGI(size,tmpbuf);
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/file_name",uidFileName,sizeof(uidFileName));
	nSize = atoi(tmpbuf);

	F_CHECK_PUT(fileDownPath,"文件下载路径",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(uidFileName,"文件唯一名称",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(szFileName,"文件名称",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(version,"版本号",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(md5value,"MD5值",ERR_TRANS_NO_ELEM);

	begin_trans();

	//查文件名跟版本号，冲突就报错
	snprintf(sql,sizeof(sql),"SELECT Frecord_id,File_name,Fversion " \
            "FROM adsdb5.t_dynamic_record WHERE File_name=\'%s\' AND Fversion=\'%s\'",szFileName,version);
	nRet = adssql_query(sql,strlen(sql));
    if(nRet == -1) 
	{
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询动态库版本信息失败");
        err_msg("[%s:%d] 查询动态库版本信息失败sql[%s]",
                __FILE__,__LINE__,sql);
        rollback_trans();
        return (-1);
    }

	memset(tmpbuf,0x00,sizeof(tmpbuf));
	strcpy(tmpbuf,"/ret/root/T1");
    i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询动态库版本信息失败");
        err_msg("[%s:%d] 根据用户名查询UID失败", __FILE__,__LINE__);
        return (-1);
    }
    else if(i != 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_DLL_VERSION);
        strcpy(g_hostio.pub_errmsg,"版本信息已存在");
        err_msg("[%s:%d] 版本信息已存在 V[%s],name[%s]", __FILE__,__LINE__,version,szFileName);
        return (-1);
    }


    //申请生成流水号 
	snprintf(record_id,sizeof(record_id),"92%08d",ads_get_seq(21, 1));
	err_msg("[%s:%d] record_id = [%s],uidFileName = [%s]",__FILE__,__LINE__,record_id,uidFileName);

	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_dynamic_record SET \
			Frecord_id            = \'%s\', \
            File_name             = \'%s\', \
            Fversion              = \'%s\', \
            Fstate                = 1, \
			Fsize                 = \'%d\', \
			Fupload_time          = NOW(), \
			File_donwn_path       = \'%s\', \
			Fuid_filename         = \'%s\', \
			Frmark                = \'%s\', \
			File_md5                = \'%s\', \
			Fdownload_num         = 0 ;",
			record_id,szFileName,version,nSize,fileDownPath,uidFileName,reMark,md5value);
	nRet = adssql_query(sql,strlen(sql));
	if( nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入动态库记录表失败");
		err_msg("[%s:%d] 插入动态库记录表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}
	commit_trans();

	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: get_dll_path
 *      Desc: 第203号-下载dll文件
 *      Auth: leize
 *      Date: 2022-06-17
 *-----------------------------------------------------------------------*/
short get_dll_path()
{
	char tmpbuf[128];
	char tmp[128];
	char fileDownPath[128];
	char szFileName[32+1];
	char version[10];
	char record_id[10+1];
	int state;
	int nDownLoadNum = 0;
	int nSize = 0;
	int iRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(record_id);
	F_CLR_MEM(fileDownPath);
	F_CLR_MEM(szFileName);
	F_CLR_MEM(version);

	F_GET_XML_CGI(dll_id,record_id);

	F_CHECK_PUT(record_id,"文件ID",ERR_TRANS_NO_ELEM);

	begin_trans();

	snprintf(sql,sizeof(sql),"SELECT Frecord_id,File_name,Fversion,Fstate,Fsize,Fupload_time,File_donwn_path,Fdownload_num " \
            "FROM adsdb5.t_dynamic_record WHERE Frecord_id=\'%s\' FOR UPDATE",record_id);
	iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询动态库下载路径失败");
        err_msg("[%s:%d] 动态库下载路径失败record_id[%s]",
                __FILE__,__LINE__,record_id);
        rollback_trans();
        return (-1);
    } 

	memset(tmpbuf,0x00,sizeof(tmpbuf));
    strcpy(tmpbuf,"/ret/root/T1");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
	if (iRet == -1) 
	{
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取动态库下载路径失败");
        err_msg("[%s:%d] 获取动态库下载路径失败record_id[%s]",
                __FILE__,__LINE__,record_id);
        return (-1);
    } else if (iRet == 0) 
	{
        strcpy(g_hostio.pub_errcode,ERR_TRANS_APP_USER_NO_RECORD);
        strcpy(g_hostio.pub_errmsg,"此dll_id信息不存在");
        err_msg("[%s:%d] 用户注册信息不存在 record_id[%s]",
                __FILE__,__LINE__,record_id);
        rollback_trans();
        return (-1);
    }
	else
	{
		memset(tmp,0x00,sizeof(tmp));
		adsxml_GetElement(g_xmlhandle,"/ret/root/T1/state",tmp,sizeof(tmp));
		state = atoi(tmp);
		if(state != 1)
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_APP_USER_NO_RECORD);
			strcpy(g_hostio.pub_errmsg,"此文件禁止下载");
			err_msg("[%s:%d] 此文件禁止下载 record_id[%s]",
					__FILE__,__LINE__,record_id);
			rollback_trans();
		 return (-1);
		}

		memset(tmp,0x00,sizeof(tmp));
		adsxml_GetElement(g_xmlhandle,"/ret/root/T1/download_num",tmp,sizeof(tmp));
		nDownLoadNum = atoi(tmp);

		adsxml_GetElement(g_xmlhandle,"/ret/root/T1/ile_donwn_path",fileDownPath,sizeof(fileDownPath));
		adsxml_GetElement(g_xmlhandle,"/ret/root/T1/ile_name",szFileName,sizeof(szFileName));

		err_msg("[%s:%d] 文件路径fileDownPath[%s]",__FILE__,__LINE__,fileDownPath);

		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_dynamic_record SET Fdownload_num=%d " \
				"WHERE Frecord_id=\'%s\'",nDownLoadNum+1,record_id);
		iRet = adssql_query(sql,strlen(sql));
		if(iRet == -1) {
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
			strcpy(g_hostio.pub_errmsg,"更新下载次数失败");
			err_msg("[%s:%d] 更新下载次数失败record_id[%s]",
					__FILE__,__LINE__,record_id);
			rollback_trans();
			return (-1);
		}

		adsxml_SetElement(g_xmlhandle,"/outbuf/root/file_name",szFileName);
		adsxml_SetElement(g_xmlhandle,"/outbuf/root/file_down",fileDownPath);
	}
	commit_trans();
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: save_log_file
 *      Desc: 第204号-保存log路径
 *      Auth: leize
 *      Date: 2022-06-17
 *-----------------------------------------------------------------------*/
short save_log_file()
{
	char tmpbuf[128];
	char log_id[16+1];
	char log_path[125+1];
	char days[11];
	int  nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(log_id);
	F_CLR_MEM(log_path);
	F_CLR_MEM(days);

	F_GET_XML_CGI(log_path,log_path);

	F_CHECK_PUT(log_path,"日志文件路径",ERR_TRANS_NO_ELEM);
	begin_trans();

	ads_getdate(days);
    snprintf(log_id,sizeof(log_id),"%08s%08d",days,ads_get_seq(12, 1)); 

	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_log_path SET \
			Flog_id            = \'%s\', \
            Flog_path             = \'%s\', \
			Flog_source           =1, \
			Fupload_time          = NOW()",
			log_id,log_path);
	nRet = adssql_query(sql,strlen(sql));
	if( nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入日志路径表失败");
		err_msg("[%s:%d] 插入日志路径表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}
	F_SET_XML("/outbuf/root/log_id",log_id);
	commit_trans();

	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: create_factory
 *      Desc: 第205号-创建工厂
 *      Auth: leize
 *      Date: 2022-06-17
 *-----------------------------------------------------------------------*/
short create_factory()
{
	char tmpbuf[128];
	char factory_id[16+1];
	char factory_name[125+1];
	char days[11];
	char user[18+1];
	int  nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(factory_id);
	F_CLR_MEM(factory_name);
	F_CLR_MEM(days);
	F_CLR_MEM(user);

	F_GET_XML_CGI(factory_name,factory_name);
	F_GET_XML_CGI(user,user);

	F_CHECK_PUT(factory_name,"工厂名称",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(user,"录入人",ERR_TRANS_NO_ELEM);

	begin_trans();

	//查询名称是否存在
	snprintf(sql,sizeof(sql),"SELECT Factory_name  FROM adsdb5.t_auth_factory "
		"where Factory_name=\'%s\' FOR UPDATE",factory_name);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"根据工厂名称查询失败");
        err_msg("[%s:%d] 根据工厂名称失败 factory_name=[%s]", __FILE__,__LINE__,factory_name);
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i != 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"工厂名称已经存在");
        err_msg("[%s:%d] 工厂名称已经存在 name=[%s]", __FILE__,__LINE__,factory_name);

        return (-1);
    }

	ads_getdate(days);
    //申请生成流水号  
    snprintf(factory_id,sizeof(factory_id),"%08d",ads_get_seq(15, 1)); 

	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_auth_factory SET \
			Factory_id            = \'%s\', \
            Factory_name             = \'%s\', \
			Fstatus               =1,\
			Fuser             = \'%s\', \
			Fcreate_time          = NOW()",
			factory_id,factory_name,user);
	nRet = adssql_query(sql,strlen(sql));
	if( nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入工厂对应表失败");
		err_msg("[%s:%d] 插入工厂对应表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}
	F_SET_XML("/outbuf/root/factory_id",factory_id);
	commit_trans();

	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: create_factory
 *      Desc: 第206号-更新工厂状态
 *      Auth: leize
 *      Date: 2022-06-17
 *-----------------------------------------------------------------------*/
short Update_factory()
{
	char tmpbuf[128];
	char factory_id[16+1];
	int state = 0;
	int nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(factory_id);
	
	F_GET_XML_CGI(factory_id,factory_id);
	F_GET_XML_CGI(state,tmpbuf);
	state = atoi(tmpbuf);

	F_CHECK_PUT(factory_id,"工厂ID",ERR_TRANS_NO_ELEM);
	if(state == 0)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        sprintf(g_hostio.pub_errmsg,"工厂状态不能为空");
        err_msg("[%s:%d] 工厂状态不能为空", __FILE__,__LINE__);
        return (-1);
	}

	begin_trans();

	//查询名称是否存在
	snprintf(sql,sizeof(sql),"SELECT Factory_name,Fstatus  FROM adsdb5.t_auth_factory "
		"where Factory_id=\'%s\' FOR UPDATE",factory_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"根据工厂ID查询失败");
        err_msg("[%s:%d] 根据工厂名称失败 factory_id=[%s]", __FILE__,__LINE__,factory_id);
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"找不到工厂记录");
        err_msg("[%s:%d] 找不到工厂记录 factory_id=[%s]", __FILE__,__LINE__,factory_id);
        return (-1);
    }

	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_factory SET Fstatus=%d,Fmodify_time=NOW() " \
				"WHERE Factory_id=\'%s\'",state,factory_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"更新状态失败");
		err_msg("[%s:%d] 更新状态失败factory_id[%s]",
				__FILE__,__LINE__,factory_id);
		rollback_trans();
		return (-1);
	}
	commit_trans();
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: create_factory
 *      Desc: 第207号-修改工厂名称
 *      Auth: leize
 *      Date: 2022-06-17
 *-----------------------------------------------------------------------*/
short Modify_factory()
{
	char tmpbuf[128];
	char factory_id[16+1];
	char factory_name[128+1];
	int nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(factory_id);
	F_CLR_MEM(factory_name);
	
	F_GET_XML_CGI(factory_id,factory_id);
	F_GET_XML_CGI(name,factory_name);

	F_CHECK_PUT(factory_id,"工厂ID",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(factory_name,"工厂名称",ERR_TRANS_NO_ELEM);
	

	begin_trans();

	//查询名称是否存在
	snprintf(sql,sizeof(sql),"SELECT Factory_name,Fstatus  FROM adsdb5.t_auth_factory "
		"where Factory_id=\'%s\' FOR UPDATE",factory_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"根据工厂ID查询失败");
        err_msg("[%s:%d] 根据工厂ID查询失败 factory_id=[%s]", __FILE__,__LINE__,factory_id);
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"找不到工厂记录");
        err_msg("[%s:%d] 找不到工厂记录 factory_id=[%s]", __FILE__,__LINE__,factory_id);
        return (-1);
    }

	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_factory SET Factory_name=\'%s\',Fmodify_time=NOW() " \
				"WHERE Factory_id=\'%s\'",factory_name,factory_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"更新名称失败");
		err_msg("[%s:%d] 更新工厂名称失败factory_id[%s]",
				__FILE__,__LINE__,factory_id);
		rollback_trans();
		return (-1);
	}
	commit_trans();

	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: Update_dll_state
 *      Desc: 第208号-更新dll状态
 *      Auth: leize
 *      Date: 2022-06-17
 *-----------------------------------------------------------------------*/
short Update_dll_state()
{
	char tmpbuf[128];
	char dll_id[16+1];
	int state = 0;
	int nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(dll_id);
	
	F_GET_XML_CGI(dll_id,dll_id);
	F_GET_XML_CGI(state,tmpbuf);
	state = atoi(tmpbuf);

	F_CHECK_PUT(dll_id,"dll ID",ERR_TRANS_NO_ELEM);
	if(state == 0)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        sprintf(g_hostio.pub_errmsg,"工厂状态不能为空");
        err_msg("[%s:%d] 工厂状态不能为空", __FILE__,__LINE__);
        return (-1);
	}

	begin_trans();

	//查询名称是否存在
	snprintf(sql,sizeof(sql),"SELECT Frecord_id,Fversion,Fstate  FROM adsdb5.t_dynamic_record "
		"where Frecord_id=\'%s\' FOR UPDATE",dll_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"根据dll ID查询失败");
        err_msg("[%s:%d] 根据dll ID查询失败 dll_id=[%s]", __FILE__,__LINE__,dll_id);
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"找不到dll记录");
        err_msg("[%s:%d] 找不到工厂记录 dll_id=[%s]", __FILE__,__LINE__,dll_id);
        return (-1);
    }

	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_dynamic_record SET Fstate=%d " \
				"WHERE Frecord_id=\'%s\'",state,dll_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"更新状态失败");
		err_msg("[%s:%d] 更新状态失败dll_id[%s]",
				__FILE__,__LINE__,dll_id);
		rollback_trans();
		return (-1);
	}
	commit_trans();
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: Week_statis
 *      Desc: 第209号-周统计生产记录
 *      Auth: leize
 *      Date: 2022-06-17
 *-----------------------------------------------------------------------*/
short Week_statis()
{
	char tmpbuf[128];
	char create_time_beg[19+1];
	char create_time_end[19+1];
	int log_type = 0;
	int nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(create_time_beg);
	F_CLR_MEM(create_time_end);
	
	F_GET_XML_CGI(create_time_beg,create_time_beg);
	F_GET_XML_CGI(create_time_end,create_time_end);
	F_GET_XML_CGI(log_type,tmpbuf);
	log_type = atoi(tmpbuf);

	F_CHECK_PUT(create_time_beg,"开始时间",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(create_time_end,"结束时间",ERR_TRANS_NO_ELEM);
	if(log_type == 0)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        sprintf(g_hostio.pub_errmsg,"日志类型不能为空");
        err_msg("[%s:%d] 日志类型不能为空", __FILE__,__LINE__);
        return (-1);
	}
	commit_trans();
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: NormUploadLog
 *      Desc: 第210号-通用日志上传
 *      Auth: leize
 *      Date: 2023-12-17
 *-----------------------------------------------------------------------*/
 short NormUploadLog()
{
	char tmpbuf[256];
	char file_path[256];
	char stand_path[256];
	char customID[128];
	char minIO_path[256];
	char stand_minIO_path[256];
	char factory_id[16+1];
	char name[128];
	char posSn[32+1];
	char message[512];
	char cupID[64];
	char flashID[128+1];
	char IMEI[64+1];
	char iccid[128+1];
	char wifi_macid[128+1];
	char blue_macid[128+1];
	char eth_macid[128+1];
	char pos_name[16+1];
	char ass_pid[64+1];
	char pack_pid[64+1];
	char order[16+1];
	char cust_id[64+1];
	char cpusn[64+1];

	char factory[64+1];
	char trans_id[17];
	char log_id[16+1];
	char days[11];
	char assid[16+1];
	char successCount[16+1];

	int  result = 0;
	int  log_type = 0;
	int iRet;

	F_CLR_MEM(ass_pid);
	F_CLR_MEM(pack_pid);
	F_CLR_MEM(wifi_macid);
	F_CLR_MEM(blue_macid);
	F_CLR_MEM(eth_macid);
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(days);
	F_CLR_MEM(cust_id);
	F_CLR_MEM(file_path);
	F_CLR_MEM(stand_path);
	F_CLR_MEM(minIO_path);
	F_CLR_MEM(stand_minIO_path);
	F_CLR_MEM(factory_id);
	F_CLR_MEM(name);
	F_CLR_MEM(posSn);
	F_CLR_MEM(message);
	F_CLR_MEM(cupID);
	F_CLR_MEM(flashID);
	F_CLR_MEM(IMEI);
	F_CLR_MEM(iccid);
	F_CLR_MEM(factory);
	F_CLR_MEM(pos_name);
	F_CLR_MEM(order);
	F_CLR_MEM(log_id);
	F_CLR_MEM(cpusn);
	F_CLR_MEM(assid);
	F_CLR_MEM(successCount);

	F_GET_XML_CGI(file_path,file_path);
	F_GET_XML_CGI(stand_path,stand_path);
	F_GET_XML_CGI(cust_id,cust_id);
	F_GET_XML_CGI(minio_path,minIO_path);
	F_GET_XML_CGI(stand_minio_path,stand_minIO_path);
	F_GET_XML_CGI(factory_id,factory_id);
	F_GET_XML_CGI(name,name);//操作人
	F_GET_XML_CGI(sn,posSn);
	F_GET_XML_CGI(message,message);
	F_GET_XML_CGI(cpu_id,cupID);
	F_GET_XML_CGI(flash_id,flashID);
	F_GET_XML_CGI(imei,IMEI);
	F_GET_XML_CGI(iccid,iccid);
	F_GET_XML_CGI(wifi_macid,wifi_macid);
	F_GET_XML_CGI(blue_macid,blue_macid);
	F_GET_XML_CGI(eth_macid,eth_macid);
	F_GET_XML_CGI(pos_name,pos_name);
	
	F_GET_XML_CGI(pack_pid,pack_pid);
	F_GET_XML_CGI(ass_pid,ass_pid);
	F_GET_XML_CGI(order,order);
	F_GET_XML_CGI(cpusn,cpusn);
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/result",tmpbuf,sizeof(tmpbuf));
    result = atoi(tmpbuf);

	memset(tmpbuf,0x00,sizeof(tmpbuf));
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/log_type",tmpbuf,sizeof(tmpbuf));
	log_type = atoi(tmpbuf);

	F_CHECK_PUT(factory_id,"工厂ID",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(file_path,"文件路径",ERR_TRANS_NO_ELEM);

	begin_trans();

	//查询uid所属工厂
	snprintf(sql,sizeof(sql),"SELECT Factory_name ,Factory_id " \
            "FROM adsdb5.t_auth_factory WHERE Factory_id=\'%s\' AND (Fstatus=3 OR Fstatus=1)",factory_id);
	iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取工厂信息失败");
        err_msg("[%s:%d] 获取工厂信息失败factory_id[%s]",
                __FILE__,__LINE__,factory_id);
        return (-1);
    }


	strcpy(tmpbuf,"/ret/root/T1");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取工厂信息失败");
        err_msg("[%s:%d] 查询用户注册信息失败uid[%s]",__FILE__,__LINE__,factory_id);
        return (-1);
	} 
	else if (iRet == 0) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"工厂信息失败不存在");
        err_msg("[%s:%d] 工厂信息失败不存在 factory_id[%s]",
                __FILE__,__LINE__,factory_id);
        return (-1);
    } 
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/actory_name",factory,sizeof(factory));
	err_msg("[%s:%d] factory = [%s]",__FILE__,__LINE__,factory);

	//申请生成流水号 
	ads_getdate(days);
    snprintf(log_id,sizeof(log_id),"%08s%08d",days,ads_get_seq(12, 1)); 
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_log_path SET \
			Flog_id               = \'%s\', \
            Flog_path             = \'%s\', \
			Flog_minio_path       = \'%s\', \
			Flog_source           =2, \
			Fupload_time          = NOW()",
			log_id,file_path,minIO_path);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入日志路径表失败");
		err_msg("[%s:%d] 插入日志路径表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}

	//插入标准日志表
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_stand_log_path SET \
			Flog_id               = \'%s\', \
            Flog_path             = \'%s\', \
			Flog_minio_path       = \'%s\', \
			Flog_source           =2, \
			Fupload_time          = NOW()",
			log_id,stand_path,stand_minIO_path);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入标准日志表失败");
		err_msg("[%s:%d] 插入标准日志表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}

	//如果(log_type =1)且cpusn不为0
	if(log_type == 1)
	{
		//优先用组装PID查询，如果没有就用包装PID，最后用cpusn
		if(strlen(ass_pid)!=0)
		{
			snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_log_record SET Fpos_sn = \'%s\' WHERE Fass_pid=\'%s\' ",posSn,ass_pid);
			iRet = adssql_query(sql,strlen(sql));
			if( iRet == -1)
				err_msg("[%s:%d] 更新关联记录失败-PID失败",__FILE__,__LINE__);
			
		}
		if(strlen(pack_pid)!=0)
		{
			snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_log_record SET Fpos_sn = \'%s\' WHERE Fpack_pid=\'%s\' ",posSn,pack_pid);
			iRet = adssql_query(sql,strlen(sql));
			if( iRet == -1)
				err_msg("[%s:%d] 更新关联记录失败-pack-PID失败",__FILE__,__LINE__);
			
		}
		if(strlen(cpusn) != 0)
		{
			snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_log_record SET Fpos_sn = \'%s\' WHERE Fcpusn=\'%s\' ",posSn,cpusn);
			iRet = adssql_query(sql,strlen(sql));
			if( iRet == -1)
				err_msg("[%s:%d] 更新关联记录失败-CPUSN失败",__FILE__,__LINE__);
			
		}
	}
	
	ads_getdate(days);
    //申请流水
    snprintf(trans_id,sizeof(trans_id),"%08s%08d",days,ads_get_seq(11, 1)); 
	err_msg("[%s:%d] trans_id = [%s]",__FILE__,__LINE__,trans_id);
	// 插入日志记录表
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_log_record SET \
			Fapp_uid          = '9000000000', \
			Foperator         = \'%s\', \
            Fpos_sn           = \'%s\', \
			Fcust_id          = \'%s\', \
            Flog_id           = \'%s\', \
            Fresult           = %d, \
			Fmessage          = \'%s\', \
			Fcpu_id           = \'%s\', \
			Flash_id          = \'%s\', \
			Fwifi_macid       = \'%s\', \
			Fblue_macid       = \'%s\', \
			Feth_macid        = \'%s\', \
			Fimei             = \'%s\', \
			Ficcid            = \'%s\', \
			Flog_type         = %d, \
			Forder            = \'%s\', \
			Fpos_name         = \'%s\', \
			Fass_pid          = \'%s\', \
			Fpack_pid         = \'%s\', \
			Fcpusn            = \'%s\', \
			Factory           = \'%s\', \
			Factory_id        = \'%s\', \
			Fid         = \'%s\', \
			Fcreate_time  = NOW()",
			name,posSn,cust_id,log_id,result,message,cupID,flashID,wifi_macid,blue_macid,eth_macid,IMEI,iccid,log_type,order,pos_name,ass_pid,pack_pid,cpusn,factory,factory_id,trans_id);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入日志记录表失败");
		err_msg("[%s:%d] 插入日志记录表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}

	//更新总数表
	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_record_total SET Ftotal = Ftotal + 1, Fdatatime = NOW()");
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"更新记录总数表失败");
		err_msg("[%s:%d] 更新记录总数表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}

	//根据订单号去t_produce_change 查询是否创建了订单，如果没有返回需要创建，目前仅限 组装数据
	if(log_type==2&&result==0)//组装
	{
		if(strlen(order)!=0)
		{
			snprintf(sql,sizeof(sql),"SELECT Fid FROM adsdb5.t_produce_change WHERE Forder_id=\'%s\' ",order);
			adssql_query(sql,strlen(sql));
			strcpy(tmpbuf,"/ret/root/T4");
    		iRet = adssql_fetch_resultxml_delF(tmpbuf);
			if(iRet == -1)
			{
				//不处理
			}
			else if(iRet == 0)//说明没有记录需要建单
			{
				adsxml_SetElement(g_xmlhandle,"/outbuf/root/is_create","1");
				adsxml_SetElement(g_xmlhandle,"/outbuf/root/factory",factory);
			}
			else
			{
				adsxml_GetElement(g_xmlhandle,"/ret/root/T4/id",successCount,sizeof(successCount));
				err_msg("[%s:%d] successCount = [%s]",__FILE__,__LINE__,successCount);
				//更新个数
				snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_produce_change SET Forder_num = Forder_num + 1,Fcreate_time=DATE(NOW())  where Fid = %s",successCount);
				adssql_query(sql,strlen(sql));
			}
			
		}
	}

	//更新7天表
	if(log_type == 0)//下防切
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_production_data SET Fdown_enc = Fdown_enc + 1 where Fdate = CURDATE() ");
	else if(log_type == 1&&result==0)//下机身号
	{

		//过滤掉重复下载
		snprintf(sql,sizeof(sql),"SELECT COUNT(*) AS Fcount FROM adsdb5.t_log_record WHERE Flog_type=1 AND Fresult=0 AND Fpos_sn=\'%s\' ",posSn);
		adssql_query(sql,strlen(sql));
		strcpy(tmpbuf,"/ret/root/T3");
    	iRet = adssql_fetch_resultxml_delF(tmpbuf);
		if (iRet == -1) 
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        	strcpy(g_hostio.pub_errmsg,"查询日志记录表失败");
        	err_msg("[%s:%d] 查询日志记录表失败",__FILE__,__LINE__);
        	return (-1);
		}
		adsxml_GetElement(g_xmlhandle,"/ret/root/T3/count",successCount,sizeof(successCount));
		err_msg("[%s:%d] successCount = [%s]",__FILE__,__LINE__,successCount);
		if(atoi(successCount) == 1)//第一次成功，出货数量加1,//更新终端出货表
		{
			snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_ship_sum SET Ftotal_count = Ftotal_count + 1,Ftaday_count=Ftaday_count+1 where Fdate = CURDATE() ");
			adssql_query(sql,strlen(sql));
		}
		memset(sql,0x00,sizeof(sql));
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_production_data SET Fdown_sn = Fdown_sn + 1 where Fdate = CURDATE() ");
	}
		
	else if(log_type == 2)//统一协议组装
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_production_data SET Funify_ass = Funify_ass + 1 where Fdate = CURDATE() ");
	else if(log_type == 3)//统一协议维修
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_production_data SET Funify_fix = Funify_fix + 1 where Fdate = CURDATE() ");
	else if(log_type == 4)//KD68校验&N80解触发
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_production_data SET Fcheck_trigger = Fcheck_trigger + 1 where Fdate = CURDATE() ");

	adssql_query(sql,strlen(sql));

	commit_trans();

	return 0;
} 

/*-----------------------------------------------------------------------
 * Function Name: DataAcquisition
 *      Desc: 第211号-数据采集日志上传
 *      Auth: leize
 *      Date: 2024-09-17
 *-----------------------------------------------------------------------*/
 short DataAcquisition()
{
	char id[20+1];
	char days[11];
	char tmpbuf[256];
	char strTime[32];
	char possn[32];
	char ass_pid[64];
	int type;
	char strType[32];
	char strResult[32];
	char filepath[256]; //文件路径
	char esState[32];
	char posName[64];
	char orderID[64];

	int  result = 0;
	int  log_type = 0;
	int  iRet;

	F_CLR_MEM(id);
	F_CLR_MEM(days);
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(strTime);
	F_CLR_MEM(strResult);
	F_CLR_MEM(filepath);
	F_CLR_MEM(possn);
	F_CLR_MEM(ass_pid);
	F_CLR_MEM(strType);
	F_CLR_MEM(esState);
	F_CLR_MEM(posName);
	F_CLR_MEM(orderID);
	
	F_GET_XML_CGI(strTime,strTime);

	adsxml_GetElement(g_xmlhandle,"/inbuf/root/type",tmpbuf,sizeof(tmpbuf));
    type = atoi(tmpbuf);
	F_GET_XML_CGI(strResult,strResult);
	F_GET_XML_CGI(filepath,filepath);
	F_GET_XML_CGI(sn,possn);
	F_GET_XML_CGI(pid,ass_pid);
	F_GET_XML_CGI(es_state,esState);
	F_GET_XML_CGI(posname,posName);
	F_GET_XML_CGI(orderNumber,orderID);
	F_GET_XML_CGI(id,id);

	switch (type) {
        case 1:
            strcpy(strType, "SMT");break;
        case 2:
            strcpy(strType, "FAC");break;
        case 3:
            strcpy(strType, "PACK");break;
    }

	F_CHECK_PUT(strType,"采集类型",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(ass_pid,"采集PID",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(esState,"ES状态",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(id,"id",ERR_TRANS_NO_ELEM);

	begin_trans();

	
	//申请流水
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_collect_of_result SET \
			Fid                   = \'%s\', \
			Fpossn                = \'%s\', \
			Fass_pid              = \'%s\', \
            Ftype                 = \'%s\', \
			Fresult               = \'%s\', \
			Fterm_type            = \'%s\', \
			Forder_id             = \'%s\', \
			Fes_state             = \'%s\', \
			Ftime_map             = \'%s\', \
			Fcreate_time          = NOW(), \
			File_path             = \'%s\'",
			id,possn,ass_pid,strType,strResult,posName,orderID,esState,strTime,filepath);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入采集记录表失败");
		err_msg("[%s:%d] 插入采集记录表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}

	//增加判断，如果是PACK，关联上以前的日志
	if(type == 3)
	{
		//更新总数表
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_collect_of_result SET Fpossn='%s' where  Fass_pid= '%s' ",possn,ass_pid);
		iRet = adssql_query(sql,strlen(sql));
		if( iRet == -1)
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
			strcpy(g_hostio.pub_errmsg,"更新SN号到其它生产阶段失败");
			err_msg("[%s:%d] 更新SN号到其它生产阶段失败",
				__FILE__,__LINE__);
			rollback_trans();
			return (-1);
		}

		memset(sql,0x00,sizeof(sql));
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_collect_week SET Fpack_collect_count = Fpack_collect_count + 1 where Fdate = CURDATE() ");
	}
	else if(type ==1)
	{
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_collect_week SET Fsmt_collect_count = Fsmt_collect_count + 1 where Fdate = CURDATE() ");
	}
	else if(type ==2)
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_collect_week SET Ffac_collect_count = Ffac_collect_count + 1 where Fdate = CURDATE() ");

	adssql_query(sql,strlen(sql));
	commit_trans();

	return 0;
} 

/*-----------------------------------------------------------------------
 * Function Name: GetAssPack
 *      Desc: 第212号-获取关联SN
 *      Auth: leize
 *      Date: 2024-09-17
 *-----------------------------------------------------------------------*/
short GetAssPack()
{
	char id[16+1];
	char tmpbuf[256];
	char pos_sn[32];
	char xmlpath[30]={"\0"};
	char assSn[64]={0};

	int  total_num = 0;
	int  nIdex = 0;
	int  iRet;

	F_CLR_MEM(id);
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(pos_sn);
	
	F_GET_XML_CGI(pos_sn,pos_sn);
	

	F_CHECK_PUT(pos_sn,"pos_sn",ERR_TRANS_NO_ELEM);

	begin_trans();

	snprintf(sql,sizeof(sql),"SELECT COUNT(DISTINCT Fpossn) AS Ftotal_num FROM t_assem_pack WHERE Fcpusn IN (SELECT Fcpusn FROM t_assem_pack WHERE Fpossn = \'%s\' LIMIT 1)",
			pos_sn);
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询SN关联记录总数失败");
        err_msg("[%s:%d] 查询SN关联记录失败",__FILE__,__LINE__);
		rollback_trans();
        return (-1);
    }
	strcpy(tmpbuf,"/ret/root/T1");
	iRet = adssql_fetch_resultxml_delF(tmpbuf);
	if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取SN关联记录总数失败");
        err_msg("[%s:%d] 获取SN关联记录总数失败",__FILE__,__LINE__);
		rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"SN关联记录不存在");
        err_msg("[%s:%d] SN关联记录不存在",__FILE__,__LINE__);
		rollback_trans();
        return (-1);
    } else {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/total_num",tmpbuf,sizeof(tmpbuf));
        total_num = atoi(tmpbuf);
    }

	snprintf(sql,sizeof(sql),"SELECT DISTINCT Fpossn FROM t_assem_pack WHERE Fcpusn IN (SELECT Fcpusn FROM t_assem_pack WHERE Fpossn = \'%s\' LIMIT 1)",
			pos_sn);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询SN关联记录表失败");
		err_msg("[%s:%d] 查询SN关联记录表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T2");
	iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);
	if (iRet == -1) 
	{
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取SN关联记录表失败");
        err_msg("[%s:%d] 获取SN关联记录表失败",__FILE__,__LINE__);
		rollback_trans();
        return (-1);
    } else if (iRet == 0) 
	{
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"找不到SN关联记录");
        err_msg("[%s:%d] 找不到SN关联记录",__FILE__,__LINE__);
		rollback_trans();
        return (-1);
    }
	
	commit_trans();

	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: TermLogUpload
 *      Desc: 第213号-终端日志上传
 *      Auth: leize
 *      Date: 2024-12-17
 *-----------------------------------------------------------------------*/
short TermLogUpload()
{
	char id[16+1];
	char days[11];
	char tmpbuf[256];
	char strTime[32];
	char possn[32];
	char ass_pid[64];
	char strType[32];
	char strResult[32];
	char filepath[256]; 

	int  result = 0;
	int  log_type = 0;
	int  iRet;

	F_CLR_MEM(id);
	F_CLR_MEM(days);
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(strTime);
	F_CLR_MEM(strType);
	F_CLR_MEM(strResult);
	F_CLR_MEM(filepath);
	F_CLR_MEM(possn);
	F_CLR_MEM(ass_pid);
	
	F_GET_XML_CGI(strTime,strTime);
	F_GET_XML_CGI(strType,strType);
	F_GET_XML_CGI(strResult,strResult);
	F_GET_XML_CGI(filepath,filepath);
	F_GET_XML_CGI(possn,possn);
	F_GET_XML_CGI(pid,ass_pid);
	

	begin_trans();

	
	//申请流水
	ads_getdate(days);
    snprintf(id,sizeof(id),"%08s%08d",days,ads_get_seq(17, 1)); 
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_term_log_path SET \
			Fterm_log_id          = \'%s\', \
			Fpossn                = \'%s\', \
			Fpid                  = \'%s\', \
            Forder                = \'%s\', \
			Fcreate_time          = NOW(), \
			File_path             = \'%s\'",
			id,possn,ass_pid,strResult,filepath);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入终端日志表失败");
		err_msg("[%s:%d] 插入终端日志表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}

	commit_trans();

	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: FirmDownLoadSet
 *      Desc: 第214号-固件下载规则设置
 *      Auth: leize
 *      Date: 2024-12-26
 *-----------------------------------------------------------------------*/
short FirmDownLoadSet()
{
	char id[16+1];
	char days[11];
	char tmpbuf[256];
	char order_id[32];
	char term_type[16];
	char mater_num[32];
	char pid_start[32];
	char pid_end[32];
	char version[128];
	char svn_path[512];
	char record_count[12];

	int  result = 0;
	int  nToral = 0;
	int  nSvnCount = 0;
	int  ntime_spent = 0;
	int  nap_num = 0;
	int  ngo_num = 0;
	int  iRet;

	F_CLR_MEM(id);
	F_CLR_MEM(days);
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(order_id);
	F_CLR_MEM(term_type);
	F_CLR_MEM(mater_num);
	F_CLR_MEM(version);
	F_CLR_MEM(pid_start);
	F_CLR_MEM(pid_end);
	F_CLR_MEM(svn_path);
	F_CLR_MEM(record_count);
	
	F_GET_XML_CGI(order_id,order_id);
	F_GET_XML_CGI(term_type,term_type);
	F_GET_XML_CGI(version,version);
	F_GET_XML_CGI(mater_num,mater_num);
	F_GET_XML_CGI(pid_start,pid_start);
	F_GET_XML_CGI(pid_end,pid_end);
	F_GET_XML_CGI(svn_path,svn_path);
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/total",tmpbuf,sizeof(tmpbuf));
    nSvnCount = atoi(tmpbuf);
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/time_spent",tmpbuf,sizeof(tmpbuf));
    ntime_spent = atoi(tmpbuf);
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/ap_num",tmpbuf,sizeof(tmpbuf));
    nap_num = atoi(tmpbuf);
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/go_num",tmpbuf,sizeof(tmpbuf));
    ngo_num = atoi(tmpbuf);
	
	F_CHECK_PUT(svn_path,"svn_path",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(version,"version",ERR_TRANS_NO_ELEM);

	if(strlen(pid_start)!=0)
	{
		int start_number = atoi(&pid_start[10]); 
		int end_number = atoi(&pid_end[10]); 
		nToral = end_number - start_number + 1;
	}

	if(strlen(order_id)!=0)//去截取PID
	{
		memcpy(order_id,pid_start,7);
	}

	begin_trans();
	
	ads_getdate(days);
    snprintf(id,sizeof(id),"%08s%08d",days,ads_get_seq(19, 1)); 
	if(nToral >0)//说明录入的PID
	{
		//校验是否PID是否有重复段
		//根据PID范围在固件下载记录表查询是否有重复
		snprintf(sql,sizeof(sql),"SELECT COUNT(*) AS Foverlap_count FROM adsdb5.t_firmware_download_rules WHERE Fpid_start <= '%s' AND  Fpid_end >= '%s' AND Fstate =1 ; ",
			pid_end,pid_start);
		iRet = adssql_query(sql,strlen(sql));
		strcpy(tmpbuf,"/ret/root/T1");
		i = adssql_fetch_resultxml_delF(tmpbuf);
    	if( i <= 0)
    	{
        	strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        	strcpy(g_hostio.pub_errmsg,"获取固件下载记录失败");
        	err_msg("[%s:%d] 获取固件下载记录失败 pid_start=[%s]", __FILE__,__LINE__,pid_start);
        	return (-1);
    	}
		adsxml_GetElement(g_xmlhandle,"/ret/root/T1/overlap_count",record_count,sizeof(record_count));
		if(atoi(record_count) >0)//说明重复下载
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
        	strcpy(g_hostio.pub_errmsg,"有交叉的PID记录,请先关闭未完成的下载规则");
        	err_msg("[%s:%d] 格式化固件下载记录失败 sql=[%s]", __FILE__,__LINE__,sql);
			rollback_trans();
        	return (-1);
		}

		snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_firmware_download_rules SET \
			Fpack_id                  = \'%s\', \
			Fmater_num                = \'%s\', \
			Fpid_start                = \'%s\', \
            Fpid_end                  = \'%s\', \
			Fpid_num_total            = %d, \
			Fterm_type                = \'%s\', \
			Forder_id                 = \'%s\', \
			Fversion                  = \'%s\', \
			Fsvn_path                 = \'%s\', \
			Fsvn_count                = %d, \
			Ftime_spent               = %d, \
			Fap_num                   = %d, \
			Fgo_num                   = %d, \
			Fstate                    = 0, \
			Fpid_complete_num         = 0, \
			Fcreate_time              = NOW()",
			id,mater_num,pid_start,pid_end,nToral,term_type,order_id,version,svn_path,nSvnCount,ntime_spent,nap_num,ngo_num);
	}
	else
	{
		snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_firmware_download_rules SET \
			Fpack_id                  = \'%s\', \
			Fmater_num                = \'%s\', \
			Fpid_start                = \'%s\', \
            Fpid_end                  = \'%s\', \
			Fpid_num_total            = %d, \
			Fterm_type                = \'%s\', \
			Forder_id                 = \'%s\', \
			Fversion                  = \'%s\', \
			Fsvn_path                 = \'%s\', \
			Fsvn_count                = %d, \
			Ftime_spent               = %d, \
			Fap_num                   = %d, \
			Fgo_num                   = %d, \
			Fstate                    = 0, \
			Fterm_down_total          = 0, \
			Fcreate_time              = NOW()",
			id,mater_num,pid_start,pid_end,nToral,term_type,order_id,version,svn_path,nSvnCount,ntime_spent,nap_num,ngo_num);
	}
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入固件规则表失败");
		err_msg("[%s:%d] 插入固件规则表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}

	//解析svn路径
	char *svn_url=strtok(svn_path,"&&");
	char info_id[32]={0};
	if(svn_url == NULL)
	{
		ads_getdate(days);
    	snprintf(info_id,sizeof(info_id),"%08s%08d",days,ads_get_seq(30, 1));
		snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_firmware_pre_pull SET \
			Fid                 = \'%s\', \
			Fpack_id            = \'%s\', \
			Fsvn_path           = \'%s\', \
			Fterm_type          = \'%s\', \
			Fstate              = 0, \
			Fcreate_time        = NOW()",
			info_id,id,svn_url,term_type);
		iRet = adssql_query(sql,strlen(sql));
		if( iRet == -1)
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
			strcpy(g_hostio.pub_errmsg,"插入固件信息表失败");
			err_msg("[%s:%d] 插入固件信息表失败",
				__FILE__,__LINE__);
			rollback_trans();
			return (-1);
		}
	}
	else
	{
		while(svn_url != NULL)
		{
			memset(info_id,0,sizeof(info_id));
			ads_getdate(days);
			snprintf(info_id,sizeof(info_id),"%08s%08d",days,ads_get_seq(30, 1));
			snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_firmware_pre_pull SET \
			Fid                 = \'%s\', \
			Fpack_id            = \'%s\', \
			Fsvn_path           = \'%s\', \
			Fterm_type          = \'%s\', \
			Fstate              = 0, \
			Fcreate_time        = NOW()",
			info_id,id,svn_url,term_type );
			iRet = adssql_query(sql,strlen(sql));
			if( iRet == -1)
			{
				strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
				strcpy(g_hostio.pub_errmsg,"插入固件信息表失败");
				err_msg("[%s:%d] 插入固件信息表失败",
					__FILE__,__LINE__);
				rollback_trans();
				return (-1);
			}

			svn_url=strtok(NULL,"&&");
		}
	}

	commit_trans();
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/id",id);

	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: FirmDownLoadUpdate
 *      Desc: 第215号-固件下载更新本地路径
 *      Auth: leize
 *      Date: 2024-12-28
 *-----------------------------------------------------------------------*/
short FirmDownLoadUpdate()
{
	char tmpbuf[128];
	char pack_id[16+1];
	char all_id[256];
	char pack_size[50];
	char pack_total[50];
	int  state = -1;
	int  ndown_count = -1;
	int nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(pack_id);
	F_CLR_MEM(all_id);
	F_CLR_MEM(pack_size);
	
	F_GET_XML_CGI(pack_id,pack_id);
	F_GET_XML_CGI(all_id,all_id);
	F_GET_XML_CGI(pack_size,pack_size);

	adsxml_GetElement(g_xmlhandle,"/inbuf/root/state",tmpbuf,sizeof(tmpbuf));
	state = atoi(tmpbuf);
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/down_count",pack_total,sizeof(pack_total));
	ndown_count = atoi(pack_total);

	F_CHECK_PUT(pack_id,"pack_id",ERR_TRANS_NO_ELEM);
	if(state == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        sprintf(g_hostio.pub_errmsg,"更新状态缺少");
        err_msg("[%s:%d] 缺少关键字段-状态state", __FILE__,__LINE__);
        return (-1);
	}

	begin_trans();

	snprintf(sql,sizeof(sql),"SELECT Fpack_id,Fpid_start  FROM adsdb5.t_firmware_download_rules "
		"where Fpack_id=\'%s\' and Fstate=0 FOR UPDATE",pack_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询固件规则表失败");
        err_msg("[%s:%d] 查询固件规则表失败,pack_id=[%s]", __FILE__,__LINE__,pack_id);
        return (-1);
	}

	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取固件规则失败");
        err_msg("[%s:%d] 获取固件规则失败 pack_id=[%s]", __FILE__,__LINE__,pack_id);
        return (-1);
    }

	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_firmware_download_rules SET Fstate=%d,Fall_id='%s',Fpack_size='%s',Fdown_count=%d,Fmodify_time=NOW() " \
				"WHERE Fpack_id=\'%s\'",state,all_id,pack_size,ndown_count,pack_id);

	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"更新固件规则表失败");
		err_msg("[%s:%d] 更新固件规则表失败pack_id[%s]",
				__FILE__,__LINE__,pack_id);
		rollback_trans();
		return (-1);
	}

	commit_trans();

	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: GetFirmDownLoadPath
 *      Desc: 第216号-APP获取固件下载地址
 *      Auth: leize
 *      Date: 2024-12-28
 *-----------------------------------------------------------------------*/
short GetFirmDownLoadPath()
{
	char tmpbuf[128];
	char pack_id[256+1];
	char term_type[16+1];
	char pid[32+1];
	char mater_num[64+1];
	char order[64+1];
	char pack_path[256];
	char days[32];
	char trans_id[32];
	char all_id[512];
	char is_5g[5];
	char time_spent[11];
	int  ndownType=-1;
	int  state = 0;
	int  nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(pack_id);
	F_CLR_MEM(term_type);
	F_CLR_MEM(pid);
	F_CLR_MEM(mater_num);
	F_CLR_MEM(order);
	F_CLR_MEM(pack_path);
	F_CLR_MEM(days);
	F_CLR_MEM(trans_id);
	F_CLR_MEM(is_5g);
	F_CLR_MEM(all_id);
	
	F_GET_XML_CGI(pack_id,pack_id);
	F_GET_XML_CGI(term_type,term_type);
	F_GET_XML_CGI(pid,pid);
	F_GET_XML_CGI(mater_num,mater_num);
	F_GET_XML_CGI(order,order);
	F_GET_XML_CGI(is_5g,is_5g);
	F_GET_XML_CGI(ap_down_flag,tmpbuf);
	ndownType = atoi(tmpbuf);

	F_CHECK_PUT(pack_id,"pack_id",ERR_TRANS_NO_ELEM);
	if(ndownType == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"下载类型为空");
        err_msg("[%s:%d] 下载类型为空-ap_down_flag", __FILE__,__LINE__);
		return (-1); 
	}

	begin_trans();

	//根据pack_id查询固件下载规则表有几个下载包
	snprintf(sql,sizeof(sql),"SELECT Fall_id,Fsvn_count ,Ftime_spent FROM adsdb5.t_firmware_download_rules "
		"where Fpack_id=\'%s\' and Fstate=1 FOR UPDATE",pack_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取下载包数量失败");
        err_msg("[%s:%d] 获取下载包数量失败pack_id=[%s]", __FILE__,__LINE__,pack_id);
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"取下载包数量失败");
        err_msg("[%s:%d] 取下载包数量失败pack_id=[%s]", __FILE__,__LINE__,pack_id);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/time_spent",time_spent,sizeof(time_spent));

	
	//根据pack_id查询是否是首次下载first_down，是就返回老化时长time_spent
	snprintf(sql,sizeof(sql),"SELECT Fpack_id,Fpid FROM adsdb5.t_firmware_download_record "
		"where Fpack_id=\'%s\' limit 1",pack_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取估计下载记录失败");
        err_msg("[%s:%d] 获取估计下载记录失败pack_id=[%s]", __FILE__,__LINE__,pack_id);
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T2");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i < 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"取估计下载记录失败");
        err_msg("[%s:%d] 取估计下载记录失败pack_id=[%s]", __FILE__,__LINE__,pack_id);
        return (-1);
    }
	if( i == 0)//首次下载
	{
		adsxml_SetElement(g_xmlhandle,"/outbuf/root/first_down","YES");
		adsxml_SetElement(g_xmlhandle,"/outbuf/root/time_spent",time_spent);
	}
	
	//申请流水
	ads_getdate(days);
    snprintf(trans_id,sizeof(trans_id),"%08s%08d",days,ads_get_seq(20, 1)); 

	//插入下载记录表
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_firmware_download_record SET \
			Ftask_id           =\'%s\' ,\
			Fpack_id           =\'%s\' ,\
			Fpid               =\'%s\' ,\
			Fterm_type         =\'%s\' ,\
			Forder_id          =\'%s\' ,\
			Fdown_type         =%d ,\
			Fstate_node        =0 ,\
			Fail_num           =0 ,\
			Fis_5g             =\'%s\' ,\
			Fbegin_time        =NOW() ,\
			Fmodify_time       =NOW() ,\
			Fmater_num         =\'%s\' ;",
			trans_id,pack_id,pid,term_type,order,ndownType-1,is_5g,mater_num);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"插入固件下载记录失败");
		err_msg("[%s:%d] 插入固件下载记录失败 sql[%s]",
				__FILE__,__LINE__,sql);
		rollback_trans();
		return (-1);
	}

	commit_trans();

	adsxml_SetElement(g_xmlhandle,"/outbuf/root/pack_path",pack_path);
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/trans_id",trans_id);

	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: CheckFirmDownLoadHash
 *      Desc: 第217号-校验下载Hash
 *      Auth: leize
 *      Date: 2024-12-30
 *-----------------------------------------------------------------------*/
short CheckFirmDownLoadHash()
{
	char tmpbuf[128];
	char id[16+1];
	char trans_id[16+1];
	char hash_value[64+1];
	char data_hash_value[64+1];
	char failnum[16+1];
	char pack_id[16+1];
	char pid[32+1];
	char pid_start[32+1];
	char pid_complete_num[32+1];
	char term_down_total[32+1];
	char pid_num_total[32+1];
	char progressStr[32+1];
	char nodeStateTmp[16+1];
	int  nFailNum=0;
	int state = 0;
	int nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(id);
	F_CLR_MEM(pack_id);
	F_CLR_MEM(trans_id);
	F_CLR_MEM(hash_value);
	F_CLR_MEM(failnum);
	F_CLR_MEM(data_hash_value);
	F_CLR_MEM(pid);
	F_CLR_MEM(pid_complete_num);
	F_CLR_MEM(pid_num_total);
	F_CLR_MEM(term_down_total);
	F_CLR_MEM(pid_start);
	F_CLR_MEM(progressStr);
	F_CLR_MEM(nodeStateTmp);
	
	F_GET_XML_CGI(id,id);
	F_GET_XML_CGI(trans_id,trans_id);

	F_CHECK_PUT(id,"id",ERR_TRANS_NO_ELEM);
	
	begin_trans();

	//根据ID查询固件信息
	snprintf(sql,sizeof(sql),"SELECT Fpack_hash,Fpack_id  FROM adsdb5.t_firmware_info "
		"where Fid=\'%s\' and Fstate=1",id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取固件信息失败");
        err_msg("[%s:%d] 获取固件信息失败 id=[%s]", __FILE__,__LINE__,id);
		rollback_trans();
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取固件信息失败");
        err_msg("[%s:%d] 获取固件信息失败 id=[%s]", __FILE__,__LINE__,id);
		rollback_trans();
        return (-1);
    }
	
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/pack_id",pack_id,sizeof(pack_id));
	
	int nUpdateState=2;//下载完成
	
	//是否传入trans_id,
	if(strlen(trans_id)==0)//还有包没有下载完成
		return 0;

	//根据trans_id查固件下载记录
	snprintf(sql,sizeof(sql),"SELECT Fpack_id,Fail_num,Fpid,Fstate_node  FROM adsdb5.t_firmware_download_record "
		"where Ftask_id=\'%s\' FOR UPDATE",trans_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"根据trans_id查固件下载记录失败");
        err_msg("[%s:%d] 根据trans_id查固件下载记录失败 task_id =[%s]", __FILE__,__LINE__,trans_id);
		rollback_trans();
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T2");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取固件下载记录失败");
        err_msg("[%s:%d] 获取固件下载记录失败 pack_id=[%s]", __FILE__,__LINE__,pack_id);
		rollback_trans();
        return (-1);
    }

	memset(sql,0x00,sizeof(sql));
	//最后更新下载记录表
	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_firmware_download_record SET Fstate_node=%d,Fail_num=Fail_num + 1,Fend_time=NOW(),Fmodify_time=NOW() " \
				"WHERE Ftask_id=\'%s\'",nUpdateState,trans_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"固件下载记录表更新失败");
		err_msg("[%s:%d] 固件下载记录表更新失败trans_id[%s]",
				__FILE__,__LINE__,trans_id);
		rollback_trans();
		return (-1);
	}

	commit_trans();
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: TermFirmUpdateNotify
 *      Desc: 第218号-终端固件更新完成通知
 *      Auth: leize
 *      Date: 2024-12-28
 *-----------------------------------------------------------------------*/
short TermFirmUpdateNotify()
{
	char tmpbuf[256];
	char trans_id[16+1];
	char failnum[16+1];
	char pack_id[16+1];
	char go_name[128];
	char go_num[5];
	char go_total[5];
	char pass_go_name[128];
	char term_type[32];
	char strTerm[32];
	char days[11];
	char id[16+1];
	char is_5g[16];
	char requen[16+1];
	char channel[16+1];
	char pid_start[32+1];
	char pid_num_total[32+1];
	char pid_complete_num[32+1];
	char pid[32+1];
	char progressStr[32+1];
	char version[64+1];
	double progress=0;
	int nResult = 0;
	int nFailNum=0;
	int ncomplete_num = 0;
	int nRet,ngo_num,ngo_total;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(trans_id);
	F_CLR_MEM(failnum);
	F_CLR_MEM(pack_id);
	F_CLR_MEM(go_num);
	F_CLR_MEM(go_total);
	F_CLR_MEM(go_name);
	F_CLR_MEM(term_type);
	F_CLR_MEM(days);
	F_CLR_MEM(id);
	F_CLR_MEM(requen);
	F_CLR_MEM(channel);
	F_CLR_MEM(pid_start);
	F_CLR_MEM(pid_complete_num);
	F_CLR_MEM(pid_num_total);
	F_CLR_MEM(pid);
	F_CLR_MEM(progressStr);
	F_CLR_MEM(version);
	
	F_GET_XML_CGI(go_name,pass_go_name);
	F_GET_XML_CGI(trans_id,trans_id);
	F_GET_XML_CGI(result,tmpbuf);
	nResult = atoi(tmpbuf);

	F_CHECK_PUT(trans_id,"trans_id",ERR_TRANS_NO_ELEM);
	if(nResult == 0)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        sprintf(g_hostio.pub_errmsg,"更新结果为空");
        err_msg("[%s:%d] 更新结果为空", __FILE__,__LINE__);
        return (-1);
	}

	begin_trans();

	//查询已下载完成的记录
	snprintf(sql,sizeof(sql),"SELECT Ftask_id,Fpack_id,Fail_num,Fis_5g,Fpid FROM adsdb5.t_firmware_download_record "
		"where Ftask_id=\'%s\' AND (Fstate_node = 2 OR Fstate_node = 0 OR Fstate_node=3) FOR UPDATE",trans_id); //Fstate_node=0 因为热点下载，没有hash校验
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"根据Ftask_id查询固件下载记录失败");
        err_msg("[%s:%d] 根据Ftask_id查询固件下载记录失败 Ftask_id=[%s]", __FILE__,__LINE__,trans_id);
        return (-1);
	}

	memset(tmpbuf,0x00,sizeof(tmpbuf));
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取固件下载记录数据失败");
        err_msg("[%s:%d] 获取固件下载记录数据失败 trans_id=[%s]", __FILE__,__LINE__,trans_id);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/pack_id",pack_id,sizeof(pack_id));
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/ail_num",failnum,sizeof(failnum));
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/is_5g",is_5g,sizeof(is_5g));
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/pid",pid,sizeof(pid));
	err_msg("[%s:%d] pack_id pack_id=[%s]", __FILE__,__LINE__,pack_id);
	nFailNum = atoi(failnum);
	if(nResult == 2)
	{
		nFailNum += 1;
		nResult = 4;
	}
	else
		nResult = 3;//更新完成
		

	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_firmware_download_record SET Fstate_node=%d,Fail_num=%d,Fgo_name='%s',Fmodify_time=NOW() " \
				"WHERE Ftask_id=\'%s\'",nResult,nFailNum,trans_id,pass_go_name);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"更新固件下载记录表失败");
		err_msg("[%s:%d] 更新固件下载记录表失败trans_id[%s]",
				__FILE__,__LINE__,trans_id);
		rollback_trans();
		return (-1);
	}

	//是否成为GO
	//查看需要成为GO的数量跟当前成为GO的数量做比较
	if(nResult == 3)//更新成功
	{
		//查询固件规则表
		snprintf(sql,sizeof(sql),"SELECT Fpid_start,Fpid_num_total,Fpid_complete_num,Fgo_num,Fpack_id,Fterm_type,Fversion  FROM adsdb5.t_firmware_download_rules "
		"where Fpack_id=\'%s\' FOR UPDATE",pack_id);
		nRet = adssql_query(sql,strlen(sql));
		if(nRet == -1)
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
			strcpy(g_hostio.pub_errmsg,"根据pack_id查询固件下载规则失败");
			err_msg("[%s:%d] 根据pack_id查询固件下载规则失败 pack_id=[%s]", __FILE__,__LINE__,pack_id);
			return (-1);
		}
		strcpy(tmpbuf,"/ret/root/T2");
		i = adssql_fetch_resultxml_delF(tmpbuf);
		if( i <= 0)
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
			strcpy(g_hostio.pub_errmsg,"获取固件下载规则数据失败");
			err_msg("[%s:%d] 获取固件下载规则数据失败 trans_id=[%s]", __FILE__,__LINE__,trans_id);
			return (-1);
		}
		adsxml_GetElement(g_xmlhandle,"/ret/root/T2/pid_start",pid_start,sizeof(pid_start));
		adsxml_GetElement(g_xmlhandle,"/ret/root/T2/term_type",term_type,sizeof(term_type));
		adsxml_GetElement(g_xmlhandle,"/ret/root/T2/pid_complete_num",pid_complete_num,sizeof(pid_complete_num));//当前完成个数
		adsxml_SetElement(g_xmlhandle,"/outbuf/root/pid_complete_num",pid_complete_num);
		adsxml_GetElement(g_xmlhandle,"/ret/root/T2/version",version,sizeof(version));
		adsxml_SetElement(g_xmlhandle,"/outbuf/root/version",version);
		adsxml_SetElement(g_xmlhandle,"/outbuf/root/pack_id",pack_id);
		adsxml_GetElement(g_xmlhandle,"/ret/root/T2/go_num",go_num,sizeof(go_num));
		ngo_num = atoi(go_num);

		//更新固件下载规则表，把下载完成次数+1
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_firmware_download_rules SET Fpid_complete_num=Fpid_complete_num+1,Fmodify_time=NOW() " \
						"WHERE Fpack_id=\'%s\' ",pack_id);

		nRet = adssql_query(sql,strlen(sql));
		if(nRet == -1) 
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
			strcpy(g_hostio.pub_errmsg,"更新固件下载规则表失败");
			err_msg("[%s:%d] 更新固件下载规则表失败pack_id[%s]",
				__FILE__,__LINE__,pack_id);
			rollback_trans();
			return (-1);
		}

		//去热点GO列表统计数量 8个小时以内的相同机型热点
		snprintf(sql,sizeof(sql),"SELECT COUNT(*) Fgototal  FROM adsdb5.t_godown_list "
		"where  Fpack_id=\'%s\' AND Fstate=1 AND Fterm_type=\'%s\' AND  Fcreate_time >= NOW() - INTERVAL 12 HOUR",pack_id,term_type);
		nRet = adssql_query(sql,strlen(sql));
		if(nRet == -1)
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
			strcpy(g_hostio.pub_errmsg,"根据pack_id查询GO热点列表失败");
			err_msg("[%s:%d] 根据pack_id查询GO热点列表失败 pack_id=[%s]", __FILE__,__LINE__,pack_id);
			return (-1);
		}
		strcpy(tmpbuf,"/ret/root/T3");
		i = adssql_fetch_resultxml_delF(tmpbuf);
		if( i <= 0)
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
			strcpy(g_hostio.pub_errmsg,"获取GO热点列表数据失败");
			err_msg("[%s:%d] 获取GO热点列表数据失败 pack_id=[%s]", __FILE__,__LINE__,pack_id);
			return (-1);
		}
		adsxml_GetElement(g_xmlhandle,"/ret/root/T3/gototal",go_total,sizeof(go_total));
		ngo_total = atoi(go_total);

		err_msg("[%s:%d] 设置的GO数量[%d] ,已成为GO的数量[%d]", __FILE__,__LINE__,ngo_num,ngo_total);
		if(ngo_total < ngo_num)//说明没有到GO数量的上限
		{
			strcpy(strTerm,term_type);
			//去掉机型的空格
			ads_trimall(strTerm);

			//申请GO名称
    		snprintf(go_name,sizeof(go_name),"%s%08d",strTerm,ads_get_seq(31, 1)); 

			//获取信道值
			if(strcmp(is_5g,"YES")==0)//支持5G
				strcpy(requen,"5G");
			else
				strcpy(requen,"4G");

			snprintf(sql,sizeof(sql),"SELECT Fchannel FROM adsdb5.t_term_channel_usage "
			"where Frequen=\'%s\' AND Fstate='IDLE' ORDER BY Fcreate_time DESC limit 1 ",requen);
			nRet = adssql_query(sql,strlen(sql));
			if(nRet == -1)
			{
				strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
				strcpy(g_hostio.pub_errmsg,"查询终端信道使用表失败");
				err_msg("[%s:%d] 查询终端信道使用表失败 ", __FILE__,__LINE__);
				return (-1);
			}
			strcpy(tmpbuf,"/ret/root/T4");
			i = adssql_fetch_resultxml_delF(tmpbuf);
			if( i < 0)
			{
				strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
				strcpy(g_hostio.pub_errmsg,"获取GO热点列表数据失败");
				err_msg("[%s:%d] 获取GO热点列表数据失败 pack_id=[%s]", __FILE__,__LINE__,pack_id);
				return (-1);
			}
			if( i == 0)//没有记录
			{
				snprintf(sql,sizeof(sql),"SELECT Fchannel FROM adsdb5.t_term_channel_usage "
				"where Frequen=\'%s\' AND  Fstate = 'USE' ORDER BY Fcreate_time DESC LIMIT 1 FOR UPDATE",requen);
				nRet = adssql_query(sql,strlen(sql));
				if(nRet == -1)
				{
					strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
					strcpy(g_hostio.pub_errmsg,"查询终端信道使用表失败");
					err_msg("[%s:%d] 查询终端信道使用表失败 ", __FILE__,__LINE__);
					return (-1);
				}
				strcpy(tmpbuf,"/ret/root/T4");
				adssql_fetch_resultxml_delF(tmpbuf);
			}
			adsxml_GetElement(g_xmlhandle,"/ret/root/T4/channel",channel,sizeof(channel));

			//更新信道状态
			snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_term_channel_usage SET Fstate='USE',Fmodify_time=NOW() ,Fcount=Fcount+1" \
				" WHERE Fchannel=\'%s\'",channel);
			nRet = adssql_query(sql,strlen(sql));
			if(nRet == -1) 
			{
				strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
				strcpy(g_hostio.pub_errmsg,"更新终端信道使用表失败");
				err_msg("[%s:%d] 更新终端信道使用表失败channel[%s]",
					__FILE__,__LINE__,channel);
				rollback_trans();
				return (-1);
			}

			//申请ID
			ads_getdate(days);
			snprintf(id,sizeof(id),"%08s%08d",days,ads_get_seq(32, 1)); 
			//插入GO热点表
			snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_godown_list SET \
			Fid                =\'%s\' ,\
			Fpack_id           =\'%s\' ,\
			Fpid	           =\'%s\' ,\
			Fgo_name           =\'%s\' ,\
			Fgo_passwd         ='xgd123456' ,\
			Fchannel           =\'%s\' ,\
			Fstate             =1 ,\
			Fterm_type         =\'%s\' ,\
			Fcreate_time       =NOW() ;",
			id,pack_id,pid,go_name,channel,term_type);
			nRet = adssql_query(sql,strlen(sql));
			if(nRet == -1) 
			{
				strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
				strcpy(g_hostio.pub_errmsg,"插入GO热点列表失败");
				err_msg("[%s:%d] 插入GO热点列表失败 sql[%s]",
					__FILE__,__LINE__,sql);
			rollback_trans();
			return (-1);
			}

			commit_trans();

			adsxml_SetElement(g_xmlhandle,"/outbuf/root/go_flag","1");//成为GO
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/go_name",go_name);
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/go_passwd","xgd123456");
			adsxml_SetElement(g_xmlhandle,"/outbuf/root/channel",channel);
			return 0;
		}
		err_msg("[%s:%d] 已到达GO上限", __FILE__,__LINE__);
	}

	commit_trans();
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/go_flag","2");//不成为GO
	
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: Indent_comm_sem_pv
 *      Desc: 第219号-信号量请求或释放
 *     INPUT: 
 *            sem_id: 信号量ID (根据分配的ID调用)
 *            sem_op: 信号量操作符(P请求信号量 V释放信号量)
 *    OUTPUT: 
 *         pv_result: pv请求结果(1成功 2失败)
 *         sem_state: 信号量表实时状态(1未使用 2使用中)
 *      Auth: JiaYeHui
 *      Date: 2017-04-18
 *-----------------------------------------------------------------------*/
short Indent_comm_sem_pv()
{
    char tmpbuf[64];
    int  iRet;
    int  iNum;
    int  iSemId;
    int  iSemState;
    int  iPvResult;
    char sOp[2];

    iPvResult=2;
    memset(tmpbuf,0x00,sizeof(tmpbuf));

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/sem_id",tmpbuf,sizeof(tmpbuf));
    iNum=strlen(tmpbuf);
    if (iNum == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"信号量ID不能为空");
        err_msg("[%s:%d] 信号量ID不能为空",__FILE__,__LINE__);
        return (-1);
    }   
    if ((iNum > 2) || (!ads_isnum(tmpbuf)))
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"信号量ID输入错误");
        err_msg("[%s:%d] 信号量ID输入错误 ID=[%s]",__FILE__,__LINE__,tmpbuf);
        return (-1);
    }   
    iSemId=atoi(tmpbuf);

    adsxml_GetElement(g_xmlhandle,"/inbuf/root/sem_op",tmpbuf,sizeof(tmpbuf));
    iNum=strlen(tmpbuf);
    if (iNum == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        strcpy(g_hostio.pub_errmsg,"信号量操作符不能为空");
        err_msg("[%s:%d] 信号量操作符不能为空",__FILE__,__LINE__);
        return (-1);
    }   

     //OP操作符 P申请信号量 V释放信号量
    if(0 != strcmp(tmpbuf,"P"))
    {
        if(0 != strcmp(tmpbuf,"V"))
        {
            strcpy(g_hostio.pub_errcode,ERR_TRANS_ERR_ELEM);
            strcpy(g_hostio.pub_errmsg,"信号量操作符输入错误");
            err_msg("[%s:%d] 信号量操作符输入错误 OP=[%s]",__FILE__,__LINE__,tmpbuf);
            return (-1);
        }   
    }   
    memset(sOp,0x00,sizeof(sOp));
    memcpy(sOp,tmpbuf,1);
    
    /* 开启事务 */
    begin_trans();

    snprintf(sql,sizeof(sql),"SELECT Fsem_state " 
                             "FROM adsdb5.t_comm_sem WHERE Fsem_id=%d FOR UPDATE",iSemId);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询信号量信息失败");
        err_msg("[%s:%d] 查询信号量信息失败 sem_id[%d]", __FILE__,__LINE__,iSemId);
        rollback_trans();
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询信号量信息失败");
        err_msg("[%s:%d] 查询信号量信息失败 sem_id[%d]", __FILE__,__LINE__,iSemId);
        rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"信号量信息不存在");
        err_msg("[%s:%d] 信号量信息不存在 sem_id[%d]", __FILE__,__LINE__,iSemId);
        rollback_trans();
        return (-1);
    } 

    adsxml_GetElement(g_xmlhandle,"/ret/root/sem_state",tmpbuf,sizeof(tmpbuf));
    iSemState = atoi(tmpbuf);

    if(strcmp(sOp,"P") == 0)
    {
        //未使用 锁定
        if(iSemState == 1)
        {
            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_comm_sem SET "
                    "Fsem_state=2," 
                    "Fmodify_time=NOW() "
                    "WHERE Fsem_id=%d",
                    iSemId);

            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1) 
            {
                strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
                strcpy(g_hostio.pub_errmsg,"更新信号量信息失败");
                err_msg("[%s:%d] 更新信号量信息失败 sem_id=[%d] sem_state=[%d]",
                            __FILE__,__LINE__,iSemId,iSemState);
                rollback_trans();
                return (-1);
            }
            iPvResult=1;
            iSemState=2;
        }
    }
    else
    {
        //已使用 释放
        if(iSemState == 2)
        {
            snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_comm_sem SET "
                    "Fsem_state=1," 
                    "Fmodify_time=NOW() "
                    "WHERE Fsem_id=%d",
                    iSemId);

            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1) 
            {
                strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
                strcpy(g_hostio.pub_errmsg,"更新信号量信息失败");
                err_msg("[%s:%d] 更新信号量信息失败 sem_id=[%d] sem_state=[%d]",
                            __FILE__,__LINE__,iSemId,iSemState);
                rollback_trans();
                return (-1);
            }
            iPvResult=1;
            iSemState=1;
        }
    }

    snprintf(tmpbuf,sizeof(tmpbuf),"%d",iPvResult);
    adsxml_SetElement(g_xmlhandle,"/outbuf/root/pv_result",tmpbuf);
    snprintf(tmpbuf,sizeof(tmpbuf),"%d",iSemState);
    adsxml_SetElement(g_xmlhandle,"/outbuf/root/sem_state",tmpbuf);

    commit_trans();
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: FirmStateUpdate
 *      Desc: 第220号-固件下载规则更新
 *      Auth: leize
 *      Date: 2024-12-26
 *-----------------------------------------------------------------------*/
short FirmStateUpdate()
{
    char tmpbuf[128];
	char pack_id[16+1];
	int state = -1;
	int nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(pack_id);
	
	F_GET_XML_CGI(rules_id,pack_id);
	F_GET_XML_CGI(state,tmpbuf);
	state = atoi(tmpbuf);

	F_CHECK_PUT(pack_id,"rules_id",ERR_TRANS_NO_ELEM);
	if(state == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        sprintf(g_hostio.pub_errmsg,"关键字段状态state为空");
        err_msg("[%s:%d] 关键字段状态state为空", __FILE__,__LINE__);
        return (-1);
	}

	begin_trans();

	//查询固件下载规则表
	snprintf(sql,sizeof(sql),"SELECT Fmater_num,Fpid_start  FROM adsdb5.t_firmware_download_rules "
		"where Fpack_id=\'%s\' FOR UPDATE",pack_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询固件下载规则表失败");
        err_msg("[%s:%d] 查询固件下载规则表失败 Fpack_id=[%s]", __FILE__,__LINE__,pack_id);
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"固件下载规则表数据不存在");
        err_msg("[%s:%d] 固件下载规则表数据不存在 pack_id=[%s]", __FILE__,__LINE__,pack_id);
        return (-1);
    }

	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_firmware_download_rules SET Fstate=%d,Fprogress='0',Fmodify_time=NOW() " \
				"WHERE Fpack_id=\'%s\'",state,pack_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"更新固件下载规则表失败");
		err_msg("[%s:%d] 更新固件下载规则表失败pack_id[%s]",
				__FILE__,__LINE__,pack_id);
		rollback_trans();
		return (-1);
	}
	commit_trans();

	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: FirmInfoUpdate
 *      Desc: 第221号-固件信息表更新
 *      Auth: leize
 *      Date: 2024-12-26
 *-----------------------------------------------------------------------*/
short FirmInfoUpdate()
{
    char tmpbuf[128];
	char id[16+1];
	char pack_id[16+1];
	char pack_name[126];
	char pack_size[32+1];
	char pack_hash[64+1];
	char pack_path[256];
	int state = 0;
	int nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(id);
	F_CLR_MEM(pack_id);
	F_CLR_MEM(pack_name);
	F_CLR_MEM(pack_size);
	F_CLR_MEM(pack_hash);
	F_CLR_MEM(pack_path);
	
	F_GET_XML_CGI(id,id);
	F_GET_XML_CGI(pack_id,pack_id);
	F_GET_XML_CGI(pack_name,pack_name);
	F_GET_XML_CGI(pack_size,pack_size);
	F_GET_XML_CGI(pack_hash,pack_hash);
	F_GET_XML_CGI(pack_path,pack_path);
	F_GET_XML_CGI(state,tmpbuf);
	state = atoi(tmpbuf);

	F_CHECK_PUT(pack_id,"pack_id",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(id,"id",ERR_TRANS_NO_ELEM);
	if(state == 0)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        sprintf(g_hostio.pub_errmsg,"关键字段state为空");
        err_msg("[%s:%d] 关键字段state为空", __FILE__,__LINE__);
        return (-1);
	}

	begin_trans();

	//查询固件信息表
	snprintf(sql,sizeof(sql),"SELECT Fid,Fpack_id  FROM adsdb5.t_firmware_pre_pull "
		"where Fpack_id=\'%s\' and Fid=\'%s\' FOR UPDATE",pack_id,id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询固件信息表失败");
        err_msg("[%s:%d] 查询固件信息表失败 id=[%s]", __FILE__,__LINE__,id);
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取固件下载表数据失败");
        err_msg("[%s:%d] 获取固件下载表数据失败 id=[%s]", __FILE__,__LINE__,id);
        return (-1);
    }

	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_firmware_pre_pull SET Fstate=%d,Fmodify_time=NOW() " \
				"WHERE Fid=\'%s\'",state,id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"更新固件信息表失败");
		err_msg("[%s:%d] 更新固件信息表失败 Fid[%s]",
				__FILE__,__LINE__,id);
		rollback_trans();
		return (-1);
	}
	commit_trans();

	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: ATELogUpload
 *      Desc: 第222号-射频日志上传
 *      Auth: leize
 *      Date: 2025-3-04
 *-----------------------------------------------------------------------*/
short ATELogUpload()
{
	char sn[64+1];
	char id[16+1];
	char tmpbuf[256];
	char days[11];
	char filepath[256];
	char factory[32+1];
	char role[32+1];
	int nResult,iRet;

	F_CLR_MEM(id);
	F_CLR_MEM(sn);
	F_CLR_MEM(role);
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(days);
	F_CLR_MEM(filepath);
	F_CLR_MEM(factory);
	
	F_GET_XML_CGI(sn,sn);
	F_GET_XML_CGI(role,role);
	F_GET_XML_CGI(factory,factory);
	F_GET_XML_CGI(filepath,filepath);
	F_GET_XML_CGI(result,tmpbuf);
	nResult = atoi(tmpbuf);
	begin_trans();

	//申请流水
	ads_getdate(days);
	snprintf(id,sizeof(id),"%08s%08d",days,ads_get_seq(50, 1)); 
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_ate_log_path SET \
			Fate_log_id          = \'%s\', \
			Fsn                  = \'%s\', \
			Factory              = \'%s\', \
			Frole                = \'%s\', \
			Fresult              = %d, \
			File_path            = \'%s\', \
			Fcreate_time         = NOW()",
			id,sn,factory,role,nResult,filepath);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入射频日志表失败");
		err_msg("[%s:%d] 插入射频日志表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}
 
	commit_trans();
 
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: GetGOHostList
 *      Desc: 第223号-需要判断是否GO下载
 *      Auth: leize
 *      Date: 2025-3-04
 *-----------------------------------------------------------------------*/
short GetDownloadMethod()
{
	char pack_id[64+1];
	char term_type[16+1];
	char tmpbuf[256];
	char days[11];
	int nResult,iRet;
	int nRuleAPnum,nRecoTotal;
	char download_count[8];

	F_CLR_MEM(pack_id);
	F_CLR_MEM(term_type);
	F_CLR_MEM(download_count);
	F_CLR_MEM(days);

	
	F_GET_XML_CGI(pack_id,pack_id);
	F_GET_XML_CGI(term_type,term_type);
	begin_trans();

	//用pack_id去规则表，获取AP下载限制的数量
	snprintf(sql,sizeof(sql),"SELECT Fap_num " 
                             "FROM adsdb5.t_firmware_download_rules WHERE Fpack_id='%s'",pack_id);

    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询固件规则表失败");
        err_msg("[%s:%d] 查询固件规则表失败 Fpack_id[%s]", __FILE__,__LINE__,pack_id);
        rollback_trans();
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T1");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询固件规则表失败");
        err_msg("[%s:%d] 查询固件规则表失败 pack_id[%s]", __FILE__,__LINE__,pack_id);
        rollback_trans();
        return (-1);
    } else if (iRet == 0) {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"固件规则不存在");
        err_msg("[%s:%d] 固件规则不存在 sem_id[%s]", __FILE__,__LINE__,pack_id);
        rollback_trans();
        return (-1);
    } 

    adsxml_GetElement(g_xmlhandle,"/ret/root/T1/ap_num",tmpbuf,sizeof(tmpbuf));
    nRuleAPnum = atoi(tmpbuf);


	//根据pack_id去下载记录表获取，条件：正在下载 且开始下载时间是10分钟以内 、AP方式下载，统计数量
	/*snprintf(sql, sizeof(sql), "SELECT COUNT(*) AS Fdownload_count FROM adsdb5.t_firmware_download_record "
		"WHERE Fstate_node=0 AND Fbegin_time >= NOW() - INTERVAL 10 MINUTE AND Fdown_type=0 AND Fpack_id='%s'", pack_id);*/
	snprintf(sql, sizeof(sql), "SELECT COUNT(*) AS Fdownload_count FROM adsdb5.t_firmware_download_record "
		"WHERE Fstate_node=0 AND Fdown_type=0 AND Fpack_id='%s'", pack_id);
	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"根据pack_id查固件下载记录失败");
        err_msg("[%s:%d] 根据pack_id查固件下载记录失败 pack_id =[%s]", __FILE__,__LINE__,pack_id);
		rollback_trans();
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T2");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取固件下载记录失败");
        err_msg("[%s:%d] 获取固件下载记录失败 pack_id=[%s]", __FILE__,__LINE__,pack_id);
		rollback_trans();
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T2/download_count",download_count,sizeof(download_count));
	nRecoTotal = atoi(download_count);

	//判断，AP下载的数量是否满了
	if(nRecoTotal <= nRuleAPnum)
	{
		adsxml_SetElement(g_xmlhandle,"/outbuf/root/ap_down_flag","1");//走AP下载的方式
		commit_trans();
		return 0;
	}

	//当
	/*if((nRecoTotal - nRuleAPnum) > nRuleAPnum)//已经超过下载规则设置的2倍了，不能再走AP
	{
		adsxml_SetElement(g_xmlhandle,"/outbuf/root/go_leve_flag","2");//禁止走AP
	}
	else
		adsxml_SetElement(g_xmlhandle,"/outbuf/root/go_leve_flag","1");//还可以走AP*/

	adsxml_SetElement(g_xmlhandle,"/outbuf/root/go_leve_flag","2");//禁止走AP
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/ap_down_flag","2");//走GO下载的方式
	commit_trans();
	return 0;

}

/*-----------------------------------------------------------------------
 * Function Name: TermCloseGO
 *      Desc: 第224号-终端关闭GO热点
 *      Auth: leize
 *      Date: 2024-12-26
 *-----------------------------------------------------------------------*/
short TermCloseGO()
{
    char tmpbuf[128];
	char id[16+1];
	char term_type[64+1];
	char go_name[126];
	char channel[126];
	char countTmp[16];
	char channelstate[16];
	
	int nRet;
	int nCount;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(id);
	F_CLR_MEM(term_type);
	F_CLR_MEM(go_name);
	F_CLR_MEM(channel);
	F_CLR_MEM(countTmp);
	F_CLR_MEM(channelstate);

	F_GET_XML_CGI(term_type,term_type);
	F_GET_XML_CGI(go_name,go_name);
	F_GET_XML_CGI(channel,channel);

	F_CHECK_PUT(go_name,"go_name",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(term_type,"term_type",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(channel,"channel",ERR_TRANS_NO_ELEM);
	
	begin_trans();

	//查询GO热点表
	snprintf(sql,sizeof(sql),"SELECT Fid,Fpack_id  FROM adsdb5.t_godown_list "
		"where Fgo_name=\'%s\' and Fstate=1 FOR UPDATE",go_name);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询GO热点表失败");
        err_msg("[%s:%d] 查询GO热点表失败 go_name=[%s]", __FILE__,__LINE__,go_name);
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取GO热点表数据失败");
        err_msg("[%s:%d] 获取GO热点表表数据失败 go_name=[%s]", __FILE__,__LINE__,go_name);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/id",id,sizeof(id));

	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_godown_list SET Fstate=0 " \
				"WHERE Fid=\'%s\'",id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"更新GO热点表失败");
		err_msg("[%s:%d] 更新GO热点表失败 Fid[%s]",
				__FILE__,__LINE__,id);
		rollback_trans();
		return (-1);
	}

	//查询信道表
	snprintf(sql,sizeof(sql),"SELECT Fchannel,Fcount  FROM adsdb5.t_term_channel_usage "
		"where Fchannel=\'%s\' and Fstate='USE' FOR UPDATE",channel);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询信道表失败");
        err_msg("[%s:%d] 查询信道表失败 channel=[%s]", __FILE__,__LINE__,channel);
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T2");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)//说明已经超过3个小时，SQL触发，更新了状态，将Fcount置0
    {
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_term_channel_usage SET Fcount=0 " \
				"WHERE Fchannel=\'%s\'",channel);
		nRet = adssql_query(sql,strlen(sql));
        commit_trans();
		return 0;
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T2/count",countTmp,sizeof(countTmp));
	nCount = atoi(countTmp);
	nCount = nCount-1;

	if(nCount == 0)
		strcpy(channelstate,"IDLE");
	else
		strcpy(channelstate,"USE");


	//更新信道表
	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_term_channel_usage SET Fstate='%s',Fcount=%d,Fmodify_time=NOW() " \
				"WHERE Fchannel=\'%s\'",channelstate,nCount,channel);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"更新信道表失败");
		err_msg("[%s:%d] 更新信道表失败 channel[%s]",
				__FILE__,__LINE__,channel);
		rollback_trans();
		return (-1);
	}

	commit_trans();
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: SignFirmInsert
 *      Desc: 第225号-记录解压后的单包信息
 *      Auth: leize
 *      Date: 2024-12-26
 *-----------------------------------------------------------------------*/
short SignFirmInsert()
{
	char id[16+1];
	char days[11];
	char tmpbuf[256];
	char pack_id[16+1];
	
	char svn_path[256];
	char pack_name[64];
	char pack_path[521];
	char pack_size[64];
	char pack_hash[64];

	int nResult,iRet;

	F_CLR_MEM(id);
	F_CLR_MEM(days);
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(svn_path);
	F_CLR_MEM(pack_name);
	F_CLR_MEM(pack_path);
	F_CLR_MEM(pack_size);
	F_CLR_MEM(pack_id);
	
	F_GET_XML_CGI(svn_path,svn_path);
	F_GET_XML_CGI(pack_name,pack_name);
	F_GET_XML_CGI(pack_path,pack_path);
	F_GET_XML_CGI(pack_size,pack_size);
	F_GET_XML_CGI(pack_id,pack_id);

	begin_trans();

	//申请流水
	ads_getdate(days);
	snprintf(id,sizeof(id),"%08s%08d",days,ads_get_seq(33, 1)); 
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_firmware_info SET \
			Fid          = \'%s\', \
			Fpack_id     = \'%s\', \
			Fsvn_path    = \'%s\', \
			Fpack_path   = \'%s\', \
			Fpack_name   = \'%s\', \
			Fpack_size   = \'%s\', \
			Fpack_hash   = \'', \
			Fstate       = 1, \
			Fcreate_time = NOW()",
			id,pack_id,svn_path,pack_path,pack_name,pack_size);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入固件信息表失败");
		err_msg("[%s:%d] 插入固件信息表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}

	adsxml_SetElement(g_xmlhandle,"/outbuf/root/id",id);//返回ID
	commit_trans();
 
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: UpdatePreFirmInfo
 *      Desc: 第226号-固件信息表更新
 *      Auth: leize
 *      Date: 2024-12-26
 *-----------------------------------------------------------------------*/
short UpdatePreFirmInfo()
{
    char tmpbuf[128];
	char id[16+1];
	char pack_id[16+1];
	char pack_name[126];
	char pack_size[32+1];
	char pack_hash[64+1];
	char pack_path[256];
	int state = 0;
	int nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(id);
	F_CLR_MEM(pack_id);
	F_CLR_MEM(pack_name);
	F_CLR_MEM(pack_size);
	F_CLR_MEM(pack_hash);
	F_CLR_MEM(pack_path);
	
	F_GET_XML_CGI(id,id);
	F_GET_XML_CGI(pack_id,pack_id);
	F_GET_XML_CGI(pack_name,pack_name);
	F_GET_XML_CGI(pack_size,pack_size);
	F_GET_XML_CGI(pack_hash,pack_hash);
	F_GET_XML_CGI(pack_path,pack_path);
	F_GET_XML_CGI(state,tmpbuf);
	state = atoi(tmpbuf);

	F_CHECK_PUT(pack_id,"pack_id",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(id,"id",ERR_TRANS_NO_ELEM);
	if(state == 0)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_NO_ELEM);
        sprintf(g_hostio.pub_errmsg,"关键字段state为空");
        err_msg("[%s:%d] 关键字段state为空", __FILE__,__LINE__);
        return (-1);
	}

	begin_trans();

	//查询固件信息表
	snprintf(sql,sizeof(sql),"SELECT Fid,Fpack_id  FROM adsdb5.t_firmware_pre_pull "
		"where Fpack_id=\'%s\' and Fid=\'%s\' FOR UPDATE",pack_id,id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询预拉取固件信息表失败");
        err_msg("[%s:%d] 查询预拉取固件信息表失败 id=[%s]", __FILE__,__LINE__,id);
        return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取预拉取固件信息表失败");
        err_msg("[%s:%d] 获取固件下载表数据失败 id=[%s]", __FILE__,__LINE__,id);
        return (-1);
    }

	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_firmware_pre_pull SET Fstate=%d,Fmodify_time=NOW() " \
				"WHERE Fid=\'%s\'",state,id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"更新预拉取固件信息表失败");
		err_msg("[%s:%d] 更新固件信息表失败 Fid[%s]",
				__FILE__,__LINE__,id);
		rollback_trans();
		return (-1);
	}
	commit_trans();

	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: DeleteFirmInfo
 *      Desc: 第227号-删除固件信息记录
 *      Auth: leize
 *      Date: 2024-12-26
 *-----------------------------------------------------------------------*/
short DeleteFirmInfo()
{
	char tmpbuf[256];
	char pack_id[16+1];
	int nResult,iRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(pack_id);
	
	F_GET_XML_CGI(pack_id,pack_id);

	begin_trans();

	snprintf(sql,sizeof(sql),"delete from adsdb5.t_firmware_info where Fpack_id=\'%s\'",pack_id);

	if(adssql_query(sql,strlen(sql))==-1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_DELETE);
		strcpy(g_hostio.pub_errmsg,"删除固件信息失败");
		err_msg("[%s:%d] 删除固件信息失败 pack_id=[%s]",__FILE__,__LINE__,pack_id);
		rollback_trans();
		return(-1);
	}
	commit_trans();
 
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: ProductMonthReport
 *      Desc: 第228号-按月统计工厂生产流程情况
 *      Auth: leize
 *      Date: 2025-07-02
 *-----------------------------------------------------------------------*/
short ProductMonthReport()
{
	char tmpbuf[256];
	char factory_id[16+1];
	char pos_name[16+1];
	char create_time_beg[20];
	char create_time_end[20];
	char AsseOfNum[11];
	char AsseTotal[11];
	char AsseFailNum[11];
	char AssePidTotal[11];
	char *PidTotalcharArray;
	char PackOfNum[11];
	char PackTotal[11];
	char PackFailNum[11];
	char PackPidTotal[11];
	char *PackTotalcharArray;
	int nResult,nRet;

	PidTotalcharArray = NULL;
	PackTotalcharArray = NULL;
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(factory_id);
	F_CLR_MEM(pos_name);
	F_CLR_MEM(create_time_beg);
	F_CLR_MEM(create_time_end);
	F_CLR_MEM(AsseOfNum);
	F_CLR_MEM(AsseTotal);
	F_CLR_MEM(AsseFailNum);
	F_CLR_MEM(AssePidTotal);
	F_CLR_MEM(PackOfNum);
	F_CLR_MEM(PackTotal);
	F_CLR_MEM(PackFailNum);
	F_CLR_MEM(PackPidTotal);
	
	F_GET_XML_CGI(factory_id,factory_id);
	F_GET_XML_CGI(pos_name,pos_name);
	F_GET_XML_CGI(create_time_beg,create_time_beg);
	F_GET_XML_CGI(create_time_end,create_time_end);

	begin_trans();

	//统计组装阶段成功且PID不同的数量
	snprintf(sql,sizeof(sql),"SELECT COUNT(DISTINCT Fass_pid) AS Funique_asspid_count FROM adsdb5.t_log_record " \
	 			"WHERE Factory_id = \'%s\' AND  Fpos_name = \'%s\' AND Fresult=0 AND Flog_type = 2 AND " \
				"Fcreate_time >= \'%s\' AND Fcreate_time <= \'%s\'",factory_id,pos_name,create_time_beg,create_time_end);

	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计组装阶段成功个数失败");
		err_msg("[%s:%d] 统计组装阶段成功个数失败 factory_id[%s]",
							__FILE__,__LINE__,factory_id);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取统计组装阶段成功个数");
        err_msg("[%s:%d] 获取统计组装阶段成功个数 pos_name=[%s]", __FILE__,__LINE__,pos_name);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/unique_asspid_count",AsseOfNum,sizeof(AsseOfNum));
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/asspid_count",AsseOfNum);

	//统计出组装阶段生产次数--过滤掉串口失败(系统错误)
	snprintf(sql,sizeof(sql),"SELECT COUNT(*) AS Flog_asspid_count FROM adsdb5.t_log_record " \
	 			"WHERE Factory_id = \'%s\' AND  Fpos_name = \'%s\'  AND Flog_type = 2 AND Fresult NOT BETWEEN 1 AND 10 AND " \
				"Fcreate_time >= \'%s\' AND Fcreate_time <= \'%s\'",factory_id,pos_name,create_time_beg,create_time_end);

	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计统计组装阶段生产次数失败");
		err_msg("[%s:%d] 统计统计组装阶段生产次数失败 factory_id[%s]",
							__FILE__,__LINE__,factory_id);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T2");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取统计组装阶段生产次数");
        err_msg("[%s:%d] 获取统计组装阶段生产次数 pos_name=[%s]", __FILE__,__LINE__,pos_name);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T2/log_asspid_count",AsseTotal,sizeof(AsseTotal));
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/asspid_total",AsseTotal);


	//统计出组装阶段失败个数
	snprintf(sql,sizeof(sql),"SELECT COUNT(*)  AS Flog_asspid_fail_count FROM adsdb5.t_log_record " \
	 			"WHERE Factory_id = \'%s\' AND  Fpos_name = \'%s\' AND Fresult NOT BETWEEN 0 AND 10  AND Flog_type = 2 AND " \
				"Fcreate_time >= \'%s\' AND Fcreate_time <= \'%s\'",factory_id,pos_name,create_time_beg,create_time_end);
	
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计组装阶段失败个数失败");
		err_msg("[%s:%d] 统计组装阶段失败个数失败 factory_id[%s]",
							__FILE__,__LINE__,factory_id);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T3");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取统计组装阶段失败个数");
        err_msg("[%s:%d] 获取统计组装阶段失败个数 pos_name=[%s]", __FILE__,__LINE__,pos_name);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T3/log_asspid_fail_count",AsseFailNum,sizeof(AsseFailNum));
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/asspid_fail_total",AsseFailNum);

	//统计出组装阶段批次号不同
	snprintf(sql,sizeof(sql),"SELECT COUNT(DISTINCT SUBSTRING(Fass_pid, 1, LENGTH(Fass_pid) - 5)) AS Funique_prefix_count, " \
				"GROUP_CONCAT(DISTINCT SUBSTRING(Fass_pid, 1, LENGTH(Fass_pid) - 5) ORDER BY SUBSTRING(Fass_pid, 1, LENGTH(Fass_pid) - 5) ASC) AS Funique_prefixes "\
				"FROM adsdb5.t_log_record " \
	 			"WHERE Factory_id = \'%s\' AND  Fpos_name = \'%s\' AND Fresult = 0  AND Flog_type = 2 AND " \
				"Fcreate_time >= \'%s\' AND Fcreate_time <= \'%s\'",factory_id,pos_name,create_time_beg,create_time_end);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计组装阶段批次号不同失败");
		err_msg("[%s:%d] 统计组装阶段批次号不同失败 factory_id[%s]",
							__FILE__,__LINE__,factory_id);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T4");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取统计组装阶段失败个数");
        err_msg("[%s:%d] 获取统计组装阶段失败个数 pos_name=[%s]", __FILE__,__LINE__,pos_name);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T4/unique_prefix_count",AssePidTotal,sizeof(AssePidTotal));
	//根据个数去new大小
	PidTotalcharArray = (char *)malloc(atoi(AssePidTotal) * sizeof(char)*10);
	if (PidTotalcharArray == NULL) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"申请内存失败");
        err_msg("[%s:%d] 申请内存失败 pos_name=[%s]", __FILE__,__LINE__,pos_name);
        return (-1);
	}

	adsxml_GetElement(g_xmlhandle,"/ret/root/T4/unique_prefixes",PidTotalcharArray,sizeof(PidTotalcharArray));
	err_msg("[%s:%d] 当月组装订单[%s]", __FILE__,__LINE__,PidTotalcharArray);//只打印，把个数传回去

	adsxml_SetElement(g_xmlhandle,"/outbuf/root/asspid_batch_num",AssePidTotal);
	free(PidTotalcharArray);


	//===================开始处理包装阶段的统计

	//统计包装阶段成功且SN不同的数量
	snprintf(sql,sizeof(sql),"SELECT COUNT(DISTINCT Fpos_sn) AS Funique_possn_count FROM adsdb5.t_log_record " \
	 			"WHERE Factory_id = \'%s\' AND  Fpos_name = \'%s\' AND Fresult=0 AND Flog_type = 1 AND " \
				"Fcreate_time >= \'%s\' AND Fcreate_time <= \'%s\'",factory_id,pos_name,create_time_beg,create_time_end);

	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计包装阶段成功个数失败");
		err_msg("[%s:%d] 统计包装阶段成功个数失败 factory_id[%s]",
							__FILE__,__LINE__,factory_id);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T5");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取统计包装阶段成功个数");
        err_msg("[%s:%d] 获取统计包装阶段成功个数 pos_name=[%s]", __FILE__,__LINE__,pos_name);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T5/unique_possn_count",PackOfNum,sizeof(PackOfNum));
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/pack_success_count",PackOfNum);


	//统计出包装阶段生产次数
	snprintf(sql,sizeof(sql),"SELECT COUNT(*) AS Flog_pack_count FROM adsdb5.t_log_record " \
	 			"WHERE Factory_id = \'%s\' AND  Fpos_name = \'%s\'  AND Flog_type = 1 AND  Fresult NOT BETWEEN 1 AND 10 AND " \
				"Fcreate_time >= \'%s\' AND Fcreate_time <= \'%s\'",factory_id,pos_name,create_time_beg,create_time_end);

	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计包装阶段生产次数失败");
		err_msg("[%s:%d] 统计包装阶段生产次数失败 factory_id[%s]",
							__FILE__,__LINE__,factory_id);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T6");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取统计包装阶段生产次数");
        err_msg("[%s:%d] 获取统计包装阶段生产次数 pos_name=[%s]", __FILE__,__LINE__,pos_name);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T6/log_pack_count",PackTotal,sizeof(PackTotal));
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/pack_total",PackTotal);

	//统计出包装阶段失败个数
	snprintf(sql,sizeof(sql),"SELECT COUNT(*)  AS Flog_pack_fail_count FROM adsdb5.t_log_record " \
	 			"WHERE Factory_id = \'%s\' AND  Fpos_name = \'%s\' AND Fresult NOT BETWEEN 0 AND 10  AND Flog_type = 1 AND " \
				"Fcreate_time >= \'%s\' AND Fcreate_time <= \'%s\'",factory_id,pos_name,create_time_beg,create_time_end);
	
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计包装阶段失败个数失败");
		err_msg("[%s:%d] 统计包装阶段失败个数失败 factory_id[%s]",
							__FILE__,__LINE__,factory_id);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T7");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取统计包装阶段失败个数");
        err_msg("[%s:%d] 获取统计包装阶段失败个数 pos_name=[%s]", __FILE__,__LINE__,pos_name);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T7/log_pack_fail_count",PackFailNum,sizeof(PackFailNum));
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/pack_fail_total",PackFailNum);

	//统计出包装阶段批次号不同
	snprintf(sql,sizeof(sql),"SELECT COUNT(SUBSTRING(Fass_pid, 1, LENGTH(Fass_pid) - 5)) AS Funique_pack_count, " \
				"GROUP_CONCAT(DISTINCT SUBSTRING(Fass_pid, 1, LENGTH(Fass_pid) - 5) ORDER BY SUBSTRING(Fass_pid, 1, LENGTH(Fass_pid) - 5) ASC) AS Funique_pack_prefixes "\
				"FROM adsdb5.t_log_record " \
	 			"WHERE Factory_id = \'%s\' AND  Fpos_name = \'%s\' AND Fresult = 0  AND Flog_type = 1 AND " \
				"Fcreate_time >= \'%s\' AND Fcreate_time <= \'%s\'",factory_id,pos_name,create_time_beg,create_time_end);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计包装阶段批次号不同失败");
		err_msg("[%s:%d] 统计包装阶段批次号不同失败 factory_id[%s]",
							__FILE__,__LINE__,factory_id);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T8");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取统计包装阶段失败个数");
        err_msg("[%s:%d] 获取统计包装阶段失败个数 pos_name=[%s]", __FILE__,__LINE__,pos_name);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T8/unique_pack_count",PackPidTotal,sizeof(PackPidTotal));
	//根据个数去new大小
	PackTotalcharArray = (char *)malloc(atoi(PackPidTotal) * sizeof(char)*10);
	if (PackTotalcharArray == NULL) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"申请内存失败");
        err_msg("[%s:%d] 申请内存失败 pos_name=[%s]", __FILE__,__LINE__,pos_name);
        return (-1);
	}

	adsxml_GetElement(g_xmlhandle,"/ret/root/T8/unique_pack_prefixes",PackTotalcharArray,sizeof(PackTotalcharArray));
	err_msg("[%s:%d] 当月包装订单[%s]", __FILE__,__LINE__,PackTotalcharArray);//只打印，把个数传回去

	adsxml_SetElement(g_xmlhandle,"/outbuf/root/pack_batch_num",PackPidTotal);
	free(PackTotalcharArray);

	commit_trans();
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: InsertReportRecord
 *      Desc: 第229号-插入报表生成记录到数据库
 *      Auth: leize
 *      Date: 2025-07-10
 *-----------------------------------------------------------------------*/
short InsertReportRecord()
{
    char tmpbuf[128];
	char date[16+1];
	char path[512];
	char type[1+1];
	int nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(date);
	F_CLR_MEM(path);
	F_CLR_MEM(type);
	
	F_GET_XML_CGI(date,date);
	F_GET_XML_CGI(path,path);
	F_GET_XML_CGI(type,type);

	F_CHECK_PUT(date,"date",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(path,"path",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(type,"type",ERR_TRANS_NO_ELEM);

	begin_trans();

	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_report_record SET \
			Fdate          =\'%s\' ,\
			Fpath          =\'%s\' ,\
			Ftype          =\'%s\' ,\
			Fcreate_time   =NOW();",
			date,path,type);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"插入报表记录表失败");
		err_msg("[%s:%d] 插入报表记录表失败date[%s] type[%s]",
				__FILE__,__LINE__,date,type);
		rollback_trans();
		return (-1);
	}
	commit_trans();

	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: InsertFirmReportRecord
 *      Desc: 第230号-插入固件下载报告表
 *      Auth: leize
 *      Date: 2025-07-10
 *-----------------------------------------------------------------------*/
short InsertFirmReportRecord()
{
    char tmpbuf[128];
	char pack_id[18+1];
	int nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(pack_id);
	
	F_GET_XML_CGI(pack_id,pack_id);

	F_CHECK_PUT(pack_id,"pack_id",ERR_TRANS_NO_ELEM);

	begin_trans();

	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_firm_down_report_record SET \
			Fpack_id          =\'%s\' ,\
			Fstate          =\'WAIT' ,\
			Fcreate_time   =NOW();",
			pack_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"插入固件下载报告记录表失败");
		err_msg("[%s:%d] 插入固件下载报告记录表失败pack_id[%s]",
				__FILE__,__LINE__,pack_id);
		rollback_trans();
		return (-1);
	}
	commit_trans();

	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: UpdateFirmReportRecord
 *      Desc: 第231号-更新固件下载报告表
 *      Auth: leize
 *      Date: 2025-07-10
 *-----------------------------------------------------------------------*/
short UpdateFirmReportRecord()
{
    char tmpbuf[128];
	char pack_id[18+1];
	char path[128+1];
	char state[10];
	int nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(pack_id);
	F_CLR_MEM(path);
	F_CLR_MEM(state);
	
	F_GET_XML_CGI(pack_id,pack_id);
	F_GET_XML_CGI(path,path);
	F_GET_XML_CGI(state,state);

	F_CHECK_PUT(pack_id,"pack_id",ERR_TRANS_NO_ELEM);
	F_CHECK_PUT(state,"state",ERR_TRANS_NO_ELEM);

	begin_trans();

	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_firm_down_report_record SET Fstate='%s', Fpath='%s', Fmodify_time=NOW() " \
				"WHERE Fpack_id=\'%s\'",state,path,pack_id);
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"更新固件下载报告记录表失败");
		err_msg("[%s:%d] 更新固件下载报告记录表失败pack_id[%s]",
				__FILE__,__LINE__,pack_id);
		rollback_trans();
		return (-1);
	}
	commit_trans();

	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: CreateFirmReport
 *      Desc: 第232号-生成固件下载报告
 *      Auth: leize
 *      Date: 2025-07-02
 *-----------------------------------------------------------------------*/
short CreateFirmReport()
{
	char tmpbuf[256];
	char pack_id[18+1];
	char order_id[128+1];
	char plan_down[11];
	char pack_size[50];
	char actutal_down[50];
	char down_success[11];
	char start_time[20];
	char end_time[20];
	int nResult,nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(pack_id);
	F_CLR_MEM(order_id);
	F_CLR_MEM(plan_down);
	F_CLR_MEM(pack_size);
	F_CLR_MEM(actutal_down);
	F_CLR_MEM(down_success);
	F_CLR_MEM(start_time);
	F_CLR_MEM(end_time);
	
	
	F_GET_XML_CGI(pack_id,pack_id);
	F_GET_XML_CGI(tmpbuf,tmpbuf);
	
	begin_trans();

	//去固件规则表查到订单号、计划下载台数、下载包总大小M,
	snprintf(sql,sizeof(sql),"SELECT Forder_id,Fpid_num_total,Fpack_size FROM adsdb5.t_firmware_download_rules " \
	 			"WHERE Fpack_id = \'%s\' ",pack_id);

	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询固件规则表失败");
		err_msg("[%s:%d] 查询固件规则表失败 pack_id[%s]",
							__FILE__,__LINE__,pack_id);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"固件规则表没有记录");
        err_msg("[%s:%d] 固件规则表没有记录 pack_id=[%s]", __FILE__,__LINE__,pack_id);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/order_id",order_id,sizeof(order_id));
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/pid_num_total",plan_down,sizeof(plan_down));
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/pack_size",pack_size,sizeof(pack_size));

	//去固件下载记录表统计pack_id下载的次数
	snprintf(sql,sizeof(sql),"SELECT COUNT(*) AS Factutal_down FROM adsdb5.t_firmware_download_record " \
	 			"WHERE Fpack_id  = \'%s\' ",pack_id);

	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计固件下载记录失败");
		err_msg("[%s:%d] 统计固件下载记录失败 Fpack_id[%s]",
							__FILE__,__LINE__,pack_id);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T2");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i < 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取统计组装阶段生产次数失败");
        err_msg("[%s:%d] 获取统计组装阶段生产次数失败 Fpack_id=[%s]", __FILE__,__LINE__,pack_id);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T2/actutal_down",actutal_down,sizeof(actutal_down));


	//统计出下载成功的台数(不同PID)
	snprintf(sql,sizeof(sql),"SELECT COUNT(DISTINCT Fpid) AS Fdown_success FROM adsdb5.t_firmware_download_record " \
	 			"WHERE Fpack_id  = \'%s\' AND  Fstate_node  IN (2, 3) ",pack_id);
	
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计下载成功的台数失败");
		err_msg("[%s:%d] 统计下载成功的台数失败 Fpack_id[%s]",
							__FILE__,__LINE__,pack_id);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T3");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取下载成功的台数失败");
        err_msg("[%s:%d] 获取下载成功的台数失败 Fpack_id=[%s]", __FILE__,__LINE__,pack_id);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T3/down_success",down_success,sizeof(down_success));

	//统计开始下载时间跟结束下载时间
	snprintf(sql,sizeof(sql),"SELECT MIN(Fbegin_time) AS Fstart_time, MAX(Fbegin_time) AS Fend_time FROM adsdb5.t_firmware_download_record " \
	 			"WHERE Fpack_id  = \'%s\'  ",pack_id);
	
	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计下载开始跟结束时间失败");
		err_msg("[%s:%d] 统计下载开始跟结束时间失败 Fpack_id[%s]",
							__FILE__,__LINE__,pack_id);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T4");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取开始下载时间跟结束下载时间失败");
        err_msg("[%s:%d] 获取开始下载时间跟结束下载时间失败 Fpack_id=[%s]", __FILE__,__LINE__,pack_id);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T4/start_time",start_time,sizeof(start_time));
	adsxml_GetElement(g_xmlhandle,"/ret/root/T4/end_time",end_time,sizeof(end_time));



	adsxml_SetElement(g_xmlhandle,"/outbuf/root/order_id",order_id);
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/start_time",start_time);
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/end_time",end_time);
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/plan_down",plan_down);
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/actual_down",actutal_down);
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/down_success",down_success);
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/pack_size",pack_size);

	commit_trans();
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: GetOrderMinPID
 *      Desc: 第233号-获取订单号里面最小的PID
 *      Auth: leize
 *      Date: 2025-07-28
 *-----------------------------------------------------------------------*/
short GetOrderMinPID()
{
	char tmpbuf[256];
	char order[128+1];
	char ass_pid[32+1];
	int nResult,nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(order);
	F_CLR_MEM(ass_pid);
	
	F_GET_XML_CGI(order,order);
	
	begin_trans();

	//查询订单号下最小的PID号
	snprintf(sql,sizeof(sql),"SELECT Forder,Fass_pid FROM adsdb5.t_log_record " \
	 			"WHERE Flog_type=2 AND Fresult =0 AND Fass_pid LIKE \'%s%%\' ORDER BY Fass_pid ASC LIMIT 1 ",order);

	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询下载记录表失败");
		err_msg("[%s:%d] 查询下载记录表失败 order[%s]",
							__FILE__,__LINE__,order);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"没有找到最小PID记录");
        err_msg("[%s:%d] 固件规则表没有记录 order=[%s]", __FILE__,__LINE__,order);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/ass_pid",ass_pid,sizeof(ass_pid));
	adsxml_SetElement(g_xmlhandle,"/outbuf/root/ass_pid",ass_pid);

	commit_trans();
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: UpdateUserFirst
 *      Desc: 第234号-更新用户首次进入状态
 *      Auth: leize
 *      Date: 2025-08-19
 *-----------------------------------------------------------------------*/
short UpdateUserFirst()
{
	char tmpbuf[256];
	char isFirst[16+1];
	char uid[32+1];
	int nResult,nRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(isFirst);
	F_CLR_MEM(uid);
	
	F_GET_XML_CGI(uid,uid);
	
	begin_trans();

	//查询
	snprintf(sql,sizeof(sql),"SELECT Fis_first FROM adsdb5.t_auth_user " \
	 			"WHERE Fstate=1 AND Fuid  = \'%s\' FOR UPDATE ",uid);

	nRet = adssql_query(sql,strlen(sql));
	if(nRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询用户信息表失败");
		err_msg("[%s:%d] 查询用户信息表失败 uid[%s]",
							__FILE__,__LINE__,uid);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取用户信息失败");
        err_msg("[%s:%d] 获取用户信息失败 uid=[%s]", __FILE__,__LINE__,uid);
        return (-1);
    }
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/is_first",isFirst,sizeof(isFirst));
	if(atoi(isFirst) == 1)
	{
		//更新记录
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_auth_user SET Fis_first=0 " \
				"WHERE Fstate=1 AND Fuid  = \'%s\' ",uid);
	    adssql_query(sql,strlen(sql));
	}

	adsxml_SetElement(g_xmlhandle,"/outbuf/root/isFirst",isFirst);
	commit_trans();
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: CheckPosName
 *      Desc: 第235号-检测机型是否存在
 *      Auth: leize
 *      Date: 2025-08-19
 *-----------------------------------------------------------------------*/
short CheckPosName()
{
	char tmpbuf[256];
	char pos_name[50+1];
	char id[32+1];
	char days[11];
	int nResult,iRet;
	int nIsNew = 0;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(pos_name);
	F_CLR_MEM(id);
	F_CLR_MEM(days);

	F_GET_XML_CGI(pos_name,pos_name);
	
	begin_trans();

	//查询
	snprintf(sql,sizeof(sql),"SELECT Fterm_name FROM adsdb5.t_term_model " \
	 			"WHERE Fterm_name  = \'%s\' ",pos_name);

	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询机型表失败");
		err_msg("[%s:%d] 查询机型表失败 pos_name[%s]",
							__FILE__,__LINE__,pos_name);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i < 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取机型表数据失败");
        err_msg("[%s:%d] 获取机型表数据失败 pos_name=[%s]", __FILE__,__LINE__,pos_name);
        return (-1);
    }
	if(i==0)//表示没有记录，需要插入
	{
		//申请流水
		ads_getdate(days);
		snprintf(id,sizeof(id),"%08s%08d",days,ads_get_seq(3, 1)); 
		snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_term_model SET \
				Fid            = \'%s\', \
				Fterm_name     = \'%s\', \
				Fcreate_time   = NOW()",
				id,pos_name);
		iRet = adssql_query(sql,strlen(sql));
		if( iRet == -1)
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
			strcpy(g_hostio.pub_errmsg,"插入机型表失败");
			err_msg("[%s:%d] 插入机型表失败",
				__FILE__,__LINE__);
			rollback_trans();
			return (-1);
		}
		F_SET_XML("/outbuf/root/is_new","1");
	}
	
	commit_trans();
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: InsertPosName
 *      Desc: 第236号-统计机型出货记录
 *      Auth: leize
 *      Date: 2025-08-19
 *-----------------------------------------------------------------------*/
short InsertPosName()
{
	char tmpbuf[256];
	char pos_name[50+1];
	char create_beg[20];
	char create_end[20];
	char Count[3];
	char year[5];
	char month[2+1];

	int nResult,iRet;
	int nTotal,nSuccess,nFail;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(pos_name);
	F_CLR_MEM(create_beg);
	F_CLR_MEM(create_end);
	F_CLR_MEM(Count);
	F_CLR_MEM(year);
	F_CLR_MEM(month);

	F_GET_XML_CGI(term_name,pos_name);
	F_GET_XML_CGI(create_beg,create_beg);
	F_GET_XML_CGI(create_end,create_end);
	F_GET_XML_CGI(year,year);
	F_GET_XML_CGI(month,month);

	
	F_CHECK_PUT("月份",month,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("年份",year,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("机型",pos_name,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("开始时间",create_beg,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("截止时间",create_end,ERR_TRANS_NO_ELEM);
	
	
	begin_trans();

	//查询该机型成功个数
	snprintf(sql,sizeof(sql),"SELECT COUNT(DISTINCT Fpos_sn) AS Funique_pos_sn_count FROM adsdb5.t_log_record " \
	 			"WHERE Flog_type =1 AND Fresult = 0 AND Fpos_name = \'%s\' AND " \
				"Fcreate_time >= \'%s\' AND Fcreate_time <= \'%s\'",pos_name,create_beg,create_end);
	adssql_query(sql,strlen(sql));
	strcpy(tmpbuf,"/ret/root/T1");
	iRet = adssql_fetch_resultxml_delF(tmpbuf);
	if (iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计成功记录失败");
		err_msg("[%s:%d] 统计成功记录失败",__FILE__,__LINE__);
		return (-1);
	}
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/unique_pos_sn_count",Count,sizeof(Count));
	err_msg("[%s:%d] Count = [%s]",__FILE__,__LINE__,Count);
	nSuccess = atoi(Count);
	



	//统计失败次数
	memset(sql,0x00,sizeof(sql));
	snprintf(sql,sizeof(sql),"SELECT COUNT(*) AS Flog_pack_fail_count FROM adsdb5.t_log_record " \
	 			"WHERE Flog_type =1 AND Fpos_name = \'%s\' AND " \
				"Fcreate_time >= \'%s\' AND Fcreate_time <= \'%s\'",pos_name,create_beg,create_end);
	adssql_query(sql,strlen(sql));
	strcpy(tmpbuf,"/ret/root/T2");
	iRet = adssql_fetch_resultxml_delF(tmpbuf);
	if (iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计成功记录失败");
		err_msg("[%s:%d] 统计成功记录失败",__FILE__,__LINE__);
		return (-1);
	}
	adsxml_GetElement(g_xmlhandle,"/ret/root/T2/log_pack_fail_count",Count,sizeof(Count));
	err_msg("[%s:%d] Count = [%s]",__FILE__,__LINE__,Count);
	nFail = atoi(Count);


	//总下载次数
	nTotal = nFail + nSuccess;

	//去判断有没有这个机型的记录，可能是第一次统计
	snprintf(sql,sizeof(sql),"SELECT Fterm_name FROM adsdb5.t_term_ship " \
	 			"WHERE Fterm_name  = \'%s\' AND Fyear= \'%s\' AND Fmonth=\'%s\' ",pos_name,year,month);

	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询机型出货表失败");
		err_msg("[%s:%d] 查询机型表失败 pos_name[%s]",
							__FILE__,__LINE__,pos_name);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T2");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i < 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取机型表数据失败");
        err_msg("[%s:%d] 获取机型表数据失败 pos_name=[%s]", __FILE__,__LINE__,pos_name);
        return (-1);
    }
	if(i==0)//表示没有记录，需要插入
	{
		memset(sql,0x00,sizeof(sql));
		snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_term_ship SET \
			Fterm_name   = \'%s\', \
			Fyear        = \'%s\', \
			Fmonth       = \'%s\', \
			Fcreate_time = NOW()",
			pos_name,year,month);
		iRet = adssql_query(sql,strlen(sql));
	}


	//开始更新
	snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_term_ship SET Fquantity = Fquantity + %d ,Fdown_count = Fdown_count + %d, Fdown_fail = Fdown_fail + %d " \
				"WHERE Fterm_name  = \'%s\' AND Fyear= \'%s\' AND Fmonth=\'%s\' ",nSuccess,nTotal,nFail,pos_name,year,month);
	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
		strcpy(g_hostio.pub_errmsg,"更新机型出货表失败");
		err_msg("[%s:%d] 更新机型出货表失败pos_name[%s]",
					__FILE__,__LINE__,pos_name);
		rollback_trans();
		return (-1);
	}

	
	commit_trans();
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: AlarmSet
 *      Desc: 第237号-告警设置
 *      Auth: leize
 *      Date: 2025-08-19
 *-----------------------------------------------------------------------*/
short AlarmSet()
{
	char tmpbuf[256];
	char type[50+1];
	char method[50+1];
	char message[512+1];
	char node[50+1];
	char id[32+1];
	char days[11];
	int nResult,iRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(type);
	F_CLR_MEM(method);
	F_CLR_MEM(message);
	F_CLR_MEM(node);
	F_CLR_MEM(id);
	F_CLR_MEM(days);

	F_GET_XML_CGI(type,type);
	F_GET_XML_CGI(method,method);
	F_GET_XML_CGI(node,node);
	F_GET_XML_CGI(message,message);
	
	begin_trans();

	//查询
	snprintf(sql,sizeof(sql),"SELECT Ftype FROM adsdb5.t_alarm_set " \
	 			"WHERE Ftype  = \'%s\' AND  Fnode  = \'%s\' ",type,node);

	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询告警设置表失败");
		err_msg("[%s:%d] 查询告警设置表失败 Ftype[%s]",
							__FILE__,__LINE__,type);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i < 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取告警设置表数据失败");
        err_msg("[%s:%d] 获取告警设置表数据失败 type=[%s]", __FILE__,__LINE__,type);
        return (-1);
    }
	if(i==0)//表示没有记录，需要插入
	{
		snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_alarm_set SET \
				Ftype         = \'%s\', \
				Fmethod       = \'%s\', \
				Fmessage      = ' ', \
				Fnode         = \'%s\', \
				Fcreate_time  = NOW()",
				type,method,node);
		
	}
	else
	{
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_alarm_set SET Fmethod = '%s' ,Fmessage = ' ' " \
				"WHERE Ftype  = \'%s\' AND Fnode= \'%s\'   ",method,type,node);
	
	}
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"告警设置表失败");
		err_msg("[%s:%d] 告警设置表失败",
				__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}

	commit_trans();
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: SetMessageBindUser
 *      Desc: 第238号-告警消息绑定人员
 *      Auth: leize
 *      Date: 2025-08-19
 *-----------------------------------------------------------------------*/
short SetMessageBindUser()
{
	char tmpbuf[256];
	char user_name[50+1];
	char method[50+1];
	char address[512+1];
	char id[32+1];
	char days[11];
	int nResult,iRet;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(user_name);
	F_CLR_MEM(method);
	F_CLR_MEM(address);
	F_CLR_MEM(id);
	F_CLR_MEM(days);

	F_GET_XML_CGI(user_name,user_name);
	F_GET_XML_CGI(method,method);
	F_GET_XML_CGI(address,address);

	F_CHECK_PUT(user_name,"user_name",ERR_TRANS_NO_ELEM);
	
	begin_trans();

	//查询
	snprintf(sql,sizeof(sql),"SELECT Fuser_name FROM adsdb5.t_mess_bind_user " \
	 			"WHERE Fuser_name  = \'%s\'  ",user_name);

	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询消息类型绑定表失败");
		err_msg("[%s:%d] 查询消息类型绑定表失败 user_name[%s]",
							__FILE__,__LINE__,user_name);
		rollback_trans();
		return (-1);
	}
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i < 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取查询消息类型绑定表数据失败");
        err_msg("[%s:%d] 获取查询消息类型绑定表数据失败 user_name=[%s]", __FILE__,__LINE__,user_name);
        return (-1);
    }
	if(i==0)//表示没有记录，需要插入
	{
		snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_mess_bind_user SET \
				Fuser_name    = \'%s\', \
				Fmethod       = \'%s\', \
				Faddress      = ' ', \
				Fcreate_time  = NOW()",
				user_name,method,address);
		
	}
	else
	{
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_mess_bind_user SET Fmethod = '%s' ,Faddress = '%s' ,Fupdate_time  = NOW() " \
				"WHERE Fuser_name  = \'%s\' ",method,address,user_name);
	
	}
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"消息类型绑定表操作失败");
		err_msg("[%s:%d] 消息类型绑定表操作失败",
				__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}

	commit_trans();
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: GetSerialNum
 *      Desc: 第239号-获取流水号
 *      Auth: leize
 *      Date: 2025-06-17
 *-----------------------------------------------------------------------*/
short GetSerialNum()
{
	char tmpbuf[128];
	char code[16+1];
	char days[11];
	char serialNum[16+1];
	int  nRet,nCode;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(code);
	F_CLR_MEM(days);
	F_CLR_MEM(serialNum);

	F_GET_XML_CGI(code,code);
	nCode = atoi(code);

	F_CHECK_PUT(code,"编码",ERR_TRANS_NO_ELEM);

	ads_getdate(days);
    //申请生成流水号  
    snprintf(serialNum,sizeof(serialNum),"%08s%08d",days,ads_get_seq(40, 1)); 
	
	F_SET_XML("/outbuf/root/id",serialNum);

	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: UpdateTermRecord
 *      Desc: 第240号-插入/更新生产概况表
 *      Auth: leize
 *      Date: 2025-08-19
 *-----------------------------------------------------------------------*/
short UpdateTermRecord()
{
	char tmpbuf[256];
	char posSn[32+1];
	char pos_name[16+1];
	char ass_pid[64+1];
	char pack_pid[64+1];
	char order[16+1];
	char cpusn[64+1];
	char factory[64+1];
	char trans_id[17];
	char produc_type[10+1];
	char days[11];
	char id[16+1];
	char node_result[2+1];
	char chrlog_type[10+1];
	int  result = 0;
	int  log_type = 0;
	int iRet;

	F_CLR_MEM(ass_pid);
	F_CLR_MEM(pack_pid);
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(days);
	F_CLR_MEM(posSn);
	F_CLR_MEM(factory);
	F_CLR_MEM(pos_name);
	F_CLR_MEM(order);
	F_CLR_MEM(cpusn);
	F_CLR_MEM(produc_type);
	F_CLR_MEM(node_result);
	F_CLR_MEM(chrlog_type);
	F_CLR_MEM(id);


	F_GET_XML_CGI(sn,posSn);
	F_GET_XML_CGI(pos_name,pos_name);
	F_GET_XML_CGI(pack_pid,pack_pid);
	F_GET_XML_CGI(ass_pid,ass_pid);
	F_GET_XML_CGI(order,order);
	F_GET_XML_CGI(cpusn,cpusn);
	F_GET_XML_CGI(produc_type,produc_type);

	F_CHECK_PUT(produc_type,"生产类型",ERR_TRANS_NO_ELEM);

	adsxml_GetElement(g_xmlhandle,"/inbuf/root/result",tmpbuf,sizeof(tmpbuf));
    result = atoi(tmpbuf);

	memset(tmpbuf,0x00,sizeof(tmpbuf));
	adsxml_GetElement(g_xmlhandle,"/inbuf/root/log_type",chrlog_type,sizeof(chrlog_type));
		

	if(strcmp(produc_type,"0")==0)//工厂生产日志类
	{
		log_type = atoi(chrlog_type);
		//先判断日志类型
		if(log_type == 1 && strlen(posSn)==0)//下机身号,没有机身号
			return 0;

		if(log_type == 2 && strlen(ass_pid)==0)//组装,没有组装PID
			return 0;
	}
	

	begin_trans();

	//查询
	if(strlen(ass_pid)!=0)
		snprintf(sql,sizeof(sql),"SELECT Fid,Fterm_name FROM adsdb5.t_term_reord " \
			"WHERE Fass_pid  = \'%s\' ORDER BY Fcreate_time ASC limit 1 ",ass_pid);
	else
		snprintf(sql,sizeof(sql),"SELECT Fid,Fterm_name FROM adsdb5.t_term_reord " \
	 		"WHERE  Fpos_sn = \'%s\' ORDER BY Fcreate_time ASC limit 1 ",posSn);

	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询工厂生产概况表失败");
		err_msg("[%s:%d] 查询工厂生产概况表失败 pos_name[%s]",
							__FILE__,__LINE__,pos_name);
		rollback_trans();
		return (-1);
	}
	
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i < 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取工厂生产概况表失败");
        err_msg("[%s:%d] 获取工厂生产概况表失败 pos_name=[%s]", __FILE__,__LINE__,pos_name);
		rollback_trans();
        return (-1);
    }
	if(i==0)//表示没有记录，需要插入
	{
		//申请流水
		ads_getdate(days);
		snprintf(id,sizeof(id),"%08s%08d",days,ads_get_seq(60, 1)); 
		snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_term_reord SET \
				Fid            = \'%s\', \
				Forder         = \'%s\', \
				Fterm_name     = \'%s\', \
				Fass_pid       = \'%s\', \
				Fpack_pid      = \'%s\', \
				Fpos_sn        = \'%s\', \
				Fcreate_time   = NOW()",
				id,order,pos_name,ass_pid,pack_pid,posSn);
		iRet = adssql_query(sql,strlen(sql));
		if( iRet == -1)
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
			strcpy(g_hostio.pub_errmsg,"插入工厂生产概况表失败");
			err_msg("[%s:%d] 插入工厂生产概况表失败",
				__FILE__,__LINE__);
			rollback_trans();
			return (-1);
		}
	}
	else
	{
		adsxml_GetElement(g_xmlhandle,"/ret/root/T1/id",id,sizeof(id));
	}

	if(result == 0)//成功
		strcpy(node_result,"S");
	else
		strcpy(node_result,"F");

	memset(sql,0x00,sizeof(sql));
	//开始判断更新
	if(strcmp(produc_type,"0")==0)//工厂生产日志类
	{
		if(log_type == 2)//组装
		{
			snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_term_reord SET Fac_result = '%s',Fass_pid= '%s',Forder='%s',Fpack_result='N',Fupdate_time  = NOW() " \
				"WHERE Fid  = \'%s\' ",node_result,ass_pid,order,id);
		}
		else if(log_type == 1)//下载机身号
			snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_term_reord SET Fpack_result = '%s',Fpos_sn= '%s' , Fpack_pid= '%s',Fupdate_time  = NOW() " \
				"WHERE Fid  = \'%s\' ",node_result,posSn,pack_pid,id);

		else if(log_type == 3)//还需要判断机型是否是KD系列，才能更新包装段
		{
			if(strstr(pos_name, "KD") == NULL && strstr(pos_name, "N620") == NULL)
				snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_term_reord SET Fac_result = '%s',Fupdate_time  = NOW() " \
					"WHERE Fid  = \'%s\' ",node_result,id);
			else
				snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_term_reord SET Fpack_result = '%s',Fupdate_time  = NOW() " \
					"WHERE Fid  = \'%s\' ",node_result,id);
		}
			

		else if(log_type==0)//日志类型是0
			snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_term_reord SET Fpack_result = '%s',Fupdate_time  = NOW() " \
				"WHERE Fid  = \'%s\' ",node_result,id);
	}
	else if(strcmp(produc_type,"1")==0)//数据采集
	{
		if(strcmp(chrlog_type,"SMT")==0)//贴片数据
		{
			snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_term_reord SET Fsmt_result = '%s',Fass_pid= '%s',Forder='%s',Fupdate_time  = NOW() " \
				"WHERE Fid  = \'%s\' ",node_result,ass_pid,order,id);
		}
		else if(strcmp(chrlog_type,"FAC")==0)//组装数据
			snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_term_reord SET Fac_result = '%s',Fass_pid= '%s',Fupdate_time  = NOW() " \
				"WHERE Fid  = \'%s\' ",node_result,ass_pid,id);

		else if(strcmp(chrlog_type,"PACK")==0)//包装数据
			snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_term_reord SET Fpack_result = '%s',Fpos_sn= '%s',Fupdate_time  = NOW() " \
				"WHERE Fid  = \'%s\' ",node_result,posSn,id);	
	}
	else if(strcmp(produc_type,"2")==0)//运行日志
	{
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_term_reord SET Fpack_result = '%s',Fpos_sn= '%s',Fupdate_time  = NOW() " \
				"WHERE Fid  = \'%s\' ",node_result,id);
	}

	if(strlen(sql)!=0)
	{
		iRet = adssql_query(sql,strlen(sql));
		if( iRet == -1)
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
			strcpy(g_hostio.pub_errmsg,"工厂生产概况表操作失败");
			err_msg("[%s:%d] 工厂生产概况表操作失败",
					__FILE__,__LINE__);
			rollback_trans();
			return (-1);
		}
	}
	

	commit_trans();
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: UpdateMessageList
 *      Desc: 第241号-更新消息列表
 *      Auth: leize
 *      Date: 2025-10-21
 *-----------------------------------------------------------------------*/
short UpdateMessageList()
{
	char tmpbuf[256];
	char type[16+1];
	char message[512+1];
	char days[11];
	char id[16+1];
	int iRet;

	
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(days);
	F_CLR_MEM(type);
	F_CLR_MEM(message);
	F_CLR_MEM(id);


	F_GET_XML_CGI(type,type);
	F_GET_XML_CGI(message,message);

	F_CHECK_PUT(type,"消息类型",ERR_TRANS_NO_ELEM);

	begin_trans();
	//申请流水
	ads_getdate(days);
	snprintf(id,sizeof(id),"%08s%08d",days,ads_get_seq(40, 1)); 
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_notice_list SET \
			Fid            = \'%s\', \
			Ftype          = \'%s\', \
			Fmessage       = \'%s\', \
			Fstatus        = 'NEW', \
			Fcreate_time   = NOW()",
			id,type,message);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入消息通知表失败");
		err_msg("[%s:%d] 插入消息通知表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}

	commit_trans();
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: GetTermProduceInfo
 *      Desc: 第242号-获取机型生产信息
 *      Auth: leize
 *      Date: 2025-11-17
 *-----------------------------------------------------------------------*/
short GetTermProduceInfo()
{
	char tmpbuf[256];
	char pos_name[50+1];
	char create_beg[20];
	char create_end[20];
	char Count[16+1];
	char year[5];
	char month[2+1];
	char lastmonth[2+1];
	char downloadTotal[32];

	int nResult,iRet,nYear,ndifference;
	int nTotal,nSuccess,nSeriFail,nNoSeriFail,nTotalFail,currMonthship,lastMonthship;

	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(pos_name);
	F_CLR_MEM(create_beg);
	F_CLR_MEM(create_end);
	F_CLR_MEM(Count);
	F_CLR_MEM(year);
	F_CLR_MEM(month);
	F_CLR_MEM(lastmonth);

	F_GET_XML_CGI(pos_name,pos_name);
	F_GET_XML_CGI(create_beg,create_beg);
	F_GET_XML_CGI(create_end,create_end);
	F_GET_XML_CGI(year,year);
	nYear = atoi(year);
	F_GET_XML_CGI(month,month);
	F_GET_XML_CGI(lastmonth,lastmonth);

	
	F_CHECK_PUT("月份",month,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("上月份",lastmonth,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("年份",year,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("机型",pos_name,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("开始时间",create_beg,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("截止时间",create_end,ERR_TRANS_NO_ELEM);

    begin_trans();

	//查询该机型总下载次数
	snprintf(sql,sizeof(sql),"SELECT COUNT(*) AS Ftotal_down FROM adsdb5.t_log_record " \
	 			"WHERE  Fpos_name = \'%s\'  AND Flog_type =1 AND  " \
				"Fcreate_time >= \'%s\' AND Fcreate_time <= \'%s\'",pos_name,create_beg,create_end);
	adssql_query(sql,strlen(sql));
	strcpy(tmpbuf,"/ret/root/T1");
	iRet = adssql_fetch_resultxml_delF(tmpbuf);
	if (iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计成功记录失败");
		err_msg("[%s:%d] 统计成功记录失败",__FILE__,__LINE__);
		return (-1);
	}
	adsxml_GetElement(g_xmlhandle,"/ret/root/T1/total_down",downloadTotal,sizeof(downloadTotal));
	err_msg("[%s:%d] 下载总次数downloadTotal = [%s]",__FILE__,__LINE__,downloadTotal);
	nTotal = atoi(downloadTotal);//总下载次数


	//查询该机型成功个数
	snprintf(sql,sizeof(sql),"SELECT COUNT(DISTINCT Fpos_sn) AS Funique_pos_sn_count FROM adsdb5.t_log_record " \
	 			"WHERE Fpos_name = \'%s\' AND Flog_type =1 AND Fresult = 0 AND " \
				"Fcreate_time >= \'%s\' AND Fcreate_time <= \'%s\'",pos_name,create_beg,create_end);
	adssql_query(sql,strlen(sql));
	strcpy(tmpbuf,"/ret/root/T2");
	iRet = adssql_fetch_resultxml_delF(tmpbuf);
	if (iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计成功记录失败");
		err_msg("[%s:%d] 统计成功记录失败",__FILE__,__LINE__);
		return (-1);
	}
	adsxml_GetElement(g_xmlhandle,"/ret/root/T2/unique_pos_sn_count",Count,sizeof(Count));
	err_msg("[%s:%d] Count = [%s]",__FILE__,__LINE__,Count);
	nSuccess = atoi(Count);//成功总数(年)
	

	//统计串口失败次数
	memset(sql,0x00,sizeof(sql));
	snprintf(sql,sizeof(sql),"SELECT COUNT(*) AS Flog_pack_fail_count FROM adsdb5.t_log_record " \
	 			"WHERE Fpos_name = \'%s\' AND Flog_type =1 AND Fresult BETWEEN 1 AND 3 AND " \
				"Fcreate_time >= \'%s\' AND Fcreate_time <= \'%s\'",pos_name,create_beg,create_end);
	adssql_query(sql,strlen(sql));
	strcpy(tmpbuf,"/ret/root/T3");
	iRet = adssql_fetch_resultxml_delF(tmpbuf);
	if (iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计成功记录失败");
		err_msg("[%s:%d] 统计成功记录失败",__FILE__,__LINE__);
		return (-1);
	}
	adsxml_GetElement(g_xmlhandle,"/ret/root/T3/log_pack_fail_count",Count,sizeof(Count));
	err_msg("[%s:%d] Count = [%s]",__FILE__,__LINE__,Count);
	nSeriFail = atoi(Count);//串口失败次数


	//总下载失败数
	nTotalFail = nTotal - nSuccess;
	//非串口失败数
	nNoSeriFail = nTotalFail - nSeriFail;

	//统计较上月的出货差
	memset(sql,0x00,sizeof(sql));
	snprintf(sql,sizeof(sql),"SELECT SUM(Fquantity) AS Fquantity FROM adsdb5.t_term_ship WHERE Fterm_name = '%s' AND Fyear = %d AND Fmonth = '%s' ; ",pos_name,nYear,month);
	adssql_query(sql,strlen(sql));
	strcpy(tmpbuf,"/ret/root/T4");
	iRet = adssql_fetch_resultxml_delF(tmpbuf);
	if (iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计成功记录失败");
		err_msg("[%s:%d] 统计成功记录失败",__FILE__,__LINE__);
		return (-1);
	}
	adsxml_GetElement(g_xmlhandle,"/ret/root/T4/quantity",Count,sizeof(Count));
	err_msg("[%s:%d] Count = [%s]",__FILE__,__LINE__,Count);
	currMonthship = atoi(Count);//本月出货数量

	memset(sql,0x00,sizeof(sql));
	snprintf(sql,sizeof(sql),"SELECT SUM(Fquantity) AS Fquantity FROM adsdb5.t_term_ship WHERE Fterm_name = '%s' AND Fyear = %d AND Fmonth = '%s'; ",pos_name,nYear,lastmonth);
	adssql_query(sql,strlen(sql));
	strcpy(tmpbuf,"/ret/root/T5");
	iRet = adssql_fetch_resultxml_delF(tmpbuf);
	if (iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"统计成功记录失败");
		err_msg("[%s:%d] 统计成功记录失败",__FILE__,__LINE__);
		return (-1);
	}
	adsxml_GetElement(g_xmlhandle,"/ret/root/T5/quantity",Count,sizeof(Count));
	err_msg("[%s:%d] Count = [%s]",__FILE__,__LINE__,Count);
	lastMonthship = atoi(Count);//上月出货数量

	ndifference = currMonthship-lastMonthship;
	
	sprintf(tmpbuf,"%d",nTotal);
	F_SET_XML("/outbuf/root/total",tmpbuf);//总下载次数
	sprintf(tmpbuf,"%d",nSuccess);
	F_SET_XML("/outbuf/root/success",tmpbuf);//出货总数
	sprintf(tmpbuf,"%d",nTotalFail);
	F_SET_XML("/outbuf/root/totalFail",tmpbuf);//失败总数
	sprintf(tmpbuf,"%d",nNoSeriFail);
	F_SET_XML("/outbuf/root/noSeriFail",tmpbuf);//非串口失败总数
	sprintf(tmpbuf,"%d",nSeriFail);
	F_SET_XML("/outbuf/root/SeriFail",tmpbuf);//串口类失败次数
	sprintf(tmpbuf,"%d",ndifference);
	F_SET_XML("/outbuf/root/difference",tmpbuf);//较上月出货数

	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: TermGoLogRecord
 *      Desc: 第243号-GO日志上传
 *      Auth: leize
 *      Date: 2025-11-04
 *-----------------------------------------------------------------------*/
short TermGoLogRecord()
{
	char pid[64+1];
	char id[16+1];
	char tmpbuf[256];
	char days[11];
	char filepath[256];
	char go_name[32+1];
	int nResult,iRet;

	F_CLR_MEM(id);
	F_CLR_MEM(pid);
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(days);
	F_CLR_MEM(filepath);
	F_CLR_MEM(go_name);
	
	F_GET_XML_CGI(pid,pid);
	F_GET_XML_CGI(go_name,go_name);
	F_GET_XML_CGI(filepath,filepath);

	F_CHECK_PUT("PID号",pid,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("GO名称",go_name,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("文件路径",filepath,ERR_TRANS_NO_ELEM);

	begin_trans();

	//申请流水
	ads_getdate(days);
	snprintf(id,sizeof(id),"%08s%08d",days,ads_get_seq(50, 1)); 
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_term_go_log SET \
			Fid         		 = \'%s\', \
			Fpid                 = \'%s\', \
			Fgo_name             = \'%s\', \
			File_path            = \'%s\', \
			Fcreate_time         = NOW()",
			id,pid,go_name,filepath);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入GO日志表失败");
		err_msg("[%s:%d] 插入GO日志表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}
 
	commit_trans();
 
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: CreateOrderChange
 *      Desc: 第244号-创建订单变化记录
 *      Auth: leize
 *      Date: 2025-11-04
 *-----------------------------------------------------------------------*/
short CreateOrderChange()
{
	char order[32+1];
	char tmpbuf[256];
	char state[32+1];
	char order_total[256];
	char pos_name[32+1];
	char factory[64+1];
	int nOrderNum,iRet;

	F_CLR_MEM(order);
	F_CLR_MEM(tmpbuf);
	F_CLR_MEM(state);
	F_CLR_MEM(order_total);
	F_CLR_MEM(pos_name);
	F_CLR_MEM(factory);
	
	F_GET_XML_CGI(order,order);
	F_GET_XML_CGI(pos_name,pos_name);
	F_GET_XML_CGI(state,state);
	F_GET_XML_CGI(order_total,order_total);
	F_GET_XML_CGI(factory,factory);

	F_CHECK_PUT("订单号",order,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("节点名称",state,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("机型",pos_name,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("订单总数",order_total,ERR_TRANS_NO_ELEM);

	nOrderNum = atoi(order_total);

	begin_trans();

	//申请流水
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_produce_change SET \
			Forder_id         	   = \'%s\', \
			Fpos_name              = \'%s\', \
			Fstate                 = \'%s\', \
			Factory                = \'%s\', \
			Forder_total           = %d, \
			Forder_num             = 1, \
			Fcreate_time           = NOW()",
			order,pos_name,state,factory,nOrderNum);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入生产变化表失败");
		err_msg("[%s:%d] 插入生产变化表失败",
			__FILE__,__LINE__);
		rollback_trans();
		return (-1);
	}
	commit_trans();
 
	return 0;
}



/*-----------------------------------------------------------------------
 * Function Name: SaveAPInfo
 *      Desc: 第245号-保存AP历史数据
 *      Auth: leize
 *      Date: 2025-11-04
 *-----------------------------------------------------------------------*/
short SaveAPInfo()
{
	char collect_time[32+1];
	char ac_ip[256];
	char ap_id[32+1];
	char ap_name[256];
	char ap_ip[64+1];
	char status[32+1];
	char cpu[64+1];
	char memory[64+1];
	char upload[64+1];
	char download[64+1];
	char run_time[64+1];
	char online_time[64+1];
	char remark[512+1];
	int nCpu,nMemory;
	long long nUpload,nDownload;
	long long nRunTime,nOnlineTime;
	int iRet;

	F_CLR_MEM(collect_time);
	F_CLR_MEM(ac_ip);
	F_CLR_MEM(ap_id);
	F_CLR_MEM(ap_name);
	F_CLR_MEM(ap_ip);
	F_CLR_MEM(status);
	F_CLR_MEM(cpu);
	F_CLR_MEM(memory);
	F_CLR_MEM(upload);
	F_CLR_MEM(download);
	F_CLR_MEM(run_time);
	F_CLR_MEM(online_time);
	F_CLR_MEM(remark);
	
	F_GET_XML_CGI(collect_time,collect_time);
	F_GET_XML_CGI(ac_ip,ac_ip);
	F_GET_XML_CGI(ap_id,ap_id);
	F_GET_XML_CGI(ap_name,ap_name);
	F_GET_XML_CGI(ap_ip,ap_ip);
	F_GET_XML_CGI(status,status);
	F_GET_XML_CGI(cpu,cpu);
	F_GET_XML_CGI(memory,memory);
	F_GET_XML_CGI(upload,upload);
	F_GET_XML_CGI(download,download);
	F_GET_XML_CGI(run_time,run_time);
	F_GET_XML_CGI(online_time,online_time);
	F_GET_XML_CGI(remark,remark);

	F_CHECK_PUT("AC的IP",ac_ip,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("AP的ID",ap_id,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("采集时间",collect_time,ERR_TRANS_NO_ELEM);

	//转换数值类型
	nCpu = atoi(cpu);
	nMemory = atoi(memory);
	nUpload = atoll(upload);
	nDownload = atoll(download);
	nRunTime = atoll(run_time);
	nOnlineTime = atoll(online_time);

	begin_trans();

	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_ac_ap_info SET \
			Fcollect_time         = \'%s\', \
			Fac_ip                = \'%s\', \
			Fap_id                = \'%s\', \
			Fap_name              = \'%s\', \
			Fap_ip                = \'%s\', \
			Fstatus               = \'%s\', \
			Fcpu                  = %d, \
			Fmemory               = %d, \
			Fupload               = %lld, \
			Fdownload             = %lld, \
			Frun_time             = %lld, \
			Fonline_time          = %lld, \
			Fremark               = \'%s\', \
			Fcreate_time          = NOW()",
			collect_time,ac_ip,ap_id,ap_name,ap_ip,status,nCpu,nMemory,nUpload,nDownload,nRunTime,nOnlineTime,remark);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入AP信息表失败");
		err_msg("[%s:%d] 插入AP信息表失败 sql[%s]",
			__FILE__,__LINE__,sql);
		rollback_trans();
		return (-1);
	}
	commit_trans();
 
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: SaveACInfo
 *      Desc: 第246号-保存AC数据
 *      Auth: leize
 *      Date: 2025-11-04
 *-----------------------------------------------------------------------*/
short SaveACInfo()
{
	char collect_time[32+1];
	char ac_ip[256];
	char total_ap_count[64+1];
	char online_ap_count[64+1];
	char offline_ap_count[64+1];
	char fault_ap_count[64+1];
	char total_users[64+1];
	char avg_cpu[64+1];
	char avg_memory[64+1];
	char total_upload_today[64+1];
	char total_download_today[64+1];
	char total_upload_month[64+1];
	char total_download_month[64+1];
	char station_assoc_sum[64+1];
	char station_assoc_fail_sum[64+1];
	char station_reassoc_sum[64+1];
	char station_assoc_rejected_sum[64+1];
	char station_ex_deauthen_sum[64+1];
	char remark[1024+1];
	
	int nTotalApCount,nOnlineApCount,nOfflineApCount,nFaultApCount;
	int nTotalUsers,nAvgCpu,nAvgMemory;
	long long nTotalUploadToday,nTotalDownloadToday;
	long long nTotalUploadMonth,nTotalDownloadMonth;
	long long nStationAssocSum,nStationAssocFailSum;
	long long nStationReassocSum,nStationAssocRejectedSum;
	long long nStationExDeauthenSum;
	int iRet;

	F_CLR_MEM(collect_time);
	F_CLR_MEM(ac_ip);
	F_CLR_MEM(total_ap_count);
	F_CLR_MEM(online_ap_count);
	F_CLR_MEM(offline_ap_count);
	F_CLR_MEM(fault_ap_count);
	F_CLR_MEM(total_users);
	F_CLR_MEM(avg_cpu);
	F_CLR_MEM(avg_memory);
	F_CLR_MEM(total_upload_today);
	F_CLR_MEM(total_download_today);
	F_CLR_MEM(total_upload_month);
	F_CLR_MEM(total_download_month);
	F_CLR_MEM(station_assoc_sum);
	F_CLR_MEM(station_assoc_fail_sum);
	F_CLR_MEM(station_reassoc_sum);
	F_CLR_MEM(station_assoc_rejected_sum);
	F_CLR_MEM(station_ex_deauthen_sum);
	F_CLR_MEM(remark);
	
	F_GET_XML_CGI(collect_time,collect_time);
	F_GET_XML_CGI(ac_ip,ac_ip);
	F_GET_XML_CGI(total_ap_count,total_ap_count);
	F_GET_XML_CGI(online_ap_count,online_ap_count);
	F_GET_XML_CGI(offline_ap_count,offline_ap_count);
	F_GET_XML_CGI(fault_ap_count,fault_ap_count);
	F_GET_XML_CGI(total_users,total_users);
	F_GET_XML_CGI(avg_cpu,avg_cpu);
	F_GET_XML_CGI(avg_memory,avg_memory);
	F_GET_XML_CGI(total_upload_today,total_upload_today);
	F_GET_XML_CGI(total_download_today,total_download_today);
	F_GET_XML_CGI(total_upload_month,total_upload_month);
	F_GET_XML_CGI(total_download_month,total_download_month);
	F_GET_XML_CGI(station_assoc_sum,station_assoc_sum);
	F_GET_XML_CGI(station_assoc_fail_sum,station_assoc_fail_sum);
	F_GET_XML_CGI(station_reassoc_sum,station_reassoc_sum);
	F_GET_XML_CGI(station_assoc_rejected_sum,station_assoc_rejected_sum);
	F_GET_XML_CGI(station_ex_deauthen_sum,station_ex_deauthen_sum);
	F_GET_XML_CGI(remark,remark);

	F_CHECK_PUT("AC的IP",ac_ip,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("采集时间",collect_time,ERR_TRANS_NO_ELEM);

	//转换数值类型
	nTotalApCount = atoi(total_ap_count);
	nOnlineApCount = atoi(online_ap_count);
	nOfflineApCount = atoi(offline_ap_count);
	nFaultApCount = atoi(fault_ap_count);
	nTotalUsers = atoi(total_users);
	nAvgCpu = atoi(avg_cpu);
	nAvgMemory = atoi(avg_memory);
	nTotalUploadToday = atoll(total_upload_today);
	nTotalDownloadToday = atoll(total_download_today);
	nTotalUploadMonth = atoll(total_upload_month);
	nTotalDownloadMonth = atoll(total_download_month);
	nStationAssocSum = atoll(station_assoc_sum);
	nStationAssocFailSum = atoll(station_assoc_fail_sum);
	nStationReassocSum = atoll(station_reassoc_sum);
	nStationAssocRejectedSum = atoll(station_assoc_rejected_sum);
	nStationExDeauthenSum = atoll(station_ex_deauthen_sum);

	begin_trans();

	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_ac_controller_stats SET \
			Fcollect_time              = \'%s\', \
			Fac_ip                    = \'%s\', \
			Ftotal_ap_count           = %d, \
			Fonline_ap_count          = %d, \
			Foffline_ap_count         = %d, \
			Ffault_ap_count           = %d, \
			Ftotal_users              = %d, \
			Favg_cpu                  = %d, \
			Favg_memory               = %d, \
			Ftotal_upload_today       = %lld, \
			Ftotal_download_today     = %lld, \
			Ftotal_upload_month       = %lld, \
			Ftotal_download_month     = %lld, \
			Fstation_assoc_sum        = %lld, \
			Fstation_assoc_fail_sum   = %lld, \
			Fstation_reassoc_sum     = %lld, \
			Fstation_assoc_rejected_sum = %lld, \
			Fstation_ex_deauthen_sum = %lld, \
			Fremark                  = \'%s\', \
			Fcreate_time             = NOW()",
			collect_time,ac_ip,
			nTotalApCount,nOnlineApCount,nOfflineApCount,nFaultApCount,
			nTotalUsers,nAvgCpu,nAvgMemory,
			nTotalUploadToday,nTotalDownloadToday,
			nTotalUploadMonth,nTotalDownloadMonth,
			nStationAssocSum,nStationAssocFailSum,
			nStationReassocSum,nStationAssocRejectedSum,
			nStationExDeauthenSum,remark);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入AC控制器统计数据表失败");
		err_msg("[%s:%d] 插入AC控制器统计数据表失败 sql[%s]",
			__FILE__,__LINE__,sql);
		rollback_trans();
		return (-1);
	}
	commit_trans();
 
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: SaveACPeakTraffic
 *      Desc: 第247号-保存AC峰值记录
 *      Auth: leize
 *      Date: 2025-11-04
 *-----------------------------------------------------------------------*/
short SaveACPeakTraffic()
{
	char ac_ip[256];
	char date[32+1];
	char peak_traffic[256];
	char peak_time[64+1];
	char tmpbuf[256+1];
	int iRet;
	int i;
	long long nPeak_traffic;

	F_CLR_MEM(ac_ip);
	F_CLR_MEM(date);
	F_CLR_MEM(peak_traffic);
	F_CLR_MEM(peak_time);
	F_CLR_MEM(tmpbuf);
	
	F_GET_XML_CGI(ac_ip,ac_ip);
	F_GET_XML_CGI(date,date);
	F_GET_XML_CGI(peak_traffic,peak_traffic);
	F_GET_XML_CGI(peak_time,peak_time);
	
	F_CHECK_PUT("AC的IP",ac_ip,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("日期",date,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("峰值流量",peak_traffic,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("峰值时间",peak_time,ERR_TRANS_NO_ELEM);

	nPeak_traffic = atoll(peak_traffic);
	
	begin_trans();

	//先根据AC IP和日期查询是否有记录（唯一索引是Fac_ip和Fdate的组合）
	snprintf(sql,sizeof(sql),"SELECT Fid FROM adsdb5.t_ac_controller_peak_traffic WHERE Fac_ip = \'%s\' AND Fdate = \'%s\' FOR UPDATE",ac_ip,date);

	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询AC峰值流量表失败");
		err_msg("[%s:%d] 查询AC峰值流量表失败 ac_ip[%s] date[%s]",
							__FILE__,__LINE__,ac_ip,date);
		rollback_trans();
		return (-1);
	}
	
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i < 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取AC峰值流量表失败");
        err_msg("[%s:%d] 获取AC峰值流量表失败 ac_ip[%s] date[%s]", __FILE__,__LINE__,ac_ip,date);
		rollback_trans();
        return (-1);
    }
	else if(i==0)//表示没有记录，需要插入
	{
		snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_ac_controller_peak_traffic SET \
			Fac_ip                = \'%s\', \
			Fdate                 = \'%s\', \
			Fpeak_traffic         = %lld, \
			Fpeak_time            = \'%s\', \
			Fupdate_time          = NOW()",
			ac_ip,date,nPeak_traffic,peak_time);
		iRet = adssql_query(sql,strlen(sql));
		if( iRet == -1)
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
			strcpy(g_hostio.pub_errmsg,"插入AC峰值表失败");
			err_msg("[%s:%d] 插入AC峰值表失败 sql[%s]",
				__FILE__,__LINE__,sql);
			rollback_trans();
			return (-1);
		}
	}
	else//有记录，需要更新峰值流量和峰值时间
	{
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_ac_controller_peak_traffic SET \
			Fpeak_traffic         = %lld, \
			Fpeak_time            = \'%s\', \
			Fupdate_time          = NOW() \
			WHERE Fac_ip = \'%s\' AND Fdate = \'%s\'",
			nPeak_traffic,peak_time,ac_ip,date);
		iRet = adssql_query(sql,strlen(sql));
		if(iRet == -1) 
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
			strcpy(g_hostio.pub_errmsg,"更新AC峰值表失败");
			err_msg("[%s:%d] 更新AC峰值表失败 sql[%s]",
					__FILE__,__LINE__,sql);
			rollback_trans();
			return (-1);
		}
	}

	commit_trans();
 
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: SaveAPTodayTraffic
 *      Desc: 第248号-保存AP今日记录
 *      Auth: leize
 *      Date: 2025-11-04
 *-----------------------------------------------------------------------*/
short SaveAPTodayTraffic()
{
	char ac_ip[64+1];
	char ap_id[32+1];
	char date[32+1];
	char today_upload[64+1];
	char today_download[64+1];
	char first_upload[64+1];
	char first_download[64+1];
	char last_upload[64+1];
	char last_download[64+1];
	char first_time[32+1];
	char last_time[32+1];
	char tmpbuf[256+1];
	int iRet;
	int i;
	long long nTodayUpload,nTodayDownload;
	long long nFirstUpload,nFirstDownload;
	long long nLastUpload,nLastDownload;

	F_CLR_MEM(ac_ip);
	F_CLR_MEM(ap_id);
	F_CLR_MEM(date);
	F_CLR_MEM(today_upload);
	F_CLR_MEM(today_download);
	F_CLR_MEM(first_upload);
	F_CLR_MEM(first_download);
	F_CLR_MEM(last_upload);
	F_CLR_MEM(last_download);
	F_CLR_MEM(first_time);
	F_CLR_MEM(last_time);
	F_CLR_MEM(tmpbuf);
	
	F_GET_XML_CGI(ac_ip,ac_ip);
	F_GET_XML_CGI(ap_id,ap_id);
	F_GET_XML_CGI(date,date);
	F_GET_XML_CGI(today_upload,today_upload);
	F_GET_XML_CGI(today_download,today_download);
	F_GET_XML_CGI(first_upload,first_upload);
	F_GET_XML_CGI(first_download,first_download);
	F_GET_XML_CGI(last_upload,last_upload);
	F_GET_XML_CGI(last_download,last_download);
	F_GET_XML_CGI(first_time,first_time);
	F_GET_XML_CGI(last_time,last_time);
	
	F_CHECK_PUT("AC的IP",ac_ip,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("AP的ID",ap_id,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("日期",date,ERR_TRANS_NO_ELEM);

	//转换数值类型
	nTodayUpload = atoll(today_upload);
	nTodayDownload = atoll(today_download);
	nFirstUpload = atoll(first_upload);
	nFirstDownload = atoll(first_download);
	nLastUpload = atoll(last_upload);
	nLastDownload = atoll(last_download);
	
	begin_trans();

	//先根据AC IP、AP ID和日期查询是否有记录（唯一索引是Fac_ip、Fap_id和Fdate的组合）
	snprintf(sql,sizeof(sql),"SELECT Fid FROM adsdb5.t_ac_ap_today_traffic WHERE Fac_ip = \'%s\' AND Fap_id = \'%s\' AND Fdate = \'%s\' FOR UPDATE",ac_ip,ap_id,date);

	iRet = adssql_query(sql,strlen(sql));
	if(iRet == -1) 
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
		strcpy(g_hostio.pub_errmsg,"查询AP今日流量表失败");
		err_msg("[%s:%d] 查询AP今日流量表失败 ac_ip[%s] ap_id[%s] date[%s]",
							__FILE__,__LINE__,ac_ip,ap_id,date);
		rollback_trans();
		return (-1);
	}
	
	strcpy(tmpbuf,"/ret/root/T1");
	i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i < 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取AP今日流量表失败");
        err_msg("[%s:%d] 获取AP今日流量表失败 ac_ip[%s] ap_id[%s] date[%s]", __FILE__,__LINE__,ac_ip,ap_id,date);
		rollback_trans();
        return (-1);
    }
	else if(i==0)//表示没有记录，需要插入
	{
		snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_ac_ap_today_traffic SET \
			Fac_ip                = \'%s\', \
			Fap_id                = \'%s\', \
			Fdate                 = \'%s\', \
			Ftoday_upload         = %lld, \
			Ftoday_download       = %lld, \
			Ffirst_upload         = %lld, \
			Ffirst_download       = %lld, \
			Flast_upload          = %lld, \
			Flast_download        = %lld, \
			Ffirst_time           = \'%s\', \
			Flast_time            = \'%s\', \
			Fupdate_time          = NOW()",
			ac_ip,ap_id,date,
			nTodayUpload,nTodayDownload,
			nFirstUpload,nFirstDownload,
			nLastUpload,nLastDownload,
			first_time,last_time);
		iRet = adssql_query(sql,strlen(sql));
		if( iRet == -1)
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
			strcpy(g_hostio.pub_errmsg,"插入AP今日流量表失败");
			err_msg("[%s:%d] 插入AP今日流量表失败 sql[%s]",
				__FILE__,__LINE__,sql);
			rollback_trans();
			return (-1);
		}
	}
	else//有记录，需要更新（today_upload和today_download是增量，需要累加）
	{
		snprintf(sql,sizeof(sql),"UPDATE adsdb5.t_ac_ap_today_traffic SET \
			Ftoday_upload         = Ftoday_upload + %lld, \
			Ftoday_download       = Ftoday_download + %lld, \
			Flast_upload          = %lld, \
			Flast_download        = %lld, \
			Flast_time            = \'%s\', \
			Fupdate_time          = NOW() \
			WHERE Fac_ip = \'%s\' AND Fap_id = \'%s\' AND Fdate = \'%s\'",
			nTodayUpload,nTodayDownload,
			nLastUpload,nLastDownload,
			last_time,ac_ip,ap_id,date);
		iRet = adssql_query(sql,strlen(sql));
		if(iRet == -1) 
		{
			strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_UPDATE);
			strcpy(g_hostio.pub_errmsg,"更新AP今日流量表失败");
			err_msg("[%s:%d] 更新AP今日流量表失败 sql[%s]",
					__FILE__,__LINE__,sql);
			rollback_trans();
			return (-1);
		}
	}

	commit_trans();
 
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: SavehostryTraffic
 *      Desc: 第249号-保存AC流量趋势历史记录
 *      Auth: leize
 *      Date: 2025-11-04
 *-----------------------------------------------------------------------*/
short SavehostryTraffic()
{
	char collect_time[64+1];
	char ac_ip[64+1];
	char upload_speed[64+1];
	char download_speed[64+1];
	char tmpbuf[256+1];
	int iRet;
	int i;
	long long nUpload_speed,nDownload_speed;


	F_CLR_MEM(ac_ip);
	F_CLR_MEM(upload_speed);
	F_CLR_MEM(collect_time);
	F_CLR_MEM(download_speed);
	F_CLR_MEM(tmpbuf);
	
	F_GET_XML_CGI(collect_time,collect_time);
	F_GET_XML_CGI(ac_ip,ac_ip);
	F_GET_XML_CGI(upload_speed,upload_speed);
	F_GET_XML_CGI(download_speed,download_speed);
	
	F_CHECK_PUT("AC的IP",ac_ip,ERR_TRANS_NO_ELEM);
	F_CHECK_PUT("采集时间",collect_time,ERR_TRANS_NO_ELEM);

	//转换数值类型
	nUpload_speed = atoll(upload_speed);
	nDownload_speed = atoll(download_speed);

	begin_trans();

	
	snprintf(sql,sizeof(sql),"INSERT INTO adsdb5.t_ac_traffic_trend SET \
			Fcollect_time     = \'%s\', \
			Fac_ip            = \'%s\', \
			Fupload_speed     = %lld, \
			Fdownload_speed   = %lld, \
			Fcreate_time      = NOW()",
			collect_time,ac_ip,nUpload_speed,nDownload_speed);
	iRet = adssql_query(sql,strlen(sql));
	if( iRet == -1)
	{
		strcpy(g_hostio.pub_errcode,ERR_TRANS_SQL_ADD);
		strcpy(g_hostio.pub_errmsg,"插入流量趋势表失败");
		err_msg("[%s:%d] 插入流量趋势表失败 sql[%s]",
			__FILE__,__LINE__,sql);
		rollback_trans();
		return (-1);
	}
	
	commit_trans();
 
	return 0;
}
