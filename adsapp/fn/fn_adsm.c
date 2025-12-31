#include "ads_head.h"
#include "fn_adsm.h"
#include "fn_all.h"
#include "err_adsm.h"
#include "comm_adsm.h"

/*-----------------------------------------------------------------------
 * Function Name: adsm_add_agency_info
 *          Desc: 第1号-添加机构
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-18
 *-----------------------------------------------------------------------*/
short adsm_add_agency_info()
{
		char tmpbuf[64];
		int  totalcount=0;
		int  brclvl_pre;            //机构级别
		char agencyno_pre[32+1];    //上级机构号

		char username[100+1];       //登录柜员号
		char useragencyno[32+1];    //登陆机构号
		int  useragencylv;          //登陆机构级别
		struct ST_ADSM_AGENCY st_adsm_agency; 
		/* 写操作日志 */
		add_sys_log_mana();

		/* 获取xml报文 */
		memset(&st_adsm_agency,0,sizeof(st_adsm_agency));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));      //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                  //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/agencyno",st_adsm_agency.agencyno,sizeof(st_adsm_agency.agencyno));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/aname",st_adsm_agency.aname,sizeof(st_adsm_agency.aname));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/shname",st_adsm_agency.shname,sizeof(st_adsm_agency.shname));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/agencyno_pre",st_adsm_agency.agencyno_pre,sizeof(st_adsm_agency.agencyno_pre));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/backtext",st_adsm_agency.backtext,sizeof(st_adsm_agency.backtext));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",st_adsm_agency.create_man,sizeof(st_adsm_agency.create_man));
		ads_get_date_time("%y%m%d %h:%n:%s",st_adsm_agency.create_date);
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/brclvl",tmpbuf,sizeof(tmpbuf));

		/* 检查机构级别是否为空 */
		if(strlen(tmpbuf)==0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_BRCLVL_NULL);
				strcpy(g_hostio.pub_errmsg,"请选择机构级别");
				err_msg("[%s:%d] 机构级别为空 brclvl=[%s]" ,__FILE__,__LINE__,tmpbuf);
				return(-1);
		}
		st_adsm_agency.brclvl=atoi(tmpbuf);

		/* 增加非1级机构要检查上级机构 */
		if(st_adsm_agency.brclvl != 1)
		{
				/* 检查上级机构是否存在 */
				snprintf(sql,sizeof(sql),"select agencyno1,agencyno2,agencyno3,agencyno4,agencyno5,agencyno6,brclvl from adsdb5.t_adsm_agency " \
								"where agencyno=\'%s\'",st_adsm_agency.agencyno_pre);

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO_PRE_NULL);
						strcpy(g_hostio.pub_errmsg,"查询上级机构信息失败");
						err_msg("[%s:%d] 查询上级机构信息失败 agencyno_pre=[%s]",__FILE__,__LINE__,st_adsm_agency.agencyno_pre);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/agencyno1");
				adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_agency.agencyno1,sizeof(st_adsm_agency.agencyno1));
				strcpy(tmpbuf,"/outbuf/root");
				strcat(tmpbuf,"/agencyno2");
				adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_agency.agencyno2,sizeof(st_adsm_agency.agencyno2));
				strcpy(tmpbuf,"/outbuf/root");
				strcat(tmpbuf,"/agencyno3");
				adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_agency.agencyno3,sizeof(st_adsm_agency.agencyno3));
				strcpy(tmpbuf,"/outbuf/root");
				strcat(tmpbuf,"/agencyno4");
				adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_agency.agencyno4,sizeof(st_adsm_agency.agencyno4));
				strcpy(tmpbuf,"/outbuf/root");
				strcat(tmpbuf,"/agencyno5");
				adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_agency.agencyno5,sizeof(st_adsm_agency.agencyno5));
				strcpy(tmpbuf,"/outbuf/root");
				strcat(tmpbuf,"/agencyno6");
				adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_agency.agencyno6,sizeof(st_adsm_agency.agencyno6));
				strcpy(tmpbuf,"/outbuf/root");
				strcat(tmpbuf,"/brclvl");
				adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
				brclvl_pre=atoi(sql); 
				err_msg("[%s:%d] agencyno_pre=[%s] brclvl_pre=[%d] brclvl=[%d] sql=[%s]",__FILE__,__LINE__,
								st_adsm_agency.agencyno_pre,brclvl_pre,st_adsm_agency.brclvl,sql);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO_PRE_NULL);
						strcpy(g_hostio.pub_errmsg,"未查到上级机构");
						err_msg("[%s:%d] 未查到上级机构 agencyno=[%s] ",__FILE__,__LINE__,st_adsm_agency.agencyno_pre);
						return (-1);
				}

				if((st_adsm_agency.brclvl - brclvl_pre) != 1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO_PRE);
						strcpy(g_hostio.pub_errmsg,"上级机构等级不正确");
						err_msg("[%s:%d] 上级机构等级不正确 agencyno_pre=[%s] brclvl_pre=[%d] brclvl=[%d] ",__FILE__,__LINE__,
										st_adsm_agency.agencyno_pre,brclvl_pre,st_adsm_agency.brclvl);
						return(-1);
				}

				/* 添加时赋值对应的机构级别号 */
				if(brclvl_pre==FIRST_BRCLVL)
				{
						strcpy(st_adsm_agency.agencyno1,st_adsm_agency.agencyno_pre);
				}
				else if(brclvl_pre==SECOND_BRCLVL)
				{
						strcpy(st_adsm_agency.agencyno2,st_adsm_agency.agencyno_pre);
				}
				else if(brclvl_pre==THREE_BRCLVL)
				{
						strcpy(st_adsm_agency.agencyno3,st_adsm_agency.agencyno_pre);
				}
				else if(brclvl_pre==FOUR_BRCLVL)
				{
						strcpy(st_adsm_agency.agencyno4,st_adsm_agency.agencyno_pre);
				}
				else if(brclvl_pre==FIVE_BRCLVL)
				{
						strcpy(st_adsm_agency.agencyno5,st_adsm_agency.agencyno_pre);
				}
				else if(brclvl_pre==SIX_BRCLVL)
				{
						strcpy(st_adsm_agency.agencyno6,st_adsm_agency.agencyno_pre);
				}
		}

		/* 检查机构是否存在 */
		check_agency_info(st_adsm_agency.agencyno,&totalcount);
		if(totalcount>0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_HAS_AGENCY);
				strcpy(g_hostio.pub_errmsg,"此机构已存在");
				err_msg("[%s:%d] 此机构已存在 agencyno=[%s] aname=[%s] shname=[%s] " ,__FILE__,__LINE__,
								st_adsm_agency.agencyno,st_adsm_agency.aname,st_adsm_agency.shname);
				return(-1);
		}

		snprintf(sql,sizeof(sql),"insert into adsdb5.t_adsm_agency set agencyno=\'%s\',aname=\'%s\',shname=\'%s\',brclvl=%d," \
						"agencyno_pre=\'%s\',agencyno1=\'%s\',agencyno2=\'%s\',agencyno3=\'%s\',agencyno4=\'%s\'," \
						"agencyno5=\'%s\',agencyno6=\'%s\',create_date=\'%s\',create_man=\'%s\',backtext=\'%s\'", 
						st_adsm_agency.agencyno,st_adsm_agency.aname,st_adsm_agency.shname,st_adsm_agency.brclvl,
						st_adsm_agency.agencyno_pre,st_adsm_agency.agencyno1,st_adsm_agency.agencyno2,st_adsm_agency.agencyno3,
						st_adsm_agency.agencyno4,st_adsm_agency.agencyno5,st_adsm_agency.agencyno6,st_adsm_agency.create_date,
						st_adsm_agency.create_man,st_adsm_agency.backtext);        

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_INSERT_AGENCY_INFO);
				strcpy(g_hostio.pub_errmsg,"插入机构信息失败");
				err_msg("[%s:%d] 插入机构信息失败 agencyno=[%s] aname=[%s] shname=[%d] "
								"agencyno_pre=[%s] brclvl=[%d] backtext=[%s]",__FILE__,__LINE__,
								st_adsm_agency.agencyno,st_adsm_agency.aname,st_adsm_agency.shname,
								st_adsm_agency.agencyno_pre,st_adsm_agency.brclvl,st_adsm_agency.backtext);
				return (-1);
		}


		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_modify_agency_info
 *          Desc: 第2号-修改机构
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-18
 *-----------------------------------------------------------------------*/
short adsm_modify_agency_info()
{
		char tmpbuf[64];
		int  totalcount=0;

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_AGENCY st_adsm_agency; 
		/* 写操作日志 */
		add_sys_log_mana();

		/* 获取xml报文 */
		memset(&st_adsm_agency,0,sizeof(st_adsm_agency));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));    //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/agencyno",st_adsm_agency.agencyno,sizeof(st_adsm_agency.agencyno));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/aname",st_adsm_agency.aname,sizeof(st_adsm_agency.aname));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/shname",st_adsm_agency.shname,sizeof(st_adsm_agency.shname));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/backtext",st_adsm_agency.backtext,sizeof(st_adsm_agency.backtext));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",st_adsm_agency.modi_man,sizeof(st_adsm_agency.modi_man));
		ads_get_date_time("%y%m%d %h:%n:%s",st_adsm_agency.modi_date);

		/* 判断机构权限 */
		adsm_commagencycheck(username,useragencyno,useragencylv,st_adsm_agency.agencyno,&st_adsm_agency.brclvl);

		/** 更新机构信息*/
		snprintf(sql,sizeof(sql),"update adsdb5.t_adsm_agency set aname=\'%s\',shname=\'%s\',backtext=\'%s\'," \
						"modi_man=\'%s\',modi_date=\'%s\' where agencyno=\'%s\'",
						st_adsm_agency.aname,st_adsm_agency.shname,st_adsm_agency.backtext,st_adsm_agency.modi_man,
						st_adsm_agency.modi_date,st_adsm_agency.agencyno);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_UPDATE_AGENCY_INFO);
				strcpy(g_hostio.pub_errmsg,"更新机构信息失败");
				err_msg("[%s:%d] 更新机构信息失败 agencyno=[%s] aname=[%s] shname=[%s] backtext=[%s]", __FILE__,__LINE__,
								st_adsm_agency.agencyno,st_adsm_agency.aname,st_adsm_agency.shname,st_adsm_agency.backtext);
				return (-1);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_delete_agency_info
 *          Desc: 第3号-删除机构
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-18
 *-----------------------------------------------------------------------*/
short adsm_delete_agency_info()
{
		char tmpbuf[64+1];
		int  totalcount=0;

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_AGENCY st_adsm_agency; 
		/* 写操作日志 */
		add_sys_log_mana();

		/* 获取xml报文 */
		memset(&st_adsm_agency,0,sizeof(st_adsm_agency));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                      //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));          //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                      //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/agencyno",st_adsm_agency.agencyno,sizeof(st_adsm_agency.agencyno));

		/* 判断机构权限 */
		adsm_commagencycheck(username,useragencyno,useragencylv,st_adsm_agency.agencyno,&st_adsm_agency.brclvl);

		/**有下级机构不能删除*/
		if(st_adsm_agency.brclvl==FIRST_BRCLVL)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency  WHERE agencyno1=\'%s\'",st_adsm_agency.agencyno);
		}
		else if(st_adsm_agency.brclvl==SECOND_BRCLVL)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency  WHERE agencyno2=\'%s\'",st_adsm_agency.agencyno);
		}
		else if(st_adsm_agency.brclvl==THREE_BRCLVL)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency  WHERE agencyno3=\'%s\'",st_adsm_agency.agencyno);
		}
		else if(st_adsm_agency.brclvl==FOUR_BRCLVL)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency  WHERE agencyno4=\'%s\'",st_adsm_agency.agencyno);
		}
		else if(st_adsm_agency.brclvl==FIVE_BRCLVL)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency  WHERE agencyno5=\'%s\'",st_adsm_agency.agencyno);
		}
		else if(st_adsm_agency.brclvl==SIX_BRCLVL)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency  WHERE agencyno6=\'%s\'",st_adsm_agency.agencyno);
		}

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"查询机构信息失败");
				err_msg("[%s:%d] 查询机构信息失败 agencyno=[%s]",__FILE__,__LINE__,st_adsm_agency.agencyno);
				return (-1);
		}

		strcpy(tmpbuf,"/outbuf/root");
		i=adssql_fetch_resultxml(tmpbuf);
		strcat(tmpbuf,"/totalcount");
		adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
		totalcount=atoi(sql);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"获取机构信息失败");
				err_msg("[%s:%d] 获取机构信息失败 agencyno=[%s]",__FILE__,__LINE__,st_adsm_agency.agencyno);
				return (-1);
		}
		else if(totalcount>0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"该机构有下级机构不能删除");
				err_msg("[%s:%d] 该机构有下级机构不能删除 agencyno=[%s]",__FILE__,__LINE__,st_adsm_agency.agencyno);
				return (-1);
		}

		/**机构有用户不能删除*/
		snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users  WHERE agencyno=\'%s\'",st_adsm_agency.agencyno);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"查询机构信息失败");
				err_msg("[%s:%d] 查询机构信息失败  agencyno=[%s]",__FILE__,__LINE__,st_adsm_agency.agencyno);
				return (-1);
		}

		strcpy(tmpbuf,"/outbuf/root");
		i=adssql_fetch_resultxml(tmpbuf);
		strcat(tmpbuf,"/totalcount");
		adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
		totalcount=atoi(sql);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"查询用户信息失败");
				err_msg("[%s:%d] 查询用户信息失败 agencyno=[%s]",__FILE__,__LINE__,st_adsm_agency.agencyno);
				return (-1);
		}
		else if(totalcount>0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"该机构有用户不能删除");
				err_msg("[%s:%d] 该机构有用户不能删除 agencyno=[%s]",__FILE__,__LINE__,st_adsm_agency.agencyno);
				return (-1);
		}

		snprintf(sql,sizeof(sql),"delete from adsdb5.t_adsm_agency where agencyno=\'%s\'",st_adsm_agency.agencyno);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_DELETE_AGENCY_INFO);
				strcpy(g_hostio.pub_errmsg,"删除机构信息失败");
				err_msg("[%s:%d] 删除机构信息失败 agencyno=[%s]",__FILE__,__LINE__,st_adsm_agency.agencyno);
				return(-1);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_query_agency_list
 *          Desc: 第4号 机构资料查询
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-18
 *-----------------------------------------------------------------------*/
short adsm_query_agency_list()
{
		char tmpbuf[256];
		int  totalcount=0;             //总笔数
		int  totalpage;                //总页数
		int  pageno;                   //查询页数
		int  pagecount;                //显示笔数
		int  startcount;               //起始笔数
		int  endcount;                 //结束笔数
		char agencyno[32+1];           //机构号
		char aname[128+1];             //机构名

		char username[100+1];          //登录柜员号
		char useragencyno[32+1];       //登录机构号
		int  useragencylv;             //登录机构级别
		struct ST_ADSM_AGENCY st_adsm_agency;
		/* 写操作日志 */
		add_sys_log_mana();

		/* 获取xml报文 */
		memset(&st_adsm_agency,0,sizeof(st_adsm_agency));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                      //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));          //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                      //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/agencyno",agencyno,sizeof(agencyno));                      //机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/aname",aname,sizeof(aname));                              //机构名
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/pageno",tmpbuf,sizeof(tmpbuf));
		pageno=atoi(tmpbuf);                                                                                      //页数
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/pagecount",tmpbuf,sizeof(tmpbuf));
		pagecount=atoi(tmpbuf);                                                                                 //显示笔数

		if (strlen(agencyno) == 0&& strlen(aname)==0)
		{
				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno<>\'%s\'",useragencyno);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno1=\'%s\'",useragencyno);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno2=\'%s\'",useragencyno);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno3=\'%s\'",useragencyno);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno4=\'%s\'",useragencyno);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno5=\'%s\'",useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"查询机构信息总笔数失败");
						err_msg("[%s:%d] 查询机构信息总笔数失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/totalcount");
				adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
				totalcount=atoi(sql);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"获取机构信息总笔数失败");
						err_msg("[%s:%d] 获取机构信息总笔数失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return (-1);
				}
				else if(i==0)
				{
						sprintf(tmpbuf,"%d",totalcount);
						adsxml_SetElement(g_xmlhandle,"/outbuf/root/totalcount",tmpbuf);     //总笔数
						route_msg("[%s:%d] 查询机构信息没有记录 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return (0);
				}    

				CHECK(query_flag_count(&pageno,&pagecount,&totalcount,&startcount,&endcount));

				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno<>\'%s\' " \
										"order by agencyno asc limit %d,%d",useragencyno,startcount,pagecount);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno1=\'%s\' " \
										"order by agencyno asc limit %d,%d",useragencyno,startcount,pagecount);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno2=\'%s\' " \
										"order by agencyno asc limit %d,%d",useragencyno,startcount,pagecount);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno3=\'%s\' " \
										"order by agencyno asc limit %d,%d",useragencyno,startcount,pagecount);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno4=\'%s\' " \
										"order by agencyno asc limit %d,%d",useragencyno,startcount,pagecount);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno5=\'%s\' " \
										"order by agencyno asc limit %d,%d",useragencyno,startcount,pagecount);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
						strcpy(g_hostio.pub_errmsg,"查询机构信息失败");
						err_msg("[%s:%d] 查询机构信息失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d] ",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
						strcpy(g_hostio.pub_errmsg,"查询机构信息获取数据失败");
						err_msg("[%s:%d] 查询机构信息获取数据失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return(-1);
				}
		}
		else if (strlen(agencyno) == 0&& strlen(aname)>0)
		{
				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno<>\'%s\' and aname=\'%s\'",
										useragencyno,aname);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno1=\'%s\' and aname=\'%s\'",
										useragencyno,aname);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno2=\'%s\' and aname=\'%s\'",
										useragencyno,aname);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno3=\'%s\' and aname=\'%s\'",
										useragencyno,aname);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno4=\'%s\' and aname=\'%s\'",
										useragencyno,aname);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno5=\'%s\' and aname=\'%s\'",
										useragencyno,aname);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"查询机构信息总笔数失败");
						err_msg("[%s:%d] 查询机构信息总笔数失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/totalcount");
				adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
				totalcount=atoi(sql);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"获取机构信息总笔数失败");
						err_msg("[%s:%d] 获取机构信息总笔数失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return (-1);
				}
				else if(i==0)
				{
						sprintf(tmpbuf,"%d",totalcount);
						adsxml_SetElement(g_xmlhandle,"/outbuf/root/totalcount",tmpbuf);     //总笔数
						route_msg("[%s:%d] 查询机构信息没有记录 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return (0);
				}    

				CHECK(query_flag_count(&pageno,&pagecount,&totalcount,&startcount,&endcount));

				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno<>\'%s\' " \
										"and aname=\'%s\' order by agencyno asc limit %d,%d",useragencyno,aname,startcount,pagecount);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno1=\'%s\' " \
										"and aname=\'%s\' order by agencyno asc limit %d,%d",useragencyno,aname,startcount,pagecount);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno2=\'%s\' " \
										"and aname=\'%s\' order by agencyno asc limit %d,%d",useragencyno,aname,startcount,pagecount);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno3=\'%s\' " \
										"and aname=\'%s\' order by agencyno asc limit %d,%d",useragencyno,aname,startcount,pagecount);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno4=\'%s\' " \
										"and aname=\'%s\' order by agencyno asc limit %d,%d",useragencyno,aname,startcount,pagecount);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno5=\'%s\' " \
										"and aname=\'%s\' order by agencyno asc limit %d,%d",useragencyno,aname,startcount,pagecount);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
						strcpy(g_hostio.pub_errmsg,"查询机构信息失败");
						err_msg("[%s:%d] 查询机构信息失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d] ",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
						strcpy(g_hostio.pub_errmsg,"查询机构信息获取数据失败");
						err_msg("[%s:%d] 查询机构信息获取数据失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return(-1);
				}
		}
		else if (strlen(agencyno) > 0&& strlen(aname)==0)
		{
				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno<>\'%s\' and agencyno=\'%s\'",
										useragencyno,agencyno);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno1=\'%s\' and agencyno=\'%s\'",
										useragencyno,agencyno);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno2=\'%s\' and agencyno=\'%s\'",
										useragencyno,agencyno);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno3=\'%s\' and agencyno=\'%s\'",
										useragencyno,agencyno);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno4=\'%s\' and agencyno=\'%s\'",
										useragencyno,agencyno);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno5=\'%s\' and agencyno=\'%s\'",
										useragencyno,agencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"查询机构信息总笔数失败");
						err_msg("[%s:%d] 查询机构信息总笔数失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/totalcount");
				adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
				totalcount=atoi(sql);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"获取机构信息总笔数失败");
						err_msg("[%s:%d] 获取机构信息总笔数失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return (-1);
				}
				else if(i==0)
				{
						sprintf(tmpbuf,"%d",totalcount);
						adsxml_SetElement(g_xmlhandle,"/outbuf/root/totalcount",tmpbuf);     //总笔数
						route_msg("[%s:%d] 查询机构信息没有记录 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return (0);
				}    

				CHECK(query_flag_count(&pageno,&pagecount,&totalcount,&startcount,&endcount));

				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno<>\'%s\' " \
										"and agencyno=\'%s\' order by agencyno asc limit %d,%d",useragencyno,agencyno,startcount,pagecount);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno1=\'%s\' " \
										"and agencyno=\'%s\' order by agencyno asc limit %d,%d",useragencyno,agencyno,startcount,pagecount);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno2=\'%s\' " \
										"and agencyno=\'%s\' order by agencyno asc limit %d,%d",useragencyno,agencyno,startcount,pagecount);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno3=\'%s\' " \
										"and agencyno=\'%s\' order by agencyno asc limit %d,%d",useragencyno,agencyno,startcount,pagecount);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno4=\'%s\' " \
										"and agencyno=\'%s\' order by agencyno asc limit %d,%d",useragencyno,agencyno,startcount,pagecount);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno5=\'%s\' " \
										"and agencyno=\'%s\' order by agencyno asc limit %d,%d",useragencyno,agencyno,startcount,pagecount);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
						strcpy(g_hostio.pub_errmsg,"查询机构信息失败");
						err_msg("[%s:%d] 查询机构信息失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d] ",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
						strcpy(g_hostio.pub_errmsg,"查询机构信息获取数据失败");
						err_msg("[%s:%d] 查询机构信息获取数据失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return(-1);
				}
		}
		else if (strlen(agencyno) > 0&& strlen(aname)>0)
		{
				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno<>\'%s\' "\
										"and aname=\'%s\' and agencyno=\'%s\'",useragencyno,aname,agencyno);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno1=\'%s\' "\
										"and aname=\'%s\' and agencyno=\'%s\'",useragencyno,aname,agencyno);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno2=\'%s\' "\
										"and aname=\'%s\' and agencyno=\'%s\'",useragencyno,aname,agencyno);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno3=\'%s\' "\
										"and aname=\'%s\' and agencyno=\'%s\'",useragencyno,aname,agencyno);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno4=\'%s\' "\
										"and aname=\'%s\' and agencyno=\'%s\'",useragencyno,aname,agencyno);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno5=\'%s\' "\
										"and aname=\'%s\' and agencyno=\'%s\'",useragencyno,aname,agencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"查询机构信息总笔数失败");
						err_msg("[%s:%d] 查询机构信息总笔数失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/totalcount");
				adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
				totalcount=atoi(sql);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"获取机构信息总笔数失败");
						err_msg("[%s:%d] 获取机构信息总笔数失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return (-1);
				}
				else if(i==0)
				{
						sprintf(tmpbuf,"%d",totalcount);
						adsxml_SetElement(g_xmlhandle,"/outbuf/root/totalcount",tmpbuf);     //总笔数
						route_msg("[%s:%d] 查询机构信息没有记录 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return (0);
				}    

				CHECK(query_flag_count(&pageno,&pagecount,&totalcount,&startcount,&endcount));

				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno<>\'%s\' " \
										"and aname=\'%s\' and agencyno=\'%s\' order by agencyno asc limit %d,%d",
										useragencyno,aname,agencyno,startcount,pagecount);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno1=\'%s\' " \
										"and aname=\'%s\' and agencyno=\'%s\' order by agencyno asc limit %d,%d",
										useragencyno,aname,agencyno,startcount,pagecount);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno2=\'%s\' " \
										"and aname=\'%s\' and agencyno=\'%s\' order by agencyno asc limit %d,%d",
										useragencyno,aname,agencyno,startcount,pagecount);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno3=\'%s\' " \
										"and aname=\'%s\' and agencyno=\'%s\' order by agencyno asc limit %d,%d",
										useragencyno,aname,agencyno,startcount,pagecount);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno4=\'%s\' " \
										"and aname=\'%s\' and agencyno=\'%s\' order by agencyno asc limit %d,%d",
										useragencyno,aname,agencyno,startcount,pagecount);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno5=\'%s\' " \
										"and aname=\'%s\' and agencyno=\'%s\' order by agencyno asc limit %d,%d",
										useragencyno,aname,agencyno,startcount,pagecount);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
						strcpy(g_hostio.pub_errmsg,"查询机构信息失败");
						err_msg("[%s:%d] 查询机构信息失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d] ",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
						strcpy(g_hostio.pub_errmsg,"查询机构信息获取数据失败");
						err_msg("[%s:%d] 查询机构信息获取数据失败 agencyno=[%s] aname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,agencyno,aname,pageno,pagecount);
						return(-1);
				}
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_query_agency_modify_info
 *          Desc: 第5号-修改机构查询(显示)
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-18
 *-----------------------------------------------------------------------*/
short adsm_query_agency_modify_info()
{
		char tmpbuf[64];

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_AGENCY st_adsm_agency; 

		/* 写操作日志 */
		add_sys_log_mana();
		memset(&st_adsm_agency,0,sizeof(st_adsm_agency));

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                      //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));          //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                      //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/agencyno",st_adsm_agency.agencyno,sizeof(st_adsm_agency.agencyno));

		snprintf(sql,sizeof(sql),"select agencyno,aname,shname,agencyno_pre,brclvl,backtext from adsdb5.t_adsm_agency where agencyno=\'%s\'", 
						st_adsm_agency.agencyno);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
				strcpy(g_hostio.pub_errmsg,"查询机构信息失败");
				err_msg("[%s:%d] 查询机构信息失败 agencyno=[%s]",__FILE__,__LINE__,st_adsm_agency.agencyno);
				return(-1);
		}

		strcpy(tmpbuf,"/outbuf/root");
		i=adssql_fetch_resultxml_mul(tmpbuf);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
				strcpy(g_hostio.pub_errmsg,"查询机构信息获取数据失败");
				err_msg("[%s:%d] 查询机构信息获取数据失败 agencyno=[%s]",__FILE__,__LINE__,st_adsm_agency.agencyno);
				return(-1);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_add_user_info
 *          Desc: 第6号-添加用户
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-22
 *-----------------------------------------------------------------------*/
short adsm_add_user_info()
{
		char tmpbuf[64];
		int  totalcount;

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_USERS st_adsm_users;
		struct ST_ADSM_AGENCY st_adsm_agency;

		/* 写操作日志 */
		add_sys_log_mana();

		/* 获取xml报文 */
		memset(&st_adsm_users,0,sizeof(st_adsm_users));
		memset(&st_adsm_agency,0,sizeof(st_adsm_agency));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                  //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));      //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                  //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_ename",st_adsm_users.u_ename,sizeof(st_adsm_users.u_ename));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_password",st_adsm_users.u_password,sizeof(st_adsm_users.u_password));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_cname",st_adsm_users.u_cname,sizeof(st_adsm_users.u_cname));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_gender",tmpbuf,sizeof(tmpbuf));
		st_adsm_users.u_gender=atoi(tmpbuf);
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_mobile",st_adsm_users.u_mobile,sizeof(st_adsm_users.u_mobile));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_state",tmpbuf,sizeof(tmpbuf));
		st_adsm_users.u_state=atoi(tmpbuf);
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/agencyno",st_adsm_users.agencyno,sizeof(st_adsm_users.agencyno));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_droit_value",st_adsm_users.u_droit_value,sizeof(st_adsm_users.u_droit_value));
		ads_get_date_time("%y%m%d %h:%n:%s",st_adsm_users.u_create_date);
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",st_adsm_users.u_create_man,sizeof(st_adsm_users.u_create_man));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_remark",st_adsm_users.u_remark,sizeof(st_adsm_users.u_remark));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/brclvl",tmpbuf,sizeof(tmpbuf));

		/* 检查机构级别是否为空 */
		if(strlen(tmpbuf)==0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_BRCLVL_NULL);
				strcpy(g_hostio.pub_errmsg,"请选择机构级别");
				err_msg("[%s:%d] 机构级别为空 brclvl=[%s]" ,__FILE__,__LINE__,tmpbuf);
				return(-1);
		}
		st_adsm_users.brclvl=atoi(tmpbuf);

		/** 判断所属机构是否为空 */
		if(strlen(st_adsm_users.agencyno)==0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_AGENCYNO_NULL);
				strcpy(g_hostio.pub_errmsg,"请选择所属机构");
				err_msg("[%s:%d] 所属机构为空 agencyno=[%s]",__FILE__,__LINE__,st_adsm_users.agencyno);
				return (-1);
		}

		/* 检查用户是否已存在 */
		check_user_info(st_adsm_users.u_ename,&totalcount);
		if(totalcount>0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_HAS_USER_INFO);
				strcpy(g_hostio.pub_errmsg,"此用户已存在");
				err_msg("[%s:%d] 此用户已存在 totalcount=[%d]",__FILE__,__LINE__,totalcount);
				return (-1);
		}

		if(useragencylv != 1)
		{
				/* 检查所属机构是否为登录机构的下级机构 */
				snprintf(sql,sizeof(sql),"select agencyno1,agencyno2,agencyno3,agencyno4,agencyno5,agencyno6,agencyno_pre from adsdb5.t_adsm_agency "\
								"where agencyno=\'%s\' ",st_adsm_users.agencyno);

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO_NULL);
						strcpy(g_hostio.pub_errmsg,"未查到机构信息");
						err_msg("[%s:%d] agencyno=[%s] ",__FILE__,__LINE__,st_adsm_users.agencyno);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/agencyno1");
				adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_agency.agencyno1,sizeof(st_adsm_agency.agencyno1));
				strcat(tmpbuf,"/agencyno2");
				adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_agency.agencyno2,sizeof(st_adsm_agency.agencyno2));
				strcat(tmpbuf,"/agencyno3");
				adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_agency.agencyno3,sizeof(st_adsm_agency.agencyno3));
				strcat(tmpbuf,"/agencyno4");
				adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_agency.agencyno4,sizeof(st_adsm_agency.agencyno4));
				strcat(tmpbuf,"/agencyno5");
				adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_agency.agencyno5,sizeof(st_adsm_agency.agencyno5));
				strcat(tmpbuf,"/agencyno6");
				adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_agency.agencyno6,sizeof(st_adsm_agency.agencyno6));
				strcat(tmpbuf,"/brclvl");
				adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_agency.agencyno_pre,sizeof(st_adsm_agency.agencyno_pre));

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO_NULL);
						strcpy(g_hostio.pub_errmsg,"获取机构权限信息失败");
						err_msg("[%s:%d] 获取机构权限信息失败 agencyno=[%s] ",__FILE__,__LINE__,st_adsm_users.agencyno);
						return (-1);
				}

				if(useragencylv==FIRST_BRCLVL)
				{
						if(strcmp(useragencyno,st_adsm_agency.agencyno1)!=0)
						{
								strcpy(g_hostio.pub_errcode,ERR_ADSM_ADD_OTHER_AGENCY_USER);
								err_msg("[%s:%d] 不能添加其他机构下级用户 agencyno=[%s]",__FILE__,__LINE__,st_adsm_users.agencyno);
								return(-1);
						}
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						if(strcmp(useragencyno,st_adsm_agency.agencyno2)!=0)
						{
								strcpy(g_hostio.pub_errcode,ERR_ADSM_ADD_OTHER_AGENCY_USER);
								strcpy(g_hostio.pub_errmsg,"不能添加其他机构下级用户");
								err_msg("[%s:%d] 不能添加其他机构下级用户 agencyno=[%s]",__FILE__,__LINE__,st_adsm_users.agencyno);
								return(-1);
						}
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						if(strcmp(useragencyno,st_adsm_agency.agencyno3)!=0)
						{
								strcpy(g_hostio.pub_errcode,ERR_ADSM_ADD_OTHER_AGENCY_USER);
								strcpy(g_hostio.pub_errmsg,"不能添加其他机构下级用户");
								err_msg("[%s:%d] 不能添加其他机构下级用户 agencyno=[%s]",__FILE__,__LINE__,st_adsm_users.agencyno);
								return(-1);
						}
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						if(strcmp(useragencyno,st_adsm_agency.agencyno4)!=0)
						{
								strcpy(g_hostio.pub_errcode,ERR_ADSM_ADD_OTHER_AGENCY_USER);
								strcpy(g_hostio.pub_errmsg,"不能添加其他机构下级用户");
								err_msg("[%s:%d] 不能添加其他机构下级用户 agencyno=[%s]",__FILE__,__LINE__,st_adsm_users.agencyno);
								return(-1);
						}
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						if(strcmp(useragencyno,st_adsm_agency.agencyno5)!=0)
						{
								strcpy(g_hostio.pub_errcode,ERR_ADSM_ADD_OTHER_AGENCY_USER);
								strcpy(g_hostio.pub_errmsg,"不能添加其他机构下级用户");
								err_msg("[%s:%d] 不能添加其他机构下级用户 agencyno=[%s]",__FILE__,__LINE__,st_adsm_users.agencyno);
								return(-1);
						}
				}
				else if(useragencylv==SIX_BRCLVL)
				{
						if(strcmp(useragencyno,st_adsm_agency.agencyno6)!=0)
						{
								strcpy(g_hostio.pub_errcode,ERR_ADSM_ADD_OTHER_AGENCY_USER);
								strcpy(g_hostio.pub_errmsg,"不能添加其他机构下级用户");
								err_msg("[%s:%d] 不能添加其他机构下级用户 agencyno=[%s]",__FILE__,__LINE__,st_adsm_users.agencyno);
								return(-1);
						}
				}
		}

		/* 检查所属机构是否已存在用户 */
		snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users  WHERE agencyno=\'%s\'",st_adsm_users.agencyno);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
				strcpy(g_hostio.pub_errmsg,"未查到机构信息");
				err_msg("[%s:%d] agencyno=[%s]",__FILE__,__LINE__,st_adsm_users.agencyno);
				return(-1);
		}

		strcpy(tmpbuf,"/outbuf/root");
		i=adssql_fetch_resultxml(tmpbuf);
		strcat(tmpbuf,"/totalcount");
		adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
		totalcount=atoi(sql);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
				strcpy(g_hostio.pub_errmsg,"获取机构信息失败");
				err_msg("[%s:%d] 获取机构信息失败 agencyno=[%s]",__FILE__,__LINE__,st_adsm_users.agencyno);
				return(-1);
		}
		else if(totalcount>0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
				strcpy(g_hostio.pub_errmsg,"该机构已存在用户");
				err_msg("[%s:%d] 该机构已存在用户 totalcount=[%d]",__FILE__,__LINE__,totalcount);
				return (-1);
		}

		snprintf(sql,sizeof(sql),"insert into adsdb5.t_adsm_users set u_ename=\'%s\',u_password=\'%s\',u_cname=\'%s\'," \
						"u_gender=%d,u_mobile=\'%s\',u_state=%d,brclvl=%d,agencyno=\'%s\',u_droit_value=\'%s\'," \
						"u_create_date=\'%s\',u_create_man=\'%s\',u_remark=\'%s\'",st_adsm_users.u_ename,
						st_adsm_users.u_password,st_adsm_users.u_cname,st_adsm_users.u_gender,st_adsm_users.u_mobile,
						st_adsm_users.u_state,st_adsm_users.brclvl,st_adsm_users.agencyno,st_adsm_users.u_droit_value,
						st_adsm_users.u_create_date,st_adsm_users.u_create_man,st_adsm_users.u_remark);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_INSERT_USER_INFO);
				strcpy(g_hostio.pub_errmsg,"插入用户信息失败");
				err_msg("[%s:%d] 插入用户信息失败 u_ename=[%s] u_password=[%s] u_cname=[%s] u_gender=[%s] u_mobile=[%s] u_state=[%s]" \
								"u_create_man=[%s] u_create_date=[%s] brclvl=[%d] agencyno=[%s] u_droit_value=[%s] u_remark=[%s]",
								__FILE__,__LINE__,st_adsm_users.u_ename,st_adsm_users.u_password,st_adsm_users.u_cname,st_adsm_users.u_gender,
								st_adsm_users.u_mobile,st_adsm_users.u_state,st_adsm_users.u_create_man,st_adsm_users.u_create_date,
								st_adsm_users.brclvl,st_adsm_users.agencyno,st_adsm_users.u_droit_value,st_adsm_users.u_remark);
				return (-1);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_modify_user_info
 *          Desc: 第7号-修改用户
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-23
 *-----------------------------------------------------------------------*/
short adsm_modify_user_info()
{
		char tmpbuf[64];
		int  totalcount;

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_USERS st_adsm_users;
		struct ST_ADSM_AGENCY st_adsm_agency;

		/* 写操作日志 */
		add_sys_log_mana();

		/* 获取xml报文 */
		memset(&st_adsm_users,0,sizeof(st_adsm_users));
		memset(&st_adsm_agency,0,sizeof(st_adsm_agency));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                  //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));      //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                  //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_ename",st_adsm_users.u_ename,sizeof(st_adsm_users.u_ename));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/agencyno",st_adsm_users.agencyno,sizeof(st_adsm_users.agencyno));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_cname",st_adsm_users.u_cname,sizeof(st_adsm_users.u_cname));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_gender",tmpbuf,sizeof(tmpbuf));
		st_adsm_users.u_gender=atoi(tmpbuf);
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_mobile",st_adsm_users.u_mobile,sizeof(st_adsm_users.u_mobile));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_state",tmpbuf,sizeof(tmpbuf));
		st_adsm_users.u_state=atoi(tmpbuf);
		ads_get_date_time("%y%m%d %h:%n:%s",st_adsm_users.u_modi_date);
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",st_adsm_users.u_modi_man,sizeof(st_adsm_users.u_modi_man));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_remark",st_adsm_users.u_remark,sizeof(st_adsm_users.u_remark));
		st_adsm_users.brclvl=atoi(tmpbuf);

		snprintf(sql,sizeof(sql),"select brclvl,agencyno from adsdb5.t_adsm_users where u_ename=\'%s\'",st_adsm_users.u_ename);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
				strcpy(g_hostio.pub_errmsg,"查询机构号失败");
				err_msg("[%s:%d] 查询机构号失败 u_ename=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename);
				return (-1);
		}

		strcpy(tmpbuf,"/outbuf/root");
		i=adssql_fetch_resultxml(tmpbuf);
		strcat(tmpbuf,"/brclvl");
		adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
		st_adsm_users.brclvl=atoi(sql);
		strcpy(tmpbuf,"/outbuf/root");
		strcat(tmpbuf,"/agencyno");
		adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_users.agencyno,sizeof(st_adsm_users.agencyno));

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
				strcpy(g_hostio.pub_errmsg,"获取机构号失败");
				err_msg("[%s:%d] 获取机构号失败 u_ename=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename);
				return (-1);
		}

		/* 判断机构用户权限 */
		adsm_commusercheck(username,useragencyno,useragencylv,st_adsm_users.u_ename,st_adsm_users.agencyno,st_adsm_users.brclvl);

		snprintf(sql,sizeof(sql),"update adsdb5.t_adsm_users set u_cname=\'%s\',u_gender=%d,u_mobile=\'%s\'," \
						"u_state=%d,u_remark=\'%s\',u_modi_date=\'%s\',u_modi_man=\'%s\' where u_ename=\'%s\' and agencyno=\'%s\'",
						st_adsm_users.u_cname,st_adsm_users.u_gender,st_adsm_users.u_mobile,st_adsm_users.u_state,
						st_adsm_users.u_remark,st_adsm_users.u_modi_date,st_adsm_users.u_modi_man,st_adsm_users.u_ename,st_adsm_users.agencyno);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_UPDATE_USER_INFO);
				strcpy(g_hostio.pub_errmsg,"更新用户信息失败");
				err_msg("[%s:%d] 插入用户信息失败 u_ename=[%s] u_cname=[%s] u_gender=[%s] u_mobile=[%s] u_state=[%s] "
								"u_modi_man=[%s] u_modi_date=[%s] brclvl=[%d] agencyno=[%s] u_remark=[%s]",__FILE__,__LINE__,
								st_adsm_users.u_ename,st_adsm_users.u_password,st_adsm_users.u_cname,st_adsm_users.u_gender,
								st_adsm_users.u_mobile,st_adsm_users.u_state,st_adsm_users.u_modi_man,st_adsm_users.u_modi_date,
								st_adsm_users.brclvl,st_adsm_users.agencyno,st_adsm_users.u_remark);
				return(-1);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_delete_user_info
 *          Desc: 第8号-删除用户
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-23
 *-----------------------------------------------------------------------*/
short adsm_delete_user_info()
{
		char tmpbuf[64+1];
		int  totalcount=0;

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_USERS st_adsm_users;

		/* 写操作日志 */
		add_sys_log_mana();

		/* 获取xml报文 */
		memset(&st_adsm_users,0,sizeof(st_adsm_users));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                   //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));       //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                   //登录机构级别
		useragencylv=atoi(tmpbuf);

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_ename",st_adsm_users.u_ename,sizeof(st_adsm_users.u_ename));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/agencyno",st_adsm_users.agencyno,sizeof(st_adsm_users.agencyno));

		snprintf(sql,sizeof(sql),"select brclvl,agencyno from adsdb5.t_adsm_users where u_ename=\'%s\'",st_adsm_users.u_ename);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
				strcpy(g_hostio.pub_errmsg,"查询机构号失败");
				err_msg("[%s:%d] 查询机构号失败 u_ename=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename);
				return (-1);
		}

		strcpy(tmpbuf,"/outbuf/root");
		i=adssql_fetch_resultxml(tmpbuf);
		strcat(tmpbuf,"/brclvl");
		adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
		st_adsm_users.brclvl=atoi(sql);
		strcpy(tmpbuf,"/outbuf/root");
		strcat(tmpbuf,"/agencyno");
		adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_users.agencyno,sizeof(st_adsm_users.agencyno));

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
				strcpy(g_hostio.pub_errmsg,"获取机构号失败");
				err_msg("[%s:%d] 获取机构号失败 u_ename=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename);
				return (-1);
		}

		/* 判断机构用户权限 */
		adsm_commusercheck(username,useragencyno,useragencylv,st_adsm_users.u_ename,st_adsm_users.agencyno,st_adsm_users.brclvl);

		/**有下级用户不能删除*/
		if(st_adsm_users.brclvl==FIRST_BRCLVL)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users where agencyno in " \
								"(select agencyno from adsdb5.t_adsm_agency where agencyno1=\'%s\')",st_adsm_users.agencyno);
		}
		else if(st_adsm_users.brclvl==SECOND_BRCLVL)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users where agencyno in " \
								"(select agencyno from adsdb5.t_adsm_agency where agencyno2=\'%s\')",st_adsm_users.agencyno);
		}
		else if(st_adsm_users.brclvl==THREE_BRCLVL)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users where agencyno in " \
								"(select agencyno from adsdb5.t_adsm_agency where agencyno3=\'%s\')",st_adsm_users.agencyno);
		}
		else if(st_adsm_users.brclvl==FOUR_BRCLVL)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users where agencyno in " \
								"(select agencyno from adsdb5.t_adsm_agency where agencyno4=\'%s\')",st_adsm_users.agencyno);
		}
		else if(st_adsm_users.brclvl==FIVE_BRCLVL)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users where agencyno in " \
								"(select agencyno from adsdb5.t_adsm_agency where agencyno5=\'%s\')",st_adsm_users.agencyno);
		}
		else if(st_adsm_users.brclvl==SIX_BRCLVL)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users where agencyno in " \
								"(select agencyno from adsdb5.t_adsm_agency where agencyno6=\'%s\')",st_adsm_users.agencyno);
		}

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"查询机构信息失败");
				err_msg("[%s:%d] 查询机构信息失败 u_ename=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename);
				return (-1);
		}

		strcpy(tmpbuf,"/outbuf/root");
		i=adssql_fetch_resultxml(tmpbuf);
		strcat(tmpbuf,"/totalcount");
		adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
		totalcount=atoi(sql);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"获取机构信息失败");
				err_msg("[%s:%d] 获取机构信息失败 u_ename=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename);
				return (-1);
		}
		else if(totalcount>0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"该用户有下级用户不能删除");
				err_msg("[%s:%d] 该用户有下级用户 u_ename=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename);
				return (-1);
		}

		snprintf(sql,sizeof(sql),"delete from adsdb5.t_adsm_users where u_ename=\'%s\' and agencyno=\'%s\'",st_adsm_users.u_ename,st_adsm_users.agencyno);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_DELETE_USER_INFO);
				strcpy(g_hostio.pub_errmsg,"删除用户信息失败");
				err_msg("[%s:%d] 删除用户信息失败 u_ename=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename);
				return(-1);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_query_user_list
 *          Desc: 第9号 用户资料查询
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-22
 *-----------------------------------------------------------------------*/
short adsm_query_user_list()
{
		char tmpbuf[256];
		char xmlpath[1024];
		int  totalcount;              //总笔数
		int  totalpage;               //总页数
		int  pageno;                  //查询页数
		int  pagecount;               //显示笔数
		int  startcount;              //起始笔数
		int  endcount;                //结束笔数
		char u_ename[32+1];           //登陆柜员号
		char u_cname[128+1];          //中文名

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_USERS st_adsm_users;

		/* 写操作日志 */
		add_sys_log_mana();

		/* 获取xml报文 */
		memset(&st_adsm_users,0,sizeof(st_adsm_users));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                   //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));       //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                   //登录机构级别
		useragencylv=atoi(tmpbuf);

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_ename",u_ename,sizeof(u_ename));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_cname",u_cname,sizeof(u_cname));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/pageno",tmpbuf,sizeof(tmpbuf));
		pageno=atoi(tmpbuf);                                                                      //页数
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/pagecount",tmpbuf,sizeof(tmpbuf));
		pagecount=atoi(tmpbuf);

		if(strlen(u_ename) == 0&& strlen(u_cname)==0)
		{
				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename<>\'%s\' " \
										"and u.agencyno=a.agencyno",username);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno1=\'%s\') and u.agencyno=a.agencyno",useragencyno);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno2=\'%s\') and u.agencyno=a.agencyno",useragencyno);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno3=\'%s\') and u.agencyno=a.agencyno",useragencyno);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno4=\'%s\') and u.agencyno=a.agencyno",useragencyno);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno5=\'%s\') and u.agencyno=a.agencyno",useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"查询总笔数失败");
						err_msg("[%s:%d] 查询总笔数失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/totalcount");
				adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
				totalcount=atoi(sql);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"获取用户信息总笔数失败");
						err_msg("[%s:%d] 获取用户信息总笔数失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return (-1);
				}
				else if(i==0)
				{
						sprintf(tmpbuf,"%d",totalcount);
						adsxml_SetElement(g_xmlhandle,"/outbuf/root/totalcount",tmpbuf);     //总笔数
						route_msg("[%s:%d] 查询用户信息没有记录 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return (0);
				}

				CHECK(query_flag_count(&pageno,&pagecount,&totalcount,&startcount,&endcount));

				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename<>\'%s\' and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",username,startcount,pagecount);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno1=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",useragencyno,startcount,pagecount);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno2=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",useragencyno,startcount,pagecount);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno3=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",useragencyno,startcount,pagecount);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno4=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",useragencyno,startcount,pagecount);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno5=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",useragencyno,startcount,pagecount);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_USER_INFO);
						strcpy(g_hostio.pub_errmsg,"查询用户信息失败");
						err_msg("[%s:%d] 查询用户信息失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_USER_INFO);
						strcpy(g_hostio.pub_errmsg,"查询用户信息获取数据失败");
						err_msg("[%s:%d] 查询用户信息获取数据失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return(-1);
				}
		}
		else if(strlen(u_ename) == 0&& strlen(u_cname)> 0)
		{
				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename<>\'%s\' " \
										"and u.u_cname=\'%s\' and u.agencyno=a.agencyno",username,u_cname);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_cname=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno1=\'%s\') " \
										"and u.agencyno=a.agencyno",u_cname,useragencyno);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_cname=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno2=\'%s\') " \
										"and u.agencyno=a.agencyno",u_cname,useragencyno);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_cname=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno3=\'%s\') " \
										"and u.agencyno=a.agencyno",u_cname,useragencyno);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_cname=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno4=\'%s\') " \
										"and u.agencyno=a.agencyno",u_cname,useragencyno);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_cname=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno5=\'%s\') " \
										"and u.agencyno=a.agencyno",u_cname,useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"查询总笔数失败");
						err_msg("[%s:%d] 查询总笔数失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/totalcount");
				adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
				totalcount=atoi(sql);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"获取用户信息总笔数失败");
						err_msg("[%s:%d] 获取用户信息总笔数失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return (-1);
				}
				else if(i==0)
				{
						sprintf(tmpbuf,"%d",totalcount);
						adsxml_SetElement(g_xmlhandle,"/outbuf/root/totalcount",tmpbuf);     //总笔数
						route_msg("[%s:%d] 查询用户信息没有记录 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return (0);
				}

				CHECK(query_flag_count(&pageno,&pagecount,&totalcount,&startcount,&endcount));

				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename<>\'%s\' and u.u_cname=\'%s\' " \
										"and u.agencyno=a.agencyno order by u_ename desc limit %d,%d",username,u_cname,startcount,pagecount);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_cname=\'%s\' and u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno1=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_cname,useragencyno,startcount,pagecount);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_cname=\'%s\' and u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno2=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_cname,useragencyno,startcount,pagecount);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_cname=\'%s\' and u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno3=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_cname,useragencyno,startcount,pagecount);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_cname=\'%s\' and u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno4=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_cname,useragencyno,startcount,pagecount);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_cname=\'%s\' and u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno5=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_cname,useragencyno,startcount,pagecount);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_USER_INFO);
						strcpy(g_hostio.pub_errmsg,"查询用户信息失败");
						err_msg("[%s:%d] 查询用户信息失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_USER_INFO);
						strcpy(g_hostio.pub_errmsg,"查询用户信息获取数据失败");
						err_msg("[%s:%d] 查询用户信息获取数据失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return(-1);
				}
		}
		else if(strlen(u_ename) > 0&& strlen(u_cname) == 0)
		{
				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename<>\'%s\' " \
										"and u.u_ename=\'%s\' and u.agencyno=a.agencyno",username,u_ename);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno1=\'%s\') " \
										"and u.agencyno=a.agencyno",u_ename,useragencyno);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno2=\'%s\') " \
										"and u.agencyno=a.agencyno",u_ename,useragencyno);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno3=\'%s\') " \
										"and u.agencyno=a.agencyno",u_ename,useragencyno);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno4=\'%s\') " \
										"and u.agencyno=a.agencyno",u_ename,useragencyno);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno5=\'%s\') " \
										"and u.agencyno=a.agencyno",u_ename,useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"查询总笔数失败");
						err_msg("[%s:%d] 查询总笔数失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/totalcount");
				adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
				totalcount=atoi(sql);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"获取用户信息总笔数失败");
						err_msg("[%s:%d] 获取用户信息总笔数失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return (-1);
				}
				else if(i==0)
				{
						sprintf(tmpbuf,"%d",totalcount);
						adsxml_SetElement(g_xmlhandle,"/outbuf/root/totalcount",tmpbuf);     //总笔数
						route_msg("[%s:%d] 查询用户信息没有记录 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return (0);
				}

				CHECK(query_flag_count(&pageno,&pagecount,&totalcount,&startcount,&endcount));

				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename<>\'%s\' and u.u_ename=\'%s\' " \
										"and u.agencyno=a.agencyno order by u_ename desc limit %d,%d",username,u_ename,startcount,pagecount);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' and u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno1=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_ename,useragencyno,startcount,pagecount);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' and u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno2=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_ename,useragencyno,startcount,pagecount);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' and u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno3=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_ename,useragencyno,startcount,pagecount);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' and u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno4=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_ename,useragencyno,startcount,pagecount);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' and u.agencyno in " \
										"(select agencyno from adsdb5.t_adsm_agency where agencyno5=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_ename,useragencyno,startcount,pagecount);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_USER_INFO);
						strcpy(g_hostio.pub_errmsg,"查询用户信息失败");
						err_msg("[%s:%d] 查询用户信息失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_USER_INFO);
						strcpy(g_hostio.pub_errmsg,"查询用户信息获取数据失败");
						err_msg("[%s:%d] 查询用户信息获取数据失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return(-1);
				}
		}
		else if(strlen(u_ename)>0&& strlen(u_cname)> 0)
		{
				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename<>\'%s\' " \
										"and u.u_ename=\'%s\' and u.u_cname=\'%s\' and u.agencyno=a.agencyno",username,u_ename,u_cname);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' " \
										"and u.u_cname=\'%s\' and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno1=\'%s\') " \
										"and u.agencyno=a.agencyno",u_ename,u_cname,useragencyno);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' " \
										"and u.u_cname=\'%s\' and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno2=\'%s\') " \
										"and u.agencyno=a.agencyno",u_ename,u_cname,useragencyno);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' " \
										"and u.u_cname=\'%s\' and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno3=\'%s\') " \
										"and u.agencyno=a.agencyno",u_ename,u_cname,useragencyno);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' " \
										"and u.u_cname=\'%s\' and agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno4=\'%s\') " \
										"and u.agencyno=a.agencyno",u_ename,u_cname,useragencyno);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' " \
										"and u.u_cname=\'%s\' and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno5=\'%s\') " \
										"and u.agencyno=a.agencyno",u_ename,u_cname,useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"查询总笔数失败");
						err_msg("[%s:%d] 查询总笔数失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/totalcount");
				adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
				totalcount=atoi(sql);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"获取用户信息总笔数失败");
						err_msg("[%s:%d] 获取用户信息总笔数失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return (-1);
				}
				else if(i==0)
				{
						sprintf(tmpbuf,"%d",totalcount);
						adsxml_SetElement(g_xmlhandle,"/outbuf/root/totalcount",tmpbuf);     //总笔数
						route_msg("[%s:%d] 查询用户信息没有记录 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return (0);
				}

				CHECK(query_flag_count(&pageno,&pagecount,&totalcount,&startcount,&endcount));

				if(strcmp(username,SUPER_USER)==0)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename<>\'%s\' and u.u_ename=\'%s\' " \
										"and u.u_cname=\'%s\' and u.agencyno=a.agencyno order by u_ename desc limit %d,%d",
										username,u_ename,u_cname,startcount,pagecount);
				}
				else if(useragencylv==FIRST_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' and u.u_cname=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno1=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_ename,u_cname,useragencyno,startcount,pagecount);
				}
				else if(useragencylv==SECOND_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' and u.u_cname=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno2=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_ename,u_cname,useragencyno,startcount,pagecount);
				}
				else if(useragencylv==THREE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' and u.u_cname=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno3=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_ename,u_cname,useragencyno,startcount,pagecount);
				}
				else if(useragencylv==FOUR_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' and u.u_cname=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno4=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_ename,u_cname,useragencyno,startcount,pagecount);
				}
				else if(useragencylv==FIVE_BRCLVL)
				{
						snprintf(sql,sizeof(sql),"select u.u_ename,u.u_cname,u.u_gender,u.u_mobile,u.u_state,u.brclvl,u.agencyno,u.u_remark,a.aname " \
										"from adsdb5.t_adsm_users u,adsdb5.t_adsm_agency a where u.u_ename=\'%s\' and u.u_cname=\'%s\' " \
										"and u.agencyno in (select agencyno from adsdb5.t_adsm_agency where agencyno5=\'%s\') and u.agencyno=a.agencyno " \
										"order by u_ename desc limit %d,%d",u_ename,u_cname,useragencyno,startcount,pagecount);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_USER_INFO);
						strcpy(g_hostio.pub_errmsg,"查询用户信息失败");
						err_msg("[%s:%d] 查询用户信息失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_USER_INFO);
						strcpy(g_hostio.pub_errmsg,"查询用户信息获取数据失败");
						err_msg("[%s:%d] 查询用户信息获取数据失败 u_ename=[%s] u_cname=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,u_ename,u_cname,pageno,pagecount);
						return(-1);
				}
		}
		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_query_user_modify_info
 *          Desc: 第10号-修改用户查询(显示)
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-22
 *-----------------------------------------------------------------------*/
short adsm_query_user_modify_info()
{
		char tmpbuf[64];

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_USERS st_adsm_users;

		/* 获取xml报文 */
		memset(&st_adsm_users,0,sizeof(st_adsm_users));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                      //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));          //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                      //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_ename",st_adsm_users.u_ename,sizeof(st_adsm_users.u_ename));

		snprintf(sql,sizeof(sql),"select u_ename,u_cname,u_gender,u_mobile,u_state,brclvl,agencyno,u_remark from adsdb5.t_adsm_users " \
						"where u_ename=\'%s\'",st_adsm_users.u_ename);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_USER_INFO);
				strcpy(g_hostio.pub_errmsg,"查询用户息失败");
				err_msg("[%s:%d] 查询用户息失败 u_ename=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename);
				return(-1);
		}

		strcpy(tmpbuf,"/outbuf/root");
		i=adssql_fetch_resultxml_mul(tmpbuf);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_USER_INFO);
				strcpy(g_hostio.pub_errmsg,"获取用户信息失败");
				err_msg("[%s:%d] 获取用户信息失败 u_ename=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename);
				return(-1);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_query_login_user_droit_view
 *          Desc: 第11号- 登录用户权限设置显示
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-02
 *-----------------------------------------------------------------------*/
short adsm_query_login_user_droit_view()
{
		char tmpbuf[64];

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_USERS st_adsm_users;

		/* 获取xml报文 */
		memset(&st_adsm_users,0,sizeof(st_adsm_users));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                      //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));          //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                      //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_ename",st_adsm_users.u_ename,sizeof(st_adsm_users.u_ename));

		snprintf(sql,sizeof(sql),"select u_droit_value from adsdb5.t_adsm_users where u_ename=\'%s\'",st_adsm_users.u_ename);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_U_DROIT_VALUE);
				strcpy(g_hostio.pub_errmsg,"查询用户权限位失败");
				err_msg("[%s:%d] 查询用户权限位失败 u_ename=[%d]",__FILE__,__LINE__,st_adsm_users.u_ename);
				return(-1);
		}

		strcpy(tmpbuf,"/outbuf/root");
		i=adssql_fetch_resultxml_mul(tmpbuf);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_U_DROIT_VALUE);
				strcpy(g_hostio.pub_errmsg,"获取用户权限位失败");
				err_msg("[%s:%d] 获取用户权限位失败 u_ename=[%d]",__FILE__,__LINE__,st_adsm_users.u_ename);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_query_login_user_droit
 *          Desc: 第12号-设置登录用户权限
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-02
 *-----------------------------------------------------------------------*/
short adsm_query_login_user_droit()
{
		char tmpbuf[64];

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_USERS st_adsm_users;

		/* 写操作日志 */
		add_sys_log_mana();

		/* 获取xml报文 */
		memset(&st_adsm_users,0,sizeof(st_adsm_users));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                      //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));          //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                      //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_droit_value",st_adsm_users.u_droit_value,sizeof(st_adsm_users.u_droit_value));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_ename",st_adsm_users.u_ename,sizeof(st_adsm_users.u_ename));

		snprintf(sql,sizeof(sql),"update adsdb5.t_adsm_users set u_droit_value=\'%s\' where u_ename=\'%s\'",
						st_adsm_users.u_droit_value,st_adsm_users.u_ename);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_UPDATE_U_DROIT_VALUE);
				strcpy(g_hostio.pub_errmsg,"更新用户权限位失败");
				err_msg("[%s:%d] 更新用户权限位失败 u_droit_value=[%s]",__FILE__,__LINE__,st_adsm_users.u_droit_value);
				return(-1);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_modify_user_pwd_info
 *          Desc: 第13号-修改密码
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-23
 *-----------------------------------------------------------------------*/
short adsm_modify_user_pwd_info()
{
		char tmpbuf[64+1];
		int  totalcount;
		char old_password[100+1];

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_USERS st_adsm_users;

		/* 写操作日志 */
		add_sys_log_mana();

		/* 获取xml报文 */
		memset(&st_adsm_users,0,sizeof(st_adsm_users));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                                   //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));                       //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                                   //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_password",st_adsm_users.u_password,sizeof(st_adsm_users.u_password)); //新密码
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/old_password",old_password,sizeof(old_password));                       //旧密码

		check_user_pwd_info(username,old_password,&totalcount);
		if(totalcount==0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_PASSWORD);
				strcpy(g_hostio.pub_errmsg,"旧密码错误");
				err_msg("[%s:%d] 旧密码错误 u_ename=[%s] u_password=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename,st_adsm_users.u_password);
				return(-1);
		}

		snprintf(sql,sizeof(sql),"update adsdb5.t_adsm_users set u_password=\'%s\' where u_ename=\'%s\'",st_adsm_users.u_password,username);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_UPDATE_USER_PASSWORD);
				strcpy(g_hostio.pub_errmsg,"更新用户密码失败");
				err_msg("[%s:%d] 更新用户密码失败  u_password=[%s] u_password=[%s]",__FILE__,__LINE__,st_adsm_users.u_password,username);
				return(-1);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_query_sys_log_mana
 *          Desc: 第14号 系统日志查询
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-21
 *-----------------------------------------------------------------------*/
short adsm_query_sys_log_mana()
{
		char tmpbuf[256];
		char startdate[20+1];      //开始时间
		char enddate[20+1];        //结束时间
		char xmlpath[1024];
		int  totalcount;           //总笔数
		int  totalpage;            //总页数
		int  pageno;               //查询页数
		int  pagecount;            //显示笔数
		int  startcount;           //起始笔数
		int  endcount;             //结束笔数
		char l_man[50+1];          //登陆人

		char username[100+1];      //登录柜员号
		char useragencyno[32+1];   //登录机构号
		int  useragencylv;         //登录机构级别
		struct ST_ADSM_FLOGS st_adsm_flogs;

		/* 获取xml报文 */
		memset(&st_adsm_flogs,0,sizeof(st_adsm_flogs));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                      //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));          //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                      //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/startdate",startdate,sizeof(startdate));                    //开始时间
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/enddate",enddate,sizeof(enddate));                        //结束时间
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/l_man",l_man,sizeof(l_man));                              //登录人
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/pageno",tmpbuf,sizeof(tmpbuf));
		pageno=atoi(tmpbuf);                                                                                      //页数
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/pagecount",tmpbuf,sizeof(tmpbuf));
		pagecount=atoi(tmpbuf);                                                                                     //显示笔数
		strcpy(tmpbuf,SUPER_USER);

		if(strlen(l_man)==0)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_flogs where l_time>=\'%s\' AND l_time<=\'%s\'",
								startdate,enddate);

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"查询总笔数失败");
						err_msg("[%s:%d] 查询总笔数失败 startdate=[%s] enddate=[%s] l_man=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,startdate,enddate,l_man,pageno,pagecount);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/totalcount");
				adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
				totalcount=atoi(sql);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"获取总笔数失败");
						err_msg("[%s:%d] 获取总笔数失败 startdate=[%s] enddate=[%s] l_man=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,startdate,enddate,l_man,pageno,pagecount);
						return (-1);
				}
				else if(i==0)
				{
						sprintf(tmpbuf,"%d",totalcount);
						adsxml_SetElement(g_xmlhandle,"/outbuf/root/totalcount",tmpbuf);     //总笔数
						route_msg("[%s:%d] 查询系统日志没有记录 startdate=[%s] enddate=[%s] l_man=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,startdate,enddate,l_man,pageno,pagecount); 
						return (0);
				}

				CHECK(query_flag_count(&pageno,&pagecount,&totalcount,&startcount,&endcount)); 

				snprintf(sql,sizeof(sql),"select l_time,l_ip,l_opsys,l_opsys_name,l_browser,l_model,l_man from adsdb5.t_adsm_flogs " \
								"where l_time>=\'%s\' and l_time<=\'%s\' order by l_time desc limit %d,%d",
								startdate,enddate,startcount,pagecount);

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_SYS_LOG_INFO);
						strcpy(g_hostio.pub_errmsg,"查询系统日志失败");
						err_msg("[%s:%d] 查询系统日志失败 startdate=[%s] enddate=[%s] l_man=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,startdate,enddate,l_man,pageno,pagecount); 
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_SYS_LOG_INFO);
						strcpy(g_hostio.pub_errmsg,"获取系统日志失败");
						err_msg("[%s:%d] 获取系统日志失败 startdate=[%s] enddate=[%s] l_man=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,startdate,enddate,l_man,pageno,pagecount); 
						return(-1);
				}
		}
		else
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_flogs where l_time>=\'%s\' and l_time<=\'%s\' and l_man=\'%s\'",
								startdate,enddate,l_man);

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"查询总笔数失败");
						err_msg("[%s:%d] 查询总笔数失败 startdate=[%s] enddate=[%s] l_man=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,startdate,enddate,l_man,pageno,pagecount);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/totalcount");
				adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
				totalcount=atoi(sql);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"获取总笔数失败");
						err_msg("[%s:%d] 获取总笔数失败 startdate=[%s] enddate=[%s] l_man=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,startdate,enddate,l_man,pageno,pagecount);
						return (-1);
				}
				else if(i==0)
				{
						sprintf(tmpbuf,"%d",totalcount);
						adsxml_SetElement(g_xmlhandle,"/outbuf/root/totalcount",tmpbuf);     //总笔数
						route_msg("[%s:%d] 查询系统日志没有记录 startdate=[%s] enddate=[%s] l_man=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,startdate,enddate,l_man,pageno,pagecount); 
						return (0);
				}

				CHECK(query_flag_count(&pageno,&pagecount,&totalcount,&startcount,&endcount)); 

				snprintf(sql,sizeof(sql),"select l_time,l_ip,l_opsys,l_opsys_name,l_browser,l_model,l_man from adsdb5.t_adsm_flogs " \
								"where l_time>=\'%s\' and l_time<=\'%s\' and l_man=\'%s\' order by l_time desc limit %d,%d",
								startdate,enddate,l_man,startcount,pagecount);

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_SYS_LOG_INFO);
						strcpy(g_hostio.pub_errmsg,"查询系统日志失败");
						err_msg("[%s:%d] 查询系统日志失败 startdate=[%s] enddate=[%s] l_man=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,startdate,enddate,l_man,pageno,pagecount); 
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_SYS_LOG_INFO);
						strcpy(g_hostio.pub_errmsg,"获取系统日志失败");
						err_msg("[%s:%d] 获取系统日志失败 startdate=[%s] enddate=[%s] l_man=[%s] pageno=[%d] pagecount=[%d]",
										__FILE__,__LINE__,startdate,enddate,l_man,pageno,pagecount); 
						return(-1);
				}
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_tab_mana_list
 *          Desc: 第15号-公告显示
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-18
 *-----------------------------------------------------------------------*/
short adsm_tab_mana_list()
{
		char tmpbuf[64];
		char xmlpath[1024]; 
		int  pageno;                 //查询页数
		int  pagecount;              //显示笔数
		int  totalcount;             //总笔数

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_FSYS_PARA st_adsm_fsys_para;

		memset(&st_adsm_fsys_para,0,sizeof(st_adsm_fsys_para));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                      //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));          //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                      //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/pageno",tmpbuf,sizeof(tmpbuf));
		pageno=atoi(tmpbuf);                                                                      //页数
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/pagecount",tmpbuf,sizeof(tmpbuf));          //显示笔数
		pagecount=atoi(tmpbuf);   

		snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_fsys_para");

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"查询公告信息总笔数出错");
				err_msg("[%s:%d] 查询公告信息总笔数出错",__FILE__,__LINE__);
				return (-1);
		}

		strcpy(tmpbuf,"/outbuf/root");
		i=adssql_fetch_resultxml(tmpbuf);
		strcat(tmpbuf,"/totalcount");
		adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
		totalcount=atoi(sql);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"获取公告信息笔数出错");
				err_msg("[%s:%d] 获取公告信息笔数出错",__FILE__,__LINE__);
				return (-1);
		}
		else if(i==0)
		{
				sprintf(tmpbuf,"%d",totalcount);
				adsxml_SetElement(g_xmlhandle,"/outbuf/root/totalcount",tmpbuf);     //总笔数
				route_msg("[%s:%d] 没有公告信息记录",__FILE__,__LINE__);
				return (0);
		}

		snprintf(sql,sizeof(sql),"select sp_ename,sp_cname,sp_value,sp_remark from adsdb5.t_adsm_fsys_para");

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_FSYS_PARA_INFO);
				strcpy(g_hostio.pub_errmsg,"查询公告信息出错");
				err_msg("[%s:%d] 查询公告信息出错",__FILE__,__LINE__);
				return (-1);
		}

		strcpy(tmpbuf,"/outbuf/root/record");
		i=adssql_fetch_resultxml_mul(tmpbuf);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_FSYS_PARA_INFO);
				strcpy(g_hostio.pub_errmsg,"获取公告信息失败");
				err_msg("[%s:%d] 获取公告信息失败",__FILE__,__LINE__);
				return (-1);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_tab_mana_save
 *          Desc: 第16号-公告保存(修改)
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-18
 *-----------------------------------------------------------------------*/
short adsm_tab_mana_save()
{
		char tmpbuf[64+1];
		int  totalcount;
		char placard[128+1];
		char dataCleanCyc[128+1];
		char hisDataTime[128+1];
		char findSysData[128+1];

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_FSYS_PARA st_adsm_fsys_para;

		/* 写操作日志 */
		add_sys_log_mana();

		/* 获取xml报文 */
		memset(&st_adsm_fsys_para,0,sizeof(st_adsm_fsys_para));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                      //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));          //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                      //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/placard",placard,sizeof(placard));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/dataCleanCyc",dataCleanCyc,sizeof(dataCleanCyc));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/hisDataTime",hisDataTime,sizeof(hisDataTime));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/findSysData",findSysData,sizeof(findSysData));

		strcpy(st_adsm_fsys_para.sp_ename,"placard");
		strcpy(st_adsm_fsys_para.sp_cname,"公告管理");
		strcpy(st_adsm_fsys_para.sp_value,placard);
		strcpy(st_adsm_fsys_para.sp_remark,"");

		snprintf(sql,sizeof(sql),"delete from adsdb5.t_adsm_fsys_para where sp_ename=\'%s\'",st_adsm_fsys_para.sp_ename);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_DELETE_FSYS_PARA_INFO);
				strcpy(g_hostio.pub_errmsg,"删除公告信息失败");
				err_msg("[%s:%d] 删除公告信息失败 placard=[%s] dataCleanCyc=[%s] hisDataTime=[%s] findSysData=[%s]",
								__FILE__,__LINE__,placard,dataCleanCyc,hisDataTime,findSysData);
				return(-1);
		}

		snprintf(sql,sizeof(sql),"insert into adsdb5.t_adsm_fsys_para set sp_ename=\'%s\',sp_cname=\'%s\',sp_value=\'%s\',sp_remark=\'%s\'", 
						st_adsm_fsys_para.sp_ename,st_adsm_fsys_para.sp_cname,st_adsm_fsys_para.sp_value,st_adsm_fsys_para.sp_remark);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_INSERT_FSYS_PARA_INFO);
				strcpy(g_hostio.pub_errmsg,"插入公告信息失败");
				err_msg("[%s:%d] 插入公告信息失败  placard=[%s] dataCleanCyc=[%s] hisDataTime=[%s] findSysData=[%s]",
								__FILE__,__LINE__,placard,dataCleanCyc,hisDataTime,findSysData);
		}

		memset(&st_adsm_fsys_para,0,sizeof(st_adsm_fsys_para));
		strcpy(st_adsm_fsys_para.sp_ename,"dataCleanCyc");
		strcpy(st_adsm_fsys_para.sp_cname,"当前数据清理周期");
		strcpy(st_adsm_fsys_para.sp_value,dataCleanCyc);
		strcpy(st_adsm_fsys_para.sp_remark,"");

		snprintf(sql,sizeof(sql),"delete from adsdb5.t_adsm_fsys_para where sp_ename=\'%s\'",st_adsm_fsys_para.sp_ename);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_DELETE_FSYS_PARA_INFO);
				strcpy(g_hostio.pub_errmsg,"删除公告信息失败");
				err_msg("[%s:%d] 删除公告信息失败 placard=[%s] dataCleanCyc=[%s] hisDataTime=[%s] findSysData=[%s]",
								__FILE__,__LINE__,placard,dataCleanCyc,hisDataTime,findSysData);
				return(-1);
		}

		snprintf(sql,sizeof(sql),"insert into adsdb5.t_adsm_fsys_para set sp_ename=\'%s\',sp_cname=\'%s\',sp_value=\'%s\',sp_remark=\'%s\'", 
						st_adsm_fsys_para.sp_ename,st_adsm_fsys_para.sp_cname,st_adsm_fsys_para.sp_value,st_adsm_fsys_para.sp_remark);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_INSERT_FSYS_PARA_INFO);
				strcpy(g_hostio.pub_errmsg,"插入公告信息失败");
				err_msg("[%s:%d] 插入公告信息失败  placard=[%s] dataCleanCyc=[%s] hisDataTime=[%s] findSysData=[%s]",
								__FILE__,__LINE__,placard,dataCleanCyc,hisDataTime,findSysData);
		}

		memset(&st_adsm_fsys_para,0,sizeof(st_adsm_fsys_para));
		strcpy(st_adsm_fsys_para.sp_ename,"hisDataTime");
		strcpy(st_adsm_fsys_para.sp_cname,"历史数据保留最长时间");
		strcpy(st_adsm_fsys_para.sp_value,hisDataTime);
		strcpy(st_adsm_fsys_para.sp_remark,"");

		snprintf(sql,sizeof(sql),"delete from adsdb5.t_adsm_fsys_para where sp_ename=\'%s\'",st_adsm_fsys_para.sp_ename);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_DELETE_FSYS_PARA_INFO);
				strcpy(g_hostio.pub_errmsg,"删除公告信息失败");
				err_msg("[%s:%d] 删除公告信息失败 placard=[%s] dataCleanCyc=[%s] hisDataTime=[%s] findSysData=[%s]",
								__FILE__,__LINE__,placard,dataCleanCyc,hisDataTime,findSysData);
				return(-1);
		}

		snprintf(sql,sizeof(sql),"insert into adsdb5.t_adsm_fsys_para set sp_ename=\'%s\',sp_cname=\'%s\',sp_value=\'%s\',sp_remark=\'%s\'", 
						st_adsm_fsys_para.sp_ename,st_adsm_fsys_para.sp_cname,st_adsm_fsys_para.sp_value,st_adsm_fsys_para.sp_remark);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_INSERT_FSYS_PARA_INFO);
				strcpy(g_hostio.pub_errmsg,"插入公告信息失败");
				err_msg("[%s:%d] 插入公告信息失败  placard=[%s] dataCleanCyc=[%s] hisDataTime=[%s] findSysData=[%s]",
								__FILE__,__LINE__,placard,dataCleanCyc,hisDataTime,findSysData);
		}

		memset(&st_adsm_fsys_para,0,sizeof(st_adsm_fsys_para));
		strcpy(st_adsm_fsys_para.sp_ename,"findSysData");
		strcpy(st_adsm_fsys_para.sp_cname,"查询系统数据保留时间");
		strcpy(st_adsm_fsys_para.sp_value,findSysData);
		strcpy(st_adsm_fsys_para.sp_remark,"");

		snprintf(sql,sizeof(sql),"delete from adsdb5.t_adsm_fsys_para where sp_ename=\'%s\'",st_adsm_fsys_para.sp_ename);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_DELETE_FSYS_PARA_INFO);
				strcpy(g_hostio.pub_errmsg,"删除公告信息失败");
				err_msg("[%s:%d] 删除公告信息失败 placard=[%s] dataCleanCyc=[%s] hisDataTime=[%s] findSysData=[%s]",
								__FILE__,__LINE__,placard,dataCleanCyc,hisDataTime,findSysData);
				return(-1);
		}

		snprintf(sql,sizeof(sql),"insert into adsdb5.t_adsm_fsys_para set sp_ename=\'%s\',sp_cname=\'%s\',sp_value=\'%s\',sp_remark=\'%s\'", 
						st_adsm_fsys_para.sp_ename,st_adsm_fsys_para.sp_cname,st_adsm_fsys_para.sp_value,st_adsm_fsys_para.sp_remark);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_INSERT_FSYS_PARA_INFO);
				strcpy(g_hostio.pub_errmsg,"插入公告信息失败");
				err_msg("[%s:%d] 插入公告信息失败  placard=[%s] dataCleanCyc=[%s] hisDataTime=[%s] findSysData=[%s]",
								__FILE__,__LINE__,placard,dataCleanCyc,hisDataTime,findSysData);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_check_login_state
 *          Desc: 第17号-检查登录用户
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-24
 *-----------------------------------------------------------------------*/
short adsm_check_login_state()
{
		char tmpbuf[64];
		char u_password[100+1];
		int  totalcount;

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_USERS st_adsm_users;

		/* 写操作日志 */
		add_sys_log_mana();

		/* 获取xml报文 */
		memset(&st_adsm_users,0,sizeof(st_adsm_users));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                      //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));          //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                      //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_ename",st_adsm_users.u_ename,sizeof(st_adsm_users.u_ename));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/u_password",u_password,sizeof(u_password));

		if(strlen(st_adsm_users.u_ename) == 0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_ENAME);
				strcpy(g_hostio.pub_errmsg,"用户登陆名为空");
				err_msg("[%s:%d] 用户登陆名为空 u_ename=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename);
				return (-1);
		}

		if(strlen(u_password) == 0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_USER_PASSWORD);
				strcpy(g_hostio.pub_errmsg,"密码为空");
				err_msg("[%s:%d] 密码为空 u_password=[%s]",__FILE__,__LINE__,u_password);
				return (-1);
		}

		snprintf(sql,sizeof(sql),"select u_ename,u_password,u_cname,u_gender,u_mobile,u_state,u_droit_value,agencyno,brclvl from adsdb5.t_adsm_users " \
						"where u_ename=\'%s\'",st_adsm_users.u_ename);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_USER_LOGIN_STATE);
				strcpy(g_hostio.pub_errmsg,"查询用户登录状态失败");
				err_msg("[%s:%d] 查询用户登录状态失败 u_ename=[%s] u_password=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename,u_password);
				return(-1);
		}

		strcpy(tmpbuf,"/outbuf/root");
		i=adssql_fetch_resultxml_mul(tmpbuf);
		strcat(tmpbuf,"/u_password");
		adsxml_GetElement(g_xmlhandle,tmpbuf,st_adsm_users.u_password,sizeof(st_adsm_users.u_password));

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_USER_INFO);
				strcpy(g_hostio.pub_errmsg,"获取用户信息失败");
				err_msg("[%s:%d] 获取用户信息失败 u_ename=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename);
				return(-1);
		}
		else if(i==0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_ENAME);
				strcpy(g_hostio.pub_errmsg,"登录柜员号错误");
				route_msg("[%s:%d] 登录柜员号错误 u_ename=[%s] u_password=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename,u_password);
				return (-1);
		}

		if(strcmp(u_password,st_adsm_users.u_password)!=0)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_PASSWORD);
				strcpy(g_hostio.pub_errmsg,"密码错误");
				err_msg("[%s:%d] 密码错误 u_ename=[%s] u_password=[%s]",__FILE__,__LINE__,st_adsm_users.u_ename,u_password);
				return(-1);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_query_jsp_getname_flag_value
 *          Desc: 第18号-查询滚动公告
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-01
 *-----------------------------------------------------------------------*/
short adsm_query_jsp_getname_flag_value()
{
		char tmpbuf[64];
		char xmlpath[1024];
		int  totalcount;
		char table_name[50+1];
		char value[50+1];
		char name[100+1];

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_FSYS_PARA st_adsm_fsys_para;
		struct ST_ADSM_AGENCY st_adsm_agency;

		memset(&st_adsm_fsys_para,0,sizeof(st_adsm_fsys_para));
		memset(&st_adsm_agency,0,sizeof(st_adsm_agency));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                      //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));          //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                      //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/table_name",table_name,sizeof(table_name));                //表名
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/value",value,sizeof(value));                               //查询条件
		strcpy(st_adsm_fsys_para.sp_ename,"placard");

		if(strcmp(table_name,"t_adsm_fsys_para")==0)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_fsys_para where sp_ename=\'%s\'",st_adsm_fsys_para.sp_ename);

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"查询sp_value总笔数出错");
						err_msg("[%s:%d] 查询sp_value总笔数出错 table_name=[%s] value=[%s]",__FILE__,__LINE__,table_name,value);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/totalcount");
				adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
				totalcount=atoi(sql);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"获取sp_value笔数出错");
						err_msg("[%s:%d] 获取sp_value笔数出错 table_name=[%s] value=[%s]",__FILE__,__LINE__,table_name,value);
						return (-1);
				}
				else if(i==0)
				{
						sprintf(tmpbuf,"%d",totalcount);
						adsxml_SetElement(g_xmlhandle,"/outbuf/root/totalcount",tmpbuf);     //总笔数
						route_msg("[%s:%d] 没有sp_value信息记录 table_name=[%s] value=[%s]",__FILE__,__LINE__,table_name,value);
						return (0);
				}

				snprintf(sql,sizeof(sql),"select sp_value name from adsdb5.t_adsm_fsys_para where sp_ename=\'%s\'",st_adsm_fsys_para.sp_ename);

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_SPVALUE);
						strcpy(g_hostio.pub_errmsg,"查询sp_value失败");
						err_msg("[%s:%d] 查询sp_value失败 table_name=[%s] value=[%s]",__FILE__,__LINE__,table_name,value);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_SPVALUE);
						strcpy(g_hostio.pub_errmsg,"获取sp_value失败");
						err_msg("[%s:%d] 获取sp_value失败 table_name=[%s] value=[%s]",__FILE__,__LINE__,table_name,value);
						return(-1);
				}  
		}
		else if(strcmp(table_name,"st_adsm_agency")==0)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno=\'%s\'",value);

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"查询aname总笔数出错");
						err_msg("[%s:%d] 查询aname总笔数出错 table_name=[%s] value=[%s]",__FILE__,__LINE__,table_name,value);
						return (-1);
				}

				strcpy(tmpbuf,"/outbuf/root");
				i=adssql_fetch_resultxml(tmpbuf);
				strcat(tmpbuf,"/totalcount");
				adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
				totalcount=atoi(sql);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
						strcpy(g_hostio.pub_errmsg,"获取aname总笔数出错");
						err_msg("[%s:%d] 获取aname总笔数出错  table_name=[%s] value=[%s]",__FILE__,__LINE__,table_name,value);
						return (-1);
				}
				else if(i==0)
				{
						sprintf(tmpbuf,"%d",totalcount);
						adsxml_SetElement(g_xmlhandle,"/outbuf/root/totalcount",tmpbuf);     //总笔数
						route_msg("[%s:%d] 没有aname信息 table_name=[%s] value=[%s]",__FILE__,__LINE__,table_name,value);
						return (0);
				}

				snprintf(sql,sizeof(sql),"select aname name from adsdb5.t_adsm_agency where agencyno=\'%s\'",value);

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_SHNAME);
						strcpy(g_hostio.pub_errmsg,"查询aname失败");
						err_msg("[%s:%d] 查询aname失败 table_name=[%s] value=[%s]",__FILE__,__LINE__,table_name,value);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_SHNAME);
						strcpy(g_hostio.pub_errmsg,"获取aname失败");
						err_msg("[%s:%d] 获取aname失败 table_name=[%s] value=[%s]",__FILE__,__LINE__,table_name,value);
						return(-1);
				}  
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_query_jsp_select_flag_value
 *          Desc: 第19号-赋值界面select标签
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-01
 *-----------------------------------------------------------------------*/
short adsm_query_jsp_select_flag_value()
{
		char tmpbuf[64];
		char tmpbuf2[64];
		char xmlpath[1024];
		int  totalcount;
		char table_name[50+1];
		char query_value[50+1];
		char flag[50+1];
		char name[100+1];
		char value[50+1];

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_AGENCY st_adsm_agency;

		memset(&st_adsm_agency,0,sizeof(st_adsm_agency));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));    //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/table_name",table_name,sizeof(table_name));           //表名
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/value",value,sizeof(value));                          //查询条件
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/flag",flag,sizeof(flag));                             //查询标签

		/** 最高机构号 */
		strcpy(tmpbuf,SUPER_AGENCY);

		/** 查询上级机构号或机构号 */
		if(strcmp(table_name,"st_adsm_agency")==0)
		{
				if(strcmp(flag,"agencyno")==0)               //查询机构
				{                                     
						/** 查询机构号和机构名称 */
						if(strcmp(username,SUPER_USER)==0)      //超级用户和总行查询所有
						{                                       
								snprintf(sql,sizeof(sql),"select agencyno,aname from adsdb5.t_adsm_agency where agencyno<>\'%s\' order by agencyno asc",useragencyno);
						}
						else if(useragencylv==FIRST_BRCLVL)
						{
								snprintf(sql,sizeof(sql),"select agencyno,aname from adsdb5.t_adsm_agency where agencyno1=\'%s\' and agencyno<>\'%s\' " \
												"order by agencyno asc",useragencyno,useragencyno);
						}
						else if(useragencylv==SECOND_BRCLVL)
						{
								snprintf(sql,sizeof(sql),"select agencyno,aname from adsdb5.t_adsm_agency where agencyno2=\'%s\' and agencyno<>\'%s\' " \
												"order by agencyno asc",useragencyno,useragencyno);
						}
						else if(useragencylv==THREE_BRCLVL)
						{
								snprintf(sql,sizeof(sql),"select agencyno,aname from adsdb5.t_adsm_agency where agencyno3=\'%s\' and agencyno<>\'%s\' " \
												"order by agencyno asc",useragencyno,useragencyno);
						}
						else if(useragencylv==FOUR_BRCLVL)
						{
								snprintf(sql,sizeof(sql),"select agencyno,aname from adsdb5.t_adsm_agency where agencyno4=\'%s\' and agencyno<>\'%s\' " \
												"order by agencyno asc",useragencyno,useragencyno);
						}
						else if(useragencylv==FIVE_BRCLVL)
						{
								snprintf(sql,sizeof(sql),"select agencyno,aname from adsdb5.t_adsm_agency where agencyno5=\'%s\' and agencyno<>\'%s\' " \
												"order by agencyno asc",useragencyno,useragencyno);
						}

						if(adssql_query(sql,strlen(sql))==-1)
						{
								strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
								strcpy(g_hostio.pub_errmsg,"查询机构号失败");
								err_msg("[%s:%d] 查询机构号失败 table_name=[%s] value=[%s] flag=[%s]",__FILE__,__LINE__,table_name,value,flag);
								return(-1);
						}

						strcpy(tmpbuf,"/outbuf/root/record");
						i=adssql_fetch_resultxml_mul(tmpbuf);

						if(i==-1)
						{
								strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
								strcpy(g_hostio.pub_errmsg,"获取机构号失败");
								err_msg("[%s:%d] 获取机构号失败 table_name=[%s] value=[%s] flag=[%s]",__FILE__,__LINE__,table_name,value,flag);
								return(-1);
						} 
				}
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_print_out_excel_1
 *          Desc: 第20号-导出excel表格1
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-25
 *-----------------------------------------------------------------------*/
short adsm_print_out_excel_1()
{
		char tmpbuf[64];
		char xmlpath[1024];
		int  totalcount;
		char id[64];
		char column0[64];
		char column1[64];
		char column2[64];
		char column3[64];
		char column4[64];
		char column5[64];
		char column6[64];
		char column7[64];
		char column8[64];
		char column9[64];
		char column10[64];
		char column11[64];
		char column12[64];

		/* 写操作日志 */
		add_sys_log_mana();

		snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb.mytest where rownum <=155000");

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"查询导出信息总笔数失败");
				err_msg("[%s:%d] 查询导出信息总笔数失败",__FILE__,__LINE__);
				return (-1);
		}

		strcpy(tmpbuf,"/outbuf/root");
		i=adssql_fetch_resultxml(tmpbuf);
		strcat(tmpbuf,"/totalcount");
		adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
		totalcount=atoi(sql);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"获取公告信息笔数出错");
				err_msg("[%s:%d] 获取公告信息出错",__FILE__,__LINE__);
				return (-1);
		}
		else if(i==0)
		{
				route_msg("[%s:%d] 没有导出信息记录",__FILE__,__LINE__);
				return (0);
		}

		snprintf(sql,sizeof(sql),"select id,column1,column2,column3,column4,column5,column6,column7,column8,column9,column10,column11,column12 " \
						"from adsdb5.t_adsm_agency where rownum <=155000");

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_OUT_EXCEL_INFO);
				strcpy(g_hostio.pub_errmsg,"查询导出信息失败");
				err_msg("[%s:%d] 查询导出信息失败",__FILE__,__LINE__);
				return(-1);
		}

		strcpy(tmpbuf,"/outbuf/root/record");
		i=adssql_fetch_resultxml_mul(tmpbuf);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_OUT_EXCEL_INFO);
				strcpy(g_hostio.pub_errmsg,"获取导出信息失败");
				err_msg("[%s:%d] 获取导出信息失败",__FILE__,__LINE__);
				return(-1);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_print_out_excel_2
 *          Desc: 第21号-导出excel表格2
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-25
 *-----------------------------------------------------------------------*/
short adsm_print_out_excel_2()
{
		char tmpbuf[64];
		char xmlpath[1024];
		int  row;
		char id[64];
		char column0[64];
		char column1[64];
		char column2[64];
		char column3[64];
		char column4[64];
		char column5[64];
		char column6[64];
		char column7[64];
		char column8[64];
		char column9[64];
		char column10[64];
		char column11[64];
		char column12[64];

		/* 写操作日志 */
		add_sys_log_mana();

		snprintf(sql,sizeof(sql),"select count(*) row from adsdb.mytest where rownum <=60000");

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"查询导出信息总笔数失败");
				err_msg("[%s:%d] 查询导出信息总笔数失败",__FILE__,__LINE__);
				return (-1);
		}

		strcpy(tmpbuf,"/outbuf/root");
		i=adssql_fetch_resultxml(tmpbuf);
		strcat(tmpbuf,"/row");
		adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
		row=atoi(sql);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"获取公告信息笔数出错");
				err_msg("[%s:%d] 获取公告信息出错",__FILE__,__LINE__);
				return (-1);
		}
		else if(i==0)
		{
				route_msg("[%s:%d] 没有导出信息记录",__FILE__,__LINE__);
				return (0);
		}

		snprintf(sql,sizeof(sql),"select id,column1,column2,column3,column4,column5,column6,column7,column8,column9,column10,column11,column12 " \
						"from adsdb5.t_adsm_agency where rownum <=60000");

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_OUT_EXCEL_INFO);
				strcpy(g_hostio.pub_errmsg,"查询导出信息失败");
				err_msg("[%s:%d] 查询导出信息失败",__FILE__,__LINE__);
				return(-1);
		}

		strcpy(tmpbuf,"/outbuf/root/record");
		i=adssql_fetch_resultxml_mul(tmpbuf);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_OUT_EXCEL_INFO);
				strcpy(g_hostio.pub_errmsg,"获取导出信息失败");
				err_msg("[%s:%d] 获取导出信息失败",__FILE__,__LINE__);
				return(-1);
		}

		return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: adsm_query_higher_agencyno
 *          Desc: 第36号-查询上级机构级别
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-01
 *-----------------------------------------------------------------------*/
short adsm_query_higher_agencyno()
{
		char tmpbuf[64];
		char value[50+1];
		char name[100+1];
		char xmlpath[1024];
		int  brclvl;

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_AGENCY st_adsm_agency;

		memset(&st_adsm_agency,0,sizeof(st_adsm_agency));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                      //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));          //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                      //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/brclvl",tmpbuf,sizeof(tmpbuf));                           //机构级别
		brclvl=atoi(tmpbuf);

		/*判断机构级别 登陆级别要小于查询级别*/
		if(useragencylv > brclvl)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
				strcpy(g_hostio.pub_errmsg,"登陆用户无权限查询此级别机构");
				err_msg("[%s:%d] 查询上级机构失败  brclvl=[%d]",__FILE__,__LINE__,brclvl);
				return(-1);
		}

		if(strcmp(username,SUPER_USER)==0)                            //超级用户
		{                                                             
				if(brclvl==FIRST_BRCLVL)                                 //查询1级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where brclvl=1 and agencyno<>\'%s\'",useragencyno);
				}
				else if(brclvl==SECOND_BRCLVL)                          //查询2级机构
				{                                           
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where brclvl=2");
				}
				else if(brclvl==THREE_BRCLVL)                           //查询3级机构
				{                                                             
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where brclvl=3");
				}
				else if(brclvl==FOUR_BRCLVL)                            //查询4级机构
				{                                                       
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where brclvl=4");
				}
				else if(brclvl==FIVE_BRCLVL)                            //查询5级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where brclvl=5");
				}
				else if(brclvl==SIX_BRCLVL)                             //查询6级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where brclvl=6");
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"查询上级机构失败");
						err_msg("[%s:%d] 查询上级机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"获取上级机构失败");
						err_msg("[%s:%d] 获取上级机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}
		}
		else if(useragencylv==FIRST_BRCLVL)
		{                                                                                                 //1级机构管理员
				if(brclvl==FIRST_BRCLVL)                                 //查询1级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno=\'%s\'",useragencyno);
				}
				else if(brclvl==SECOND_BRCLVL)                          //查询2级机构
				{                                           
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno1=\'%s\'and brclvl=2",useragencyno);
				}
				else if(brclvl==THREE_BRCLVL)                           //查询3级机构
				{                                                             
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno1=\'%s\' and brclvl=3",useragencyno);
				}
				else if(brclvl==FOUR_BRCLVL)                            //查询4级机构
				{                                                       
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno1=\'%s\' and brclvl=4",useragencyno);
				}
				else if(brclvl==FIVE_BRCLVL)                            //查询5级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno1=\'%s\' and brclvl=5",useragencyno);
				}
				else if(brclvl==SIX_BRCLVL)                             //查询6级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno1=\'%s\' and brclvl=6",useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"查询上级机构失败");
						err_msg("[%s:%d] 查询上级机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"获取上级机构失败");
						err_msg("[%s:%d] 获取上级机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}
		}
		else if(useragencylv==SECOND_BRCLVL) //2级机构管理员
		{                                    
				if(brclvl==SECOND_BRCLVL)                          //查询2级机构
				{                                           
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno=\'%s\'",useragencyno);
				}
				else if(brclvl==THREE_BRCLVL)                           //查询3级机构
				{                                                             
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno2=\'%s\' and brclvl=3",useragencyno);
				}
				else if(brclvl==FOUR_BRCLVL)                            //查询4级机构
				{                                                       
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno2=\'%s\' and brclvl=4",useragencyno);
				}
				else if(brclvl==FIVE_BRCLVL)                            //查询5级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno2=\'%s\' and brclvl=5",useragencyno);
				}
				else if(brclvl==SIX_BRCLVL)                             //查询6级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno2=\'%s\' and brclvl=6",useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"查询上级机构失败");
						err_msg("[%s:%d] 查询上级机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"获取上级机构失败");
						err_msg("[%s:%d] 获取上级机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}
		}
		else if(useragencylv==THREE_BRCLVL) //3级机构管理员
		{                                    
				if(brclvl==THREE_BRCLVL)                               //查询3级机构
				{                                                             
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno=\'%s\'",useragencyno);
				}
				else if(brclvl==FOUR_BRCLVL)                            //查询4级机构
				{                                                       
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno3=\'%s\' and brclvl=4",useragencyno);
				}
				else if(brclvl==FIVE_BRCLVL)                            //查询5级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno3=\'%s\' and brclvl=5",useragencyno);
				}
				else if(brclvl==SIX_BRCLVL)                             //查询6级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno3=\'%s\' and brclvl=6",useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"查询上级机构失败");
						err_msg("[%s:%d] 查询上级机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"获取上级机构失败");
						err_msg("[%s:%d] 获取上级机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}
		}
		else if(useragencylv==FOUR_BRCLVL) //4级机构管理员
		{                                    
				if(brclvl==FOUR_BRCLVL)                            //查询4级机构
				{                                                       
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno=\'%s\'",useragencyno);
				}
				else if(brclvl==FIVE_BRCLVL)                            //查询5级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno4=\'%s\' and brclvl=5",useragencyno);
				}
				else if(brclvl==SIX_BRCLVL)                             //查询6级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno4=\'%s\' and brclvl=6",useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"查询上级机构失败");
						err_msg("[%s:%d] 查询上级机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"获取上级机构失败");
						err_msg("[%s:%d] 获取上级机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}
		}
		else if(useragencylv==FIVE_BRCLVL) //5级机构管理员
		{                                    
				if(brclvl==FIVE_BRCLVL)                            //查询5级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno=\'%s\'",useragencyno);
				}
				else if(brclvl==SIX_BRCLVL)                             //查询6级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select agencyno value,aname name from adsdb5.t_adsm_agency where agencyno5=\'%s\' and brclvl=6",useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"查询上级机构失败");
						err_msg("[%s:%d] 查询上级机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"获取上级机构失败");
						err_msg("[%s:%d] 获取上级机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}
		}
		else 
		{                                    
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO_PRE);
				strcpy(g_hostio.pub_errmsg,"查询机构级别大于6,失败");
				err_msg("[%s:%d] 查询机构失败  brclvl=[%d]",__FILE__,__LINE__,brclvl);
				return(-1);
		}

		return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_query_users_agencyno
 *          Desc: 第37号-查询用户所属机构
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-01
 *-----------------------------------------------------------------------*/
short adsm_query_users_agencyno()
{
		char tmpbuf[64];
		char value[50+1];
		char name[100+1];
		char xmlpath[1024];
		int  totalcount;
		int  brclvl;

		char username[100+1];        //登录柜员号
		char useragencyno[32+1];     //登录机构号
		int  useragencylv;           //登录机构级别
		struct ST_ADSM_AGENCY st_adsm_agency;

		memset(&st_adsm_agency,0,sizeof(st_adsm_agency));
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",username,sizeof(username));                      //登录柜员号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencyno",useragencyno,sizeof(useragencyno));          //登录机构号
		adsxml_GetElement(g_xmlhandle,"/inbuf/root/useragencylv",tmpbuf,sizeof(tmpbuf));                      //登录机构级别
		useragencylv=atoi(tmpbuf);   

		adsxml_GetElement(g_xmlhandle,"/inbuf/root/brclvl",tmpbuf,sizeof(tmpbuf));                           //机构级别
		brclvl=atoi(tmpbuf);

		/*判断机构级别 登陆级别要小于查询级别*/
		if(useragencylv > brclvl)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
				strcpy(g_hostio.pub_errmsg,"登陆用户无权限查询此级别机构");
				err_msg("[%s:%d] 查询上级机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
				return(-1);
		}

		if(strcmp(username,SUPER_USER)==0)                            //超级用户
		{                                                           
				if(brclvl==FIRST_BRCLVL)                                 //查询1级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where brclvl=1 and a.agencyno<>\'%s\' " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}
				else if(brclvl==SECOND_BRCLVL)                          //查询2级机构
				{                                           
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where brclvl=2 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0");
				}
				else if(brclvl==THREE_BRCLVL)                           //查询3级机构
				{                                                             
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where brclvl=3 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0");
				}
				else if(brclvl==FOUR_BRCLVL)                            //查询4级机构
				{                                                       
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where brclvl=4 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0");
				}
				else if(brclvl==FIVE_BRCLVL)                            //查询5级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where brclvl=5 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0");
				}
				else if(brclvl==SIX_BRCLVL)                             //查询6级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where brclvl=6 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0");
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"查询所属机构失败");
						err_msg("[%s:%d] 查询所属机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"获取所属机构失败");
						err_msg("[%s:%d] 获取所属机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}
		}
		else if(useragencylv==FIRST_BRCLVL)
		{                                                                                                 //1级机构管理员
				if(brclvl==FIRST_BRCLVL)                                 //查询1级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno=\'%s\' " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}
				else if(brclvl==SECOND_BRCLVL)                          //查询2级机构
				{                                           
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno1=\'%s\' and brclvl=2 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}
				else if(brclvl==THREE_BRCLVL)                           //查询3级机构
				{                                                             
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno1=\'%s\' and brclvl=3 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno); 
				}
				else if(brclvl==FOUR_BRCLVL)                            //查询4级机构
				{                                                       
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno1=\'%s\' and brclvl=4 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}
				else if(brclvl==FIVE_BRCLVL)                            //查询5级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno1=\'%s\' and brclvl=5 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}
				else if(brclvl==SIX_BRCLVL)                             //查询6级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno1=\'%s\' and brclvl=6 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"查询所属机构失败");
						err_msg("[%s:%d] 查询所属机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"获取所属机构失败");
						err_msg("[%s:%d] 获取所属机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}
		}
		else if(useragencylv==SECOND_BRCLVL) //2级机构管理员
		{                                    
				if(brclvl==SECOND_BRCLVL)                          //查询2级机构
				{                                           
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno=\'%s\' " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}
				else if(brclvl==THREE_BRCLVL)                           //查询3级机构
				{                                                             
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno2=\'%s\' and brclvl=3 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno); 
				}
				else if(brclvl==FOUR_BRCLVL)                            //查询4级机构
				{                                                       
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno2=\'%s\' and brclvl=4 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}
				else if(brclvl==FIVE_BRCLVL)                            //查询5级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno2=\'%s\' and brclvl=5 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}
				else if(brclvl==SIX_BRCLVL)                             //查询6级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno2=\'%s\' and brclvl=6 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"查询所属机构失败");
						err_msg("[%s:%d] 查询所属机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"获取所属机构失败");
						err_msg("[%s:%d] 获取所属机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}
		}
		else if(useragencylv==THREE_BRCLVL) //3级机构管理员
		{                                    
				if(brclvl==THREE_BRCLVL)                           //查询3级机构
				{                                                             
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno=\'%s\' " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno); 
				}
				else if(brclvl==FOUR_BRCLVL)                            //查询4级机构
				{                                                       
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno3=\'%s\' and brclvl=4 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}
				else if(brclvl==FIVE_BRCLVL)                            //查询5级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno3=\'%s\' and brclvl=5 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}
				else if(brclvl==SIX_BRCLVL)                             //查询6级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno3=\'%s\' and brclvl=6 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"查询所属机构失败");
						err_msg("[%s:%d] 查询所属机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"获取所属机构失败");
						err_msg("[%s:%d] 获取所属机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}
		}
		else if(useragencylv==FOUR_BRCLVL) //4级机构管理员
		{                                    
				if(brclvl==FOUR_BRCLVL)                            //查询4级机构
				{                                                       
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno=\'%s\' " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}
				else if(brclvl==FIVE_BRCLVL)                            //查询5级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno4=\'%s\' and brclvl=5 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}
				else if(brclvl==SIX_BRCLVL)                             //查询6级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno4=\'%s\' and brclvl=6 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"查询所属机构失败");
						err_msg("[%s:%d] 查询所属机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"获取所属机构失败");
						err_msg("[%s:%d] 获取所属机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}
		}
		else if(useragencylv==FIVE_BRCLVL) //5级机构管理员
		{                                    
				if(brclvl==FIVE_BRCLVL)                            //查询5级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno=\'%s\' " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}
				else if(brclvl==SIX_BRCLVL)                             //查询6级机构
				{                                                      
						snprintf(sql,sizeof(sql),"select a.agencyno value,a.aname name from adsdb5.t_adsm_agency a where a.agencyno5=\'%s\' and brclvl=6 " \
										"and (select count(*) FROM adsdb5.t_adsm_users WHERE agencyno=a.agencyno)=0",useragencyno);
				}

				if(adssql_query(sql,strlen(sql))==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"查询所属机构失败");
						err_msg("[%s:%d] 查询所属机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}

				strcpy(tmpbuf,"/outbuf/root/record");
				i=adssql_fetch_resultxml_mul(tmpbuf);

				if(i==-1)
				{
						strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO);
						strcpy(g_hostio.pub_errmsg,"获取所属机构失败");
						err_msg("[%s:%d] 获取所属机构失败 brclvl=[%d]",__FILE__,__LINE__,brclvl);
						return(-1);
				}
		}
		else 
		{                                    
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCYNO_PRE);
				strcpy(g_hostio.pub_errmsg,"查询机构级别大于6,失败");
				err_msg("[%s:%d] 查询机构失败  brclvl=[%d]",__FILE__,__LINE__,brclvl);
				return(-1);
		}

		return 0;
}

