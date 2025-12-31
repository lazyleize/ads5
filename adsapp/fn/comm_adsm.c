#include "ads_head.h"
#include "fn_adsm.h"
#include "fn_all.h"
#include "err_adsm.h"
#include "comm_adsm.h"

/*
#include "fn_tps.h"
#include "fn_credit.h"
#include "err_credit.h"
*/

/*-----------------------------------------------------------------------
 *   Function Name: query_flag_count
 *            Desc: 查询起始笔数、结束笔数
 *            Date: 2013-09-30
 *-----------------------------------------------------------------------*/
short query_flag_count(int *pageno_in,int *pagecount_in,int *totalcount_in,int *startcount_out,int *endcount_out)
{
     char tmpbuf[32];
     int  totalcount;      //总笔数
     int  totalpage;       //总页数
     int  pageno;          //查询页数
     int  pagecount;       //显示笔数
     int  startcount;      //起始笔数
     int  endcount;        //结束笔数
     int  old_count = 0;

     totalcount=*totalcount_in;  //总笔数
     pageno=*pageno_in;          //页数
     pagecount=*pagecount_in;    //显示笔数

     //获取总页数
     if(totalcount==0)
     {
          totalpage=1;
     }
     else if(totalcount%pagecount==0)
     {
          totalpage=totalcount/pagecount;
     }
     else
     {
          totalpage=totalcount/pagecount+1;
     }
     
     sprintf(tmpbuf,"%d",pageno);
     
     //判断页数是否小于1或大于最后一页
     if(strlen(tmpbuf)==0||pageno<1)
     {
          pageno=1;
     }
     else if(pageno>totalpage)
     {
          pageno=totalpage;
     }
     
     //起始笔数和结束笔数
     old_count=pagecount*(pageno-1);
     startcount=old_count;
     endcount=(old_count+pagecount);
     
     *startcount_out=startcount;     //起始笔数
     *endcount_out=endcount;         //结束笔数
     
     return 0;
}
     
/*-----------------------------------------------------------------------
 * Function Name: add_sys_log_mana
 *          Desc: 添加系统日志
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-07
 *-----------------------------------------------------------------------*/
short add_sys_log_mana()
{
	 struct ST_ADSM_FLOGS st_adsm_flogs;
     memset(&st_adsm_flogs,0,sizeof(st_adsm_flogs));

     adsxml_GetElement(g_xmlhandle,"/inbuf/root/username",st_adsm_flogs.l_man,sizeof(st_adsm_flogs.l_man));
     ads_get_date_time("%y%m%d %h:%n:%s",st_adsm_flogs.l_time);
     adsxml_GetElement(g_xmlhandle,"/inbuf/root/l_ip",st_adsm_flogs.l_ip,sizeof(st_adsm_flogs.l_ip));
     adsxml_GetElement(g_xmlhandle,"/inbuf/root/l_opsys",st_adsm_flogs.l_opsys,sizeof(st_adsm_flogs.l_opsys));
     adsxml_GetElement(g_xmlhandle,"/inbuf/root/l_opsys_name",st_adsm_flogs.l_opsys_name,sizeof(st_adsm_flogs.l_opsys_name));
     adsxml_GetElement(g_xmlhandle,"/inbuf/root/l_browser",st_adsm_flogs.l_browser,sizeof(st_adsm_flogs.l_browser));
     adsxml_GetElement(g_xmlhandle,"/inbuf/root/l_model",st_adsm_flogs.l_model,sizeof(st_adsm_flogs.l_model));

     snprintf(sql,sizeof(sql),"insert into adsdb5.t_adsm_flogs set l_time=\'%s\',l_ip=\'%s\',l_opsys=\'%s\',l_opsys_name=\'%s\',"
                              "l_browser=\'%s\',l_model=\'%s\',l_man=\'%s\'",
                              st_adsm_flogs.l_time,st_adsm_flogs.l_ip,st_adsm_flogs.l_opsys,st_adsm_flogs.l_opsys_name,
                              st_adsm_flogs.l_browser,st_adsm_flogs.l_model,st_adsm_flogs.l_man);

     if(adssql_query(sql,strlen(sql))==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_INSERT_FLOGS_INFO);
          strcpy(g_hostio.pub_errmsg,"插入系统信息失败");
          err_msg("[%s:%d] 插入系统信息失败 l_time=[%s] l_ip=[%s] l_opsys=[%s] l_opsys_name=[%s] l_browser=[%s] l_model=[%s] ",
                  __FILE__,__LINE__,st_adsm_flogs.l_time,st_adsm_flogs.l_ip,st_adsm_flogs.l_opsys,st_adsm_flogs.l_opsys_name,
                  st_adsm_flogs.l_browser,st_adsm_flogs.l_model);
          return(-1);
     }

     return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: check_agency_info
 *          Desc: 检查机构是否已存在
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-18
 *-----------------------------------------------------------------------*/
short check_agency_info(char *in_agencyno,int *out_totalcount)
{
     char tmpbuf[64];
     int  i = 0;
     int  totalcount = 0;
     char agencyno[32+1];

     memcpy(agencyno,in_agencyno,sizeof(agencyno));

     if(strlen(agencyno) == 0)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_AGENCY_NO);
          strcpy(g_hostio.pub_errmsg,"机构编号为空");
          err_msg("[%s:%d] 机构编号为空  agencyno=[%s]",__FILE__,__LINE__,agencyno);
          return (-1);
     }

     snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_agency where agencyno=\'%s\'",agencyno);

     if(adssql_query(sql,strlen(sql))==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"查询机构信息笔数失败");
          err_msg("[%s:%d] 查询机构信息笔数失败 agencyno=[%s]",__FILE__,__LINE__,agencyno);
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
          strcpy(g_hostio.pub_errmsg,"检查机构是否存在失败");
          err_msg("[%s:%d] 检查机构是否存在失败 agencyno=[%s]",__FILE__,__LINE__,agencyno);
          return (-1);
     }

     *out_totalcount=totalcount;

     return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: check_user_info
 *          Desc: 检查用户是否已存在
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-09
 *-----------------------------------------------------------------------*/
short check_user_info(char *u_ename_in,int *out_totalcount)
{
     char tmpbuf[64];
     char sql[1024];
     int  i = 0;
     int  totalcount = 0;
     char u_ename[32+1];

     memcpy(u_ename,u_ename_in,sizeof(u_ename));

     if(strlen(u_ename) == 0)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_ENAME);
          strcpy(g_hostio.pub_errmsg,"用户登陆名为空");
          err_msg("[%s:%d] 用户登陆名为空 u_ename=[%s]",__FILE__,__LINE__,u_ename);
          return (-1);
     }

     snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users where u_ename=\'%s\'",u_ename);

     if(adssql_query(sql,strlen(sql))==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"查询总笔数失败");
          err_msg("[%s:%d] 查询总笔数失败 u_ename=[%s]",__FILE__,__LINE__,u_ename);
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
          strcpy(g_hostio.pub_errmsg,"检查用户是否存在失败");
          err_msg("[%s:%d] 检查用户是否存在失败 u_ename=[%s]",__FILE__,__LINE__,u_ename);
          return (-1);
     }

     *out_totalcount=totalcount;

     return 0;
}
/*-----------------------------------------------------------------------
 * Function Name: check_user_pwd_info
 *          Desc: 检查旧密码是否正确
 *          Auth: ZhengYaoWen
 *          Date: 2013-10-23
 *-----------------------------------------------------------------------*/
short check_user_pwd_info(char *u_ename_in,char *old_password_in,int *totalcount_out)
{
     char tmpbuf[64];
     char sql[1024];
     int  i = 0;
     int  totalcount = 0;
     char u_ename[32+1];
     char old_password[100+1];

     memcpy(u_ename,u_ename_in,sizeof(u_ename));
     memcpy(old_password,old_password_in,sizeof(old_password));

     if(strlen(old_password) == 0)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_USER_PASSWORD);
          strcpy(g_hostio.pub_errmsg,"用户旧密码为空");
          err_msg("[%s:%d] 用户旧密码为空  old_password=[%s]",__FILE__,__LINE__,old_password);
          return (-1);
     }

     if(strlen(u_ename) == 0)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_ENAME);
          strcpy(g_hostio.pub_errmsg,"用户登陆名为空");
          err_msg("[%s:%d] 用户登陆名为空 u_ename=[%s]",__FILE__,__LINE__,u_ename);
          return (-1);
     }

     snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_adsm_users where u_password=\'%s\' and u_ename=\'%s\'",old_password,u_ename);

     if(adssql_query(sql,strlen(sql))==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"查询总笔数失败");
          err_msg("[%s:%d] 查询总笔数失败 old_password=[%s] u_ename=[%s]",__FILE__,__LINE__,old_password,u_ename);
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
          strcpy(g_hostio.pub_errmsg,"检查旧密码是否失败");
          err_msg("[%s:%d] 检查旧密码是否失败 old_password=[%s] u_ename=[%s]",__FILE__,__LINE__,old_password,u_ename);
     }

     *totalcount_out=totalcount;

     return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_commagencycheck
 *          Desc: 判断机构操作权限
 *          Desc: 登录机构，登录机构等级，待操作机构
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-01
 *-----------------------------------------------------------------------*/
short adsm_commagencycheck(char *username,char *useragencyno,int useragencylv,\
                           char *check_agencyno,int *out_agencylv)
{
     char tmpbuf[64];
	 struct ST_ADSM_AGENCY st_adsm_agency;
     memset(&st_adsm_agency,0,sizeof(st_adsm_agency));

     snprintf(sql,sizeof(sql),"select agencyno1,agencyno2,agencyno3,agencyno4,agencyno5,agencyno6,brclvl from adsdb5.t_adsm_agency "\
                              "where agencyno=\'%s\'",check_agencyno);

     if(adssql_query(sql,strlen(sql))==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
          strcpy(g_hostio.pub_errmsg,"查询机构资料失败");
          err_msg("[%s:%d] 查询机构资料失败 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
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
     st_adsm_agency.brclvl=atoi(sql);

     if(i==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_AGENCY_INFO);
          strcpy(g_hostio.pub_errmsg,"获取机构权限信息失败");
          err_msg("[%s:%d] 获取机构权限信息失败 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
          return (-1);
     }

     /* 超级用户有权限修改 */
     if(strcmp(username,SUPER_USER)==0)
     {
          ;
     }
     else if(st_adsm_agency.brclvl == useragencylv) /* 同级机构，只能删除本机构 */
     {
          if(strcmp(useragencyno,check_agencyno) != 0)
          {
               strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
               strcpy(g_hostio.pub_errmsg,"没权限操作其它同级机构");
               err_msg("[%s:%d] 没权限操作其它同级机构 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
               return(-1);
          }
     }
     else if(st_adsm_agency.brclvl < useragencylv) /* 下级机构不能删除上级 */
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
          strcpy(g_hostio.pub_errmsg,"没权限操作上级机构");
          err_msg("[%s:%d] 没权限操作上级机构 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
          return(-1);
     }
     else  /*上级机构修改下级机构权限判断 */
     {
          if(useragencylv == FIRST_BRCLVL)
          {
               if(strcmp(useragencyno,st_adsm_agency.agencyno1) !=0)
               {
                    strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
                    strcpy(g_hostio.pub_errmsg,"没有权限操作其它机构的下级");
                    err_msg("[%s:%d] 没有权限操作其它机构的下级  agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
                    return(-1);
               }
          }
          else if(useragencylv == SECOND_BRCLVL)
          {
               if(strcmp(useragencyno,st_adsm_agency.agencyno2) !=0)
               {
                    strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
                    strcpy(g_hostio.pub_errmsg,"没有权限操作其它机构的下级");
                    err_msg("[%s:%d] 没有权限操作其它机构的下级 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
                    return(-1);
               }
          }
          else if(useragencylv == THREE_BRCLVL)
          {
               if(strcmp(useragencyno,st_adsm_agency.agencyno3) !=0)
               {
                    strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
                    strcpy(g_hostio.pub_errmsg,"没有权限操作其它机构的下级");
                    err_msg("[%s:%d] 没有权限操作其它机构的下级 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
                    return(-1);
               }
          }
          else if(useragencylv == FOUR_BRCLVL)
          {
               if(strcmp(useragencyno,st_adsm_agency.agencyno4) !=0)
               {
                    strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
                    strcpy(g_hostio.pub_errmsg,"没有权限操作其它机构的下级");
                    err_msg("[%s:%d] 没有权限操作其它机构的下级 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
                    return(-1);
               }
          }
          else if(useragencylv == FIVE_BRCLVL)
          {
               if(strcmp(useragencyno,st_adsm_agency.agencyno5) !=0)
               {
                    strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
                    strcpy(g_hostio.pub_errmsg,"没有权限操作其它机构的下级");
                    err_msg("[%s:%d] 没有权限操作其它机构的下级 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
                    return(-1);
               }
          }
          else if(useragencylv == SIX_BRCLVL)
          {
               if(strcmp(useragencyno,st_adsm_agency.agencyno5) !=0)
               {
                    strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
                    strcpy(g_hostio.pub_errmsg,"没有权限操作其它机构的下级");
                    err_msg("[%s:%d] 没有权限操作其它机构的下级 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
                    return(-1);
               }
          }
     }
   
    *out_agencylv=st_adsm_agency.brclvl;
   
    return(0);
}

/*-----------------------------------------------------------------------
 * Function Name: adsm_commusercheck
 *          Desc: 判断用户操作权限
 *          Desc: 登录机构，登录机构等级，待操作机构
 *          Auth: ZhengYaoWen
 *          Date: 2013-11-01
 *-----------------------------------------------------------------------*/
short adsm_commusercheck(char *username,char *useragencyno,int useragencylv,\
                           char *check_name,char *check_agencyno,int check_agencylv)
{
     char tmpbuf[64];
     struct ST_ADSM_AGENCY st_adsm_agency;
	 memset(&st_adsm_agency,0,sizeof(st_adsm_agency));
 
     /* 权限判断 */
     if(strcmp(username,SUPER_USER)==0) /* 超级用户有权限修改 */
     {
          ;
     }
     else if(useragencylv == check_agencylv)  /* 同级机构，只能删除自己 */
     {
          if(strcmp(username,check_name) != 0)
          {
               strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
               strcpy(g_hostio.pub_errmsg,"没权限操作其它同级用户");
               err_msg("[%s:%d] 没权限操作其它同级用户 agencyno=[%s] ",__FILE__,__LINE__,useragencyno);
               return(-1);
          }
     }
     else if(useragencylv > check_agencylv) /* 下级机构用户不能删除上级 */
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
          strcpy(g_hostio.pub_errmsg,"没权限操作上级机构用户");
          err_msg("[%s:%d] 没权限操作上级机构用户 agencyno=[%s] ",__FILE__,__LINE__,useragencyno);
          return(-1);
     }
     else  /*上级机构修改下级机构权限判断 */
     {
          strcpy(st_adsm_agency.agencyno,check_agencyno);
            
          snprintf(sql,sizeof(sql),"select agencyno1,agencyno2,agencyno3,agencyno4,agencyno5,agencyno6,brclvl from adsdb5.t_adsm_agency "\
                                   "where agencyno=\'%s\' ",check_agencyno);
 
          if(adssql_query(sql,strlen(sql))==-1)
          {
               strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
               strcpy(g_hostio.pub_errmsg,"查询机构资料失败");
               err_msg("[%s:%d] 查询机构资料失败 agencyno=[%s] ",__FILE__,__LINE__,check_agencyno);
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
          st_adsm_agency.brclvl=atoi(sql);
 
          if(i==-1)
          {
               strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
               strcpy(g_hostio.pub_errmsg,"获取机构权限信息失败");
               err_msg("[%s:%d] 获取机构权限信息失败 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
               return (-1);
          }
 
          if(useragencylv == FIRST_BRCLVL)
          {
               if(strcmp(useragencyno,st_adsm_agency.agencyno1) !=0)
               {
                    strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
                    strcpy(g_hostio.pub_errmsg,"没有权限操作其它机构的下级");
                    err_msg("[%s:%d] 没有权限操作其它机构的下级 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
                    return(-1);
               }
          }
          else if(useragencylv == SECOND_BRCLVL)
          {
               if(strcmp(useragencyno,st_adsm_agency.agencyno2) !=0)
               {
                    strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
                    strcpy(g_hostio.pub_errmsg,"没有权限操作其它机构的下级");
                    err_msg("[%s:%d] 没有权限操作其它机构的下级 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
                    return(-1);
               }
          }
          else if(useragencylv == THREE_BRCLVL)
          {
               if(strcmp(useragencyno,st_adsm_agency.agencyno3) !=0)
               {
                    strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
                    strcpy(g_hostio.pub_errmsg,"没有权限操作其它机构的下级");
                    err_msg("[%s:%d] 没有权限操作其它机构的下级 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
                    return(-1);
               }
          }
          else if(useragencylv == FOUR_BRCLVL)
          {
               if(strcmp(useragencyno,st_adsm_agency.agencyno4) !=0)
               {
                    strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
                    strcpy(g_hostio.pub_errmsg,"没有权限操作其它机构的下级");
                    err_msg("[%s:%d] 没有权限操作其它机构的下级 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
                    return(-1);
               }
          }
          else if(useragencylv == FIVE_BRCLVL)
          {
               if(strcmp(useragencyno,st_adsm_agency.agencyno5) !=0)
               {
                    strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
                    strcpy(g_hostio.pub_errmsg,"没有权限操作其它机构的下级");
                    err_msg("[%s:%d] 没有权限操作其它机构的下级 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
                    return(-1);
               }
          }
          else if(useragencylv == SIX_BRCLVL)
          {
               if(strcmp(useragencyno,st_adsm_agency.agencyno5) !=0)
               {
                    strcpy(g_hostio.pub_errcode,ERR_ADSM_NO_PERMISSION);
                    strcpy(g_hostio.pub_errmsg,"没有权限操作其它机构的下级");
                    err_msg("[%s:%d] 没有权限操作其它机构的下级 agencyno=[%s]",__FILE__,__LINE__,check_agencyno);
                    return(-1);
               }
         }
     }
     return(0);
}

/*-----------------------------------------------------------------------
 * Function Name: check_loan_bankrate_info
 *          Desc: 检查银行分配记录是否存在
 *          Auth: WuZhiHao
 *          Date: 2013-12-25
 *-----------------------------------------------------------------------*/
short check_loan_bankrate_info(char *bank_id,int *out_totalcount)
{
     char tmpbuf[64];
     char sql[1024];
     int  i = 0;
     int  totalcount = 0;

     snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_loan_bankrate where Fbank_id=\'%s\'",bank_id);

     if(adssql_query(sql,strlen(sql))==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"查询银行分配总笔数失败");
          err_msg("[%s:%d] 查询银行分配总笔数失败 bank_id=[%s]",__FILE__,__LINE__,bank_id);
          return (-1);
     }

     strcpy(tmpbuf,"/ret/root");
     i=adssql_fetch_resultxml(tmpbuf);
     strcat(tmpbuf,"/totalcount");
     adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
     totalcount=atoi(sql);

     if(i==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"检查银行分配记录失败");
          err_msg("[%s:%d] 检查银行分配记录失败 bank_id=[%s]",__FILE__,__LINE__,bank_id);
          return (-1);
     }

     *out_totalcount=totalcount;

     return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: check_loan_elemscore_info
 *          Desc: 检查要素评分记录是否存在
 *          Auth: WuZhiHao
 *          Date: 2013-12-26
 *-----------------------------------------------------------------------*/
short check_loan_elemscore_info(char *elem_id,int elem_value_start,int *out_totalcount)
{
     char tmpbuf[64];
     char sql[1024];
     int  i = 0;
     int  totalcount = 0;

     snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_loan_elemscore where Felem_id=\'%s\' and Felem_value_start=%d",elem_id,elem_value_start);

     if(adssql_query(sql,strlen(sql))==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"查询要素评分总笔数失败");
          err_msg("[%s:%d] 查询要素评分总笔数失败 elem_id=[%s]",__FILE__,__LINE__,elem_id);
          return (-1);
     }

     strcpy(tmpbuf,"/ret/root");
     i=adssql_fetch_resultxml(tmpbuf);
     strcat(tmpbuf,"/totalcount");
     adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
     totalcount=atoi(sql);

     if(i==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"检查要素评分记录失败");
          err_msg("[%s:%d] 检查要素评分记录失败 elem_id=[%s]",__FILE__,__LINE__,elem_id);
          return (-1);
     }

     *out_totalcount=totalcount;

     return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: check_loan_clientoperate_score_info
 *          Desc: 检查客户经营得分记录是否存在
 *          Auth: WuZhiHao
 *          Date: 2013-12-27
 *-----------------------------------------------------------------------*/
short check_loan_clientoperate_score_info(char *mersys,char* merno,int *out_totalcount)
{
     char tmpbuf[64];
     char sql[1024];
     int  i = 0;
     int  totalcount = 0;

     snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_loan_clientoperate_score where Fstdmersys=\'%s\' and Fstdmerno=\'%s\'",mersys,merno);

     if(adssql_query(sql,strlen(sql))==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"查询客户经营得分总笔数失败");
          err_msg("[%s:%d] 查询客户经营得分总笔数失败 mersys=[%s] merno=[%s]",
						__FILE__,__LINE__,mersys,merno);
          return (-1);
     }

     strcpy(tmpbuf,"/ret/root");
     i=adssql_fetch_resultxml(tmpbuf);
     strcat(tmpbuf,"/totalcount");
     adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
     totalcount=atoi(sql);

     if(i==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"检查客户经营得分信息失败");
          err_msg("[%s:%d] 检查客户经营得分信息失败 mersys=[%s] merno=[%s]",
					__FILE__,__LINE__,mersys,merno);
          return (-1);
     }

     *out_totalcount=totalcount;

     return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: check_loan_clientscore_info
 *          Desc: 检查客户得分记录是否存在
 *          Auth: WuZhiHao
 *          Date: 2013-12-27
 *-----------------------------------------------------------------------*/
short check_loan_clientscore_info(char *mersys,char* merno,int *out_totalcount)
{
     char tmpbuf[64];
     char sql[1024];
     int  i = 0;
     int  totalcount = 0;

     snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_loan_clientscore where Fmersys=\'%s\' and Fmerno=\'%s\'",mersys,merno);

     if(adssql_query(sql,strlen(sql))==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"查询客户得分总笔数失败");
          err_msg("[%s:%d] 查询客户得分总笔数失败 mersys=[%s] merno=[%s]",
						__FILE__,__LINE__,mersys,merno);
          return (-1);
     }

     strcpy(tmpbuf,"/ret/root");
     i=adssql_fetch_resultxml(tmpbuf);
     strcat(tmpbuf,"/totalcount");
     adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
     totalcount=atoi(sql);

     if(i==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"检查客户得分信息失败");
          err_msg("[%s:%d] 检查客户得分信息失败 mersys=[%s] merno=[%s]",
					__FILE__,__LINE__,mersys,merno);
          return (-1);
     }

     *out_totalcount=totalcount;

     return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: check_monitor_info
 *          Desc: 检查监控信息是否已经存在
 *          Auth: WuZhiHao
 *          Date: 2014-01-08
 *-----------------------------------------------------------------------*/
short check_monitor_info(char *mersys,char* merno,int *out_totalcount)
{
     char tmpbuf[64];
     char sql[1024];
     int  i = 0;
     int  totalcount = 0;

     snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_loan_monitor_info " \
								"where Fstdmersys=\'%s\' and Fstdmerno=\'%s\'",mersys,merno);

     if(adssql_query(sql,strlen(sql))==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"查询监控信息总笔数失败");
          err_msg("[%s:%d] 查询监控信息总笔数失败 stdmersys=[%s] stdmerno=[%s]",
						__FILE__,__LINE__,mersys,merno);
          return (-1);
     }

     strcpy(tmpbuf,"/ret/root");
     i=adssql_fetch_resultxml(tmpbuf);
     strcat(tmpbuf,"/totalcount");
     adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
     totalcount=atoi(sql);

     if(i==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"检查监控信息失败");
          err_msg("[%s:%d] 检查监控信息失败 stdmersys=[%s] stdmerno=[%s]",
					__FILE__,__LINE__,mersys,merno);
          return (-1);
     }

     *out_totalcount=totalcount;

     return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: checkMersysAndMerno 
 *          Desc: 检查商户平台和商户ID是否为空
 *          Auth: ZhengYaoWen
 *          @param stdmersys : 商户平台
 *          @param stdmerno  : 商户ID
 *          Date: 2014-01-09
 *-----------------------------------------------------------------------*/
short checkMersysAndMerno(char *stdmersys,char *stdmerno)
{
    if(strlen(stdmersys)==0&&strlen(stdmerno)==0)
    {
         return 1;
    }else{
         return 0;
    }
}
/*-----------------------------------------------------------------------
 * Function Name: check_copr_info
 *          Desc: 检查账号对应信息是否已存在
 *          Auth: WuZhiHao
 *          Date: 2014-01-21
 *-----------------------------------------------------------------------*/
/*
short check_copr_info(char *uin,int *out_totalcount)
{
     char tmpbuf[64];
     char sql[1024];
     int  i;
     int  totalcount;

     snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_copr_info " \
								"where Fuin=\'%s\' ",uin);

     if(adssql_query(sql,strlen(sql))==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"查询帐号对应信息总笔数失败");
          err_msg("[%s:%d] 查询帐号对应信息总笔数失败 uin=[%s]",
						__FILE__,__LINE__,uin);
          return (-1);
     }

     strcpy(tmpbuf,"/ret/root");
     i=adssql_fetch_resultxml(tmpbuf);
     strcat(tmpbuf,"/totalcount");
     adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
     totalcount=atoi(sql);

     if(i==-1)
     {
          strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
          strcpy(g_hostio.pub_errmsg,"查询帐号对应信息总笔数失败");
          err_msg("[%s:%d] 查询帐号对应信息总笔数失败 uin=[%s]",
					__FILE__,__LINE__,uin);
          return (-1);
     }

     *out_totalcount=totalcount;
     return 0;
}*/
/*-----------------------------------------------------------------------
 * Function Name: check_client_family
 *          Desc: 检查客户的家庭信息是否已经存在
 *          Auth: WuZhiHao
 *          Date: 2014-01-20
 *-----------------------------------------------------------------------*/
/*
short check_client_family(char *cid,int *out_totalcount)
{
		char tmpbuf[64];
		char sql[1024];
		int  i = 0;
		int  totalcount = 0;

		snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_client_family " \
						"where Fcid=\'%s\' ",cid);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"查询客户的家庭信息总笔数失败");
				err_msg("[%s:%d] 查询客户的家庭信息总笔数失败 cid=[%s]",
								__FILE__,__LINE__,cid);
				return (-1);
		}

		strcpy(tmpbuf,"/ret/root");
		i=adssql_fetch_resultxml(tmpbuf);
		strcat(tmpbuf,"/totalcount");
		adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
		totalcount=atoi(sql);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"查询客户的家庭信息总笔数失败");
				err_msg("[%s:%d] 查询客户的家庭信息总笔数失败 cid=[%s]",
								__FILE__,__LINE__,cid);
				return (-1);
		}
		*out_totalcount = totalcount;
		return (0);	
}*/
/*-----------------------------------------------------------------------
 * Function Name: check_loan_contract
 *          Desc: 检查合同信息是否已经存在
 *          Auth: WuZhiHao
 *          Date: 2014-01-22
 *-----------------------------------------------------------------------*/
/*
short check_loan_contract(char *contract_no,int *out_totalcount)
{
		char tmpbuf[64];
		char sql[1024];
		int  i = 0;
		int  totalcount = 0;

		snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_loan_contract " \
						"where Fcontract_no=\'%s\' ",contract_no);

		if(adssql_query(sql,strlen(sql))==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"查询客户的合同信息总笔数失败");
				err_msg("[%s:%d] 查询客户的合同信息总笔数失败 contract_no=[%s]",
								__FILE__,__LINE__,contract_no);
				return (-1);
		}

		strcpy(tmpbuf,"/ret/root");
		i=adssql_fetch_resultxml(tmpbuf);
		strcat(tmpbuf,"/totalcount");
		adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
		totalcount=atoi(sql);

		if(i==-1)
		{
				strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
				strcpy(g_hostio.pub_errmsg,"查询客户的合同信息总笔数失败");
				err_msg("[%s:%d] 查询客户的合同信息总笔数失败 contract_no=[%s]",
								__FILE__,__LINE__,contract_no);
				return (-1);
		}
		*out_totalcount = totalcount;
		return (0);
}*/
/*-----------------------------------------------------------------------
 * Function Name: check_loan_product
 *          Desc: 检查贷款产品信息是否已存在
 *          Auth: WuZhiHao
 *          Date: 2014-01-22
 *-----------------------------------------------------------------------*/
/*
short check_loan_product(char *product_id,int *out_totalcount)
{
		char tmpbuf[64];
		char sql[1024];
		int  i;
		int  totalcount = 0;
		
		if (strlen(product_id) != 0)
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_loan_product " \
								"where Fproduct_id=\'%s\' ",product_id);
		}
		else
		{
				snprintf(sql,sizeof(sql),"select count(*) totalcount from adsdb5.t_loan_product");
		}

        if(adssql_query(sql,strlen(sql))==-1)
        {
                strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
                strcpy(g_hostio.pub_errmsg,"查询贷款产品信息总笔数失败");
                err_msg("[%s:%d] 查询贷款产品信息总笔数失败 product_id=[%s]",
                                __FILE__,__LINE__,product_id);
                return (-1);
        }

        strcpy(tmpbuf,"/ret/root");
        i=adssql_fetch_resultxml(tmpbuf);
        strcat(tmpbuf,"/totalcount");
        adsxml_GetElement(g_xmlhandle,tmpbuf,sql,sizeof(sql));
        totalcount=atoi(sql);
		
		if(i==-1)
        {
                strcpy(g_hostio.pub_errcode,ERR_ADSM_QUERY_TOTALCOUNT);
                strcpy(g_hostio.pub_errmsg,"查询贷款产品信息总笔数失败");
                err_msg("[%s:%d] 查询贷款产品信息总笔数失败 product_id=[%s]",
                                __FILE__,__LINE__,product_id);
                return (-1);
        }
		*out_totalcount = totalcount;
		return 0;
}*/

