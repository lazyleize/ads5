#include "ads_head.h"
#include "fn_all.h"
#include "err_auth.h"
#include "fn_auth.h"
#include "comm_auth.h"

/*-----------------------------------------------------------------------
 * Function Name: CommAuthGetUidByName
 *          Desc: 根据用户名查询UID
 *          Auth: JiaYeHui
 *          Date: 2014-01-22
 *-----------------------------------------------------------------------*/
short CommAuthGetUidByName(char *uin,char *uid)
{
        int  i;
        char tmpbuf[64];

        memset(tmpbuf,0x00,sizeof(tmpbuf));

        if (uin == NULL ||  strlen(uin) == 0)
        {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
                strcpy(g_hostio.pub_errmsg,"用户名不符合");
                err_msg("[%s:%d] 用户名不符合 uin=[%s]", __FILE__,__LINE__,uin);
                return (-1);
        }
        snprintf(sql,sizeof(sql),"select Fuid from adsdb5.t_auth_user_name "
                        "where Fname=\'%s\' ",uin);

        if(adssql_query(sql,strlen(sql))==-1)
        {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"根据用户名查询UID失败");
                err_msg("[%s:%d] 根据用户名查询UID失败 Fname=[%s]", __FILE__,__LINE__,uin);
                return (-1);
        }

        strcpy(tmpbuf,"/ret/root");
        i = adssql_fetch_resultxml_delF(tmpbuf);
        if( i == -1)
        {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"根据用户名查询UID失败");
                err_msg("[%s:%d] 根据用户名查询UID失败 Fname=[%s]", __FILE__,__LINE__,uin);

                return (-1);
        }
        else if(i == 0)
        {
                err_msg("[%s:%d] 根据用户名查询UID失败 Fname=[%s]", __FILE__,__LINE__,uin);
                return (-1);
        }
        strcat(tmpbuf,"/uid");
        adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
        memcpy(uid,sql,strlen(sql));
        return (0);
}

/*-----------------------------------------------------------------------
 * Function Name: CommAppAuthGetUidByName
 *          Desc: 根据用户名查询UID
 *          Auth: LeiZe
 *          Date: 2022-06-22
 *-----------------------------------------------------------------------*/
short CommAppAuthGetUidByName(char *name)
{
	int  i;
    char tmpbuf[64];

    memset(tmpbuf,0x00,sizeof(tmpbuf));

    if (name == NULL ||  strlen(name) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
        strcpy(g_hostio.pub_errmsg,"用户名不符合");
        err_msg("[%s:%d] 用户名不符合 name=[%s]", __FILE__,__LINE__,name);
        return (-1);
    }
    snprintf(sql,sizeof(sql),"select Fuid from adsdb5.t_app_user "
                    "where Fname=\'%s\' ",name);

    if(adssql_query(sql,strlen(sql))==-1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"根据用户名查询UID失败");
        err_msg("[%s:%d] 根据用户名查询UID失败 Fname=[%s]", __FILE__,__LINE__,name);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root");
    i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"根据用户名查询UID失败");
        err_msg("[%s:%d] 根据用户名查询UID失败 Fname=[%s]", __FILE__,__LINE__,name);

        return (-1);
    }
    else if(i == 0)
    {
        err_msg("[%s:%d] 根据用户名查询UID Fname=[%s],可以注册", __FILE__,__LINE__,name);
        return (-1);
    }
    return (0);
}

/*-----------------------------------------------------------------------
 * Function Name: CommAuthGetUidByMobile
 *          Desc: 根据手机号查询UID
 *          Auth: JiaYeHui
 *          Date: 2014-01-20
 *-----------------------------------------------------------------------*/
short CommAuthGetUidByMobile(char *uin,char *uid)
{
        int  i;
        char tmpbuf[64];

        memset(tmpbuf,0x00,sizeof(tmpbuf));

        if (uin == NULL ||  strlen(uin) == 0)
        {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
                strcpy(g_hostio.pub_errmsg,"手机号不符合");
                err_msg("[%s:%d] 手机号不符合 uin=[%s]", __FILE__,__LINE__,uin);
                return (-1);
        }
        snprintf(sql,sizeof(sql),"select Fuid from adsdb5.t_auth_user_mobile " \
                        "where Fmobile=\'%s\' ",uin);
        if(adssql_query(sql,strlen(sql))==-1)
        {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"根据用户名查询UID失败");
                err_msg("[%s:%d] 根据用户名查询UID失败 Fname=[%s]", __FILE__,__LINE__,uin);
                return (-1);
        }

        strcpy(tmpbuf,"/ret/root");
        i = adssql_fetch_resultxml_delF(tmpbuf);
        if( i == -1)
        {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"根据用户名查询UID失败");
                err_msg("[%s:%d] 根据用户名查询UID失败 Fname=[%s]", __FILE__,__LINE__,uin);

                return (-1);
        }
        else if(i == 0)
        {
                return (-1);
        }
        strcat(tmpbuf,"/uid");
        adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
        memcpy(uid,sql,strlen(sql));
        return (0);
}

/*-----------------------------------------------------------------------
 * Function Name: CommAuthGetUidByEmail
 *          Desc: 根据邮箱查询UID
 *          Auth: JiaYeHui
 *          Date: 2014-01-22
 *-----------------------------------------------------------------------*/
short CommAuthGetUidByEmail(char *uin,char *uid)
{
        int  i;
        char tmpbuf[64];

        memset(tmpbuf,0x00,sizeof(tmpbuf));

        if (uin == NULL || strlen(uin) == 0) {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
                strcpy(g_hostio.pub_errmsg,"邮箱名不符合");
                err_msg("[%s:%d] 邮箱名不符合 uin=[%s]", __FILE__,__LINE__,uin);
                return (-1);
        }

        snprintf(sql,sizeof(sql),"select Fuid from adsdb5.t_auth_user_email " \
                        "where Femail=\'%s\' ",uin);

        if(adssql_query(sql,strlen(sql))==-1)
        {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"根据用户名查询UID失败");
                err_msg("[%s:%d] 根据用户名查询UID失败 Fname=[%s]", __FILE__,__LINE__,uin);
                return (-1);
        }

        strcpy(tmpbuf,"/ret/root");
        i = adssql_fetch_resultxml_delF(tmpbuf);
        if( i == -1)
        {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"根据用户名查询UID失败");
                err_msg("[%s:%d] 根据用户名查询UID失败 Fname=[%s]", __FILE__,__LINE__,uin);

                return (-1);
        }
        else if(i == 0)
        {
                return (-1);
        }
        strcat(tmpbuf,"/uid");
        adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
        memcpy(uid,sql,strlen(sql));
        return (0);
}


/*-----------------------------------------------------------------------
 * Function Name: CommAuthGetUidByUin 
 *          Desc: 通过uin查询uid
 *          Auth: JiaYeHui
 *          Date: 2014-02-12
 *-----------------------------------------------------------------------*/
short CommAuthGetUidByUin(char *uin,char *uid)
{

        if(strstr(uin, "@"))   /*email 登陆*/
        {
                if(0!=CommAuthGetUidByEmail(uin,uid))
                {
                        err_msg("[%s:%d] 该邮箱名未注册 [%s]",__FILE__,__LINE__,uin);
                        return (-1);
                }    
        }
        else if(ads_isnum(uin)) /*手机号登陆*/
        {
                if(0!=CommAuthGetUidByMobile(uin,uid))
                {
                        err_msg("[%s:%d] 该手机号未注册 [%s]",__FILE__,__LINE__,uin);
                        return (-1);
                }    
        }
        else /*用户名登陆*/
        {
                if(0!=CommAuthGetUidByName(uin,uid))
                {
                        err_msg("[%s:%d] 该用户名未注册 [%s]",__FILE__,__LINE__,uin);
                        return (-1);
                }    
        }

        return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: CommCheckVericode
 *          Desc: 检查手机验证码
 *          Auth: Jerry
 *          Date: 2014-04-22
 *-----------------------------------------------------------------------*/
short CommCheckVericode(char *mobile,char *vericode)
{
	return 0;		
}

short CommAuthFactory(char *factory_id)
{
	int nState;
	int  i;
    char tmpbuf[64];

    memset(tmpbuf,0x00,sizeof(tmpbuf));

    if (factory_id == NULL ||  strlen(factory_id) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
        strcpy(g_hostio.pub_errmsg,"工厂ID不符合");
        err_msg("[%s:%d] 工厂ID不符合 factory_id=[%s]", __FILE__,__LINE__,factory_id);
        return (-1);
    }
    snprintf(sql,sizeof(sql),"select Factory_id,Fstatus from adsdb5.t_auth_factory "
                    "where Factory_id=\'%s\' ",factory_id);

    if(adssql_query(sql,strlen(sql))==-1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询工厂信息失败");
        err_msg("[%s:%d] 查询工厂信息失败 factory_id=[%s]", __FILE__,__LINE__,factory_id);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root");
    i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询工厂信息失败");
        err_msg("[%s:%d] 查询工厂信息失败 factory_id=[%s]", __FILE__,__LINE__,factory_id);

        return (-1);
    }
    else if(i == 0)
    {
        err_msg("[%s:%d] 查询工厂信息失败 factory_id=[%s],不可以使用", __FILE__,__LINE__,factory_id);
        return (-1);
    }
    return (0);
}


/*-----------------------------------------------------------------------
 * Function Name: CommGetFactoryById
 *          Desc: 获取工厂名称
 *          Auth: LeiZe
 *          Date: 2022-06-22
 *-----------------------------------------------------------------------*/
short CommGetFactoryById(char *factory_id,char* factory)
{
	int nState;
	int  i;
    char tmpbuf[64];

    memset(tmpbuf,0x00,sizeof(tmpbuf));

    if (factory_id == NULL ||  strlen(factory_id) == 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_UIN);
        strcpy(g_hostio.pub_errmsg,"工厂ID不符合");
        err_msg("[%s:%d] 工厂ID不符合 factory_id=[%s]", __FILE__,__LINE__,factory_id);
        return (-1);
    }
    snprintf(sql,sizeof(sql),"select Factory_id,Fstatus,Factory_name from adsdb5.t_auth_factory "
                    "where Factory_id=\'%s\' ",factory_id);

    if(adssql_query(sql,strlen(sql))==-1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询工厂信息失败");
        err_msg("[%s:%d] 查询工厂信息失败 factory_id=[%s]", __FILE__,__LINE__,factory_id);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root");
    i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询工厂信息失败");
        err_msg("[%s:%d] 查询工厂信息失败 factory_id=[%s]", __FILE__,__LINE__,factory_id);

        return (-1);
    }
    else if(i == 0)
    {
        err_msg("[%s:%d] 查询工厂信息失败 factory_id=[%s],不可以使用", __FILE__,__LINE__,factory_id);
        return (-1);
    }
	strcat(tmpbuf,"/actory_name");
    adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
    memcpy(factory,sql,strlen(sql));

	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: CommGetFactoryCentorId
 *          Desc: 获取工厂管理中心的ID
 *          Auth: LeiZe
 *          Date: 2022-06-22
 *-----------------------------------------------------------------------*/
short CommGetFactoryCentorId(char *factory_id)
{
	int nState;
	int  i;
    char tmpbuf[64];

    memset(tmpbuf,0x00,sizeof(tmpbuf));

    snprintf(sql,sizeof(sql),"select Factory_id,Fstatus,Factory_name from adsdb5.t_auth_factory "
                    "where Fstatus=3 ");

    if(adssql_query(sql,strlen(sql))==-1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询工厂信息失败");
        err_msg("[%s:%d] 查询工厂信息失败 factory_id=[%s]", __FILE__,__LINE__,factory_id);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root");
    i = adssql_fetch_resultxml_delF(tmpbuf);
    if( i == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"查询工厂信息失败");
        err_msg("[%s:%d] 查询工厂信息失败 factory_id=[%s]", __FILE__,__LINE__,factory_id);

        return (-1);
    }
    else if(i == 0)
    {
        err_msg("[%s:%d] 查询工厂信息失败 factory_id=[%s],不可以使用", __FILE__,__LINE__,factory_id);
        return (-1);
    }
	strcat(tmpbuf,"/actory_id");
    adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
    memcpy(factory_id,sql,strlen(sql));

	return 0;
}