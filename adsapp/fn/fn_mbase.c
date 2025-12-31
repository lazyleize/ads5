#include "ads_head.h"
#include "fn_gypay.h"
#include "fn_mbase.h"
#include "fn_all.h"
#include "err_gypay.h"
#include "comm_adsm.h"
#include "fn_auth.h"
#include "err_auth.h"
#include "comm_gypay.h"

/*-----------------------------------------------------------------------
 * Function Name: gypay_session_set
 *      Desc: 第228号-将gypay项目常用数据刷入内存中
 *      Auth: JiaYeHui
 *      Date: 2016-12-22
 *-----------------------------------------------------------------------*/
short gypay_session_set()
{
    char tmpbuf[128];
    int  number;
    int  iret;
    
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    
    adsxml_GetElement(g_xmlhandle,"/inbuf/root/number",tmpbuf,sizeof(tmpbuf));
    number = atoi(tmpbuf);
    
    if(number==1)
    {
    
        err_msg("[%s:%d] 1 处理t_gypay_uid_account账号对应表", __FILE__,__LINE__);
        iret=gypay_session_set_t1();
        if(iret < 0)
        {
            err_msg("[%s:%d] 1 处理t_gypay_uid_account账号对应表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }
        err_msg("[%s:%d] 将t_gypay_uid_account内容刷入内存处理完毕", __FILE__,__LINE__);
    }
    else if(number==2)
    {
        err_msg("[%s:%d] 2 处理t_gypay_app_info系统秘钥表", __FILE__,__LINE__);
        iret=gypay_session_set_t2();
        if(iret < 0)
        {
            err_msg("[%s:%d] 2 处理t_gypay_app_info系统秘钥表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }
        err_msg("[%s:%d] 将t_gypay_app_info内容刷入内存处理完毕", __FILE__,__LINE__);
    }
    else if(number==3)
    {
        err_msg("[%s:%d] 3 处理t_gypay_cmer_channel商户通道分配表", __FILE__,__LINE__);
        iret=gypay_session_set_t3();
        if(iret < 0)
        {
            err_msg("[%s:%d] 3 处理t_gypay_cmer_channel商户通道分配表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }
        err_msg("[%s:%d] 将t_gypay_cmer_channel内容刷入内存处理完毕", __FILE__,__LINE__);
    } 
    else if(number==4)
    {
        err_msg("[%s:%d] 4 处理t_gypay_pay_mode商户支付方式表", __FILE__,__LINE__);
        iret=gypay_session_set_t4();
        if(iret < 0)
        {
            err_msg("[%s:%d] 4 处理t_gypay_pay_mode商户支付方式表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }
        err_msg("[%s:%d] 将t_gypay_pay_mode内容刷入内存处理完毕", __FILE__,__LINE__);
    }
    else if(number==5)
    {
        err_msg("[%s:%d] 5 处理t_gypay_cmer_info商户基本信息表", __FILE__,__LINE__);
        iret=gypay_session_set_t5();
        if(iret < 0)
        {
            err_msg("[%s:%d] 5 处理t_gypay_cmer_info商户基本信息表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }
        err_msg("[%s:%d] 将t_gypay_cmer_info内容刷入内存处理完毕", __FILE__,__LINE__);
    }
    else if(number==6)
    {
        err_msg("[%s:%d] 6 处理t_gypay_cmer_group商户分组表", __FILE__,__LINE__);
        iret=gypay_session_set_t6();
        if(iret < 0)
        {
            err_msg("[%s:%d] 6 处理t_gypay_cmer_group商户分组表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }
        err_msg("[%s:%d] 将t_gypay_cmer_group内容刷入内存处理完毕", __FILE__,__LINE__);
    }
    else if(number==7)
    {
        err_msg("[%s:%d] 7 处理t_gypay_pay_channel通道信息表", __FILE__,__LINE__);
        iret=gypay_session_set_t7();
        if(iret < 0)
        {
            err_msg("[%s:%d] 7 处理t_gypay_pay_channel通道信息表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }
        err_msg("[%s:%d] 将t_gypay_pay_channel内容刷入内存处理完毕", __FILE__,__LINE__);
    }
    else if(number==99)
    {
        err_msg("[%s:%d] 1 处理t_gypay_uid_account账号对应表", __FILE__,__LINE__);
        iret=gypay_session_set_t1();
        if(iret < 0)
        {
            err_msg("[%s:%d] 1 处理t_gypay_uid_account账号对应表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }
        
        err_msg("[%s:%d] 2 处理t_gypay_app_info系统秘钥表", __FILE__,__LINE__);
        iret=gypay_session_set_t2();
        if(iret < 0)
        {
            err_msg("[%s:%d] 2 处理t_gypay_app_info系统秘钥表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }

        err_msg("[%s:%d] 3 处理t_gypay_cmer_channel商户通道分配表", __FILE__,__LINE__);
        iret=gypay_session_set_t3();
        if(iret < 0)
        {
            err_msg("[%s:%d] 3 处理t_gypay_cmer_channel商户通道分配表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }

        err_msg("[%s:%d] 4 处理t_gypay_pay_mode商户支付方式表", __FILE__,__LINE__);
        iret=gypay_session_set_t4();
        if(iret < 0)
        {
            err_msg("[%s:%d] 4 处理t_gypay_pay_mode商户支付方式表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }

        err_msg("[%s:%d] 5 处理t_gypay_cmer_info商户基本信息表", __FILE__,__LINE__);
        iret=gypay_session_set_t5();
        if(iret < 0)
        {
            err_msg("[%s:%d] 5 处理t_gypay_cmer_info商户基本信息表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }

        err_msg("[%s:%d] 6 处理t_gypay_cmer_group商户分组表", __FILE__,__LINE__);
        iret=gypay_session_set_t6();
        if(iret < 0)
        {
            err_msg("[%s:%d] 6 处理t_gypay_cmer_group商户分组表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }

        err_msg("[%s:%d] 7 处理t_gypay_pay_channel通道信息表", __FILE__,__LINE__);
        iret=gypay_session_set_t7();
        if(iret < 0)
        {
            err_msg("[%s:%d] 7 处理t_gypay_pay_channel通道信息表失败--[%d]", __FILE__,__LINE__,iret);
            return iret;
        }

        err_msg("[%s:%d] 将所有表格内容刷入内存处理完毕", __FILE__,__LINE__);
        
    }
    
    return 0;
    //exit(0);
}

/*-----------------------------------------------------------------------
 * Function Name: gypay_session_set_t1
 *      Desc: 给gypay_session_set函数调用，
 *            将t_gypay_uid_account数据刷入内存
 *      Auth: JiaYeHui
 *      Date: 2016-12-22
 *-----------------------------------------------------------------------*/
int gypay_session_set_t1()
{
    int iRet;
    int offset;
    int limit;
    int total_num;

    char tmpbuf[1024];
    char xml_path[128];
    char sbuff[10240];
    int  ibuff;
    char key[60];
    int  ilen;
    int  index;

    //获取待处理总笔数
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fuid) AS Ftotal_mbase_num  FROM adsdb5.t_gypay_uid_account");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取账户对应表总数失败");
        err_msg("[%s:%d] 获取账户对应表总数失败", __FILE__,__LINE__);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T1");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取账户对应表总数失败");
        err_msg("[%s:%d] 获取账户对应表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else if (iRet == 0) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取账户对应表总数失败");
        err_msg("[%s:%d] 获取账户对应表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else 
    {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T1/total_mbase_num",tmpbuf,sizeof(tmpbuf));
        total_num = atoi(tmpbuf);
    }

    offset=0;
    limit=20;
    if(limit > total_num)
        limit=total_num;

    //将汇总统计的数据内存释放
    iRet=adsxml_DelElement( g_xmlhandle, "/ret/root/T1");
    if(iRet != 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
        err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
        return (-1);
    }

    while( limit > 0 ) 
    {
        //处理账号对应表记录
        snprintf(sql,sizeof(sql),"SELECT Fuid,Fpc_id,Fuid_pcid,Faccount,Flimit_credit_pay,Fstate,Fdesc,"
                "Freg_time,Fcreate_time,Fmodify_time "
                "FROM adsdb5.t_gypay_uid_account "
                "ORDER BY Fuid_pcid ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询t_gypay_uid_account账号对应表失败");
            err_msg("[%s:%d] 查询t_gypay_uid_account账号对应表失败", __FILE__,__LINE__);
            return (-1);
        }

        strcpy(tmpbuf,"/ret/root/T1");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取t_gypay_uid_account账号对应表信息失败");
            err_msg("[%s:%d] 获取t_gypay_uid_account账号对应表信息失败", __FILE__,__LINE__);
            return (-1);
        } else if (iRet == 0) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"t_gypay_uid_account账号对应表信息为空");
            err_msg("[%s:%d] t_gypay_uid_account账号对应表信息为空", __FILE__,__LINE__);
            return (-1);
        }

        for(index = 1; index <= limit; index++)
        {
            memset(tmpbuf,0,sizeof(tmpbuf));
            memset(xml_path,0,sizeof(xml_path));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/uid", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/uid",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/pc_id", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/pc_id",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/uid_pcid", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/uid_pcid",tmpbuf);

            //uid_pcid 作为key处理
            ilen=strlen(tmpbuf);
            if(ilen > 40)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"uid_pcid作为主键超过key的长度");
                err_msg("[%s:%d] uid_pcid作为主键超过key的长度 ilen=[%d]",__FILE__,__LINE__,ilen);
                return (-1);
            }
            memset(key,0x00,sizeof(key));
            snprintf(key, sizeof(key), "t_gypay_uid_account_%s", tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/account", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/account",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/limit_credit_pay", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/limit_credit_pay",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/state", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/state",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/desc", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/desc",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/reg_time", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/reg_time",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/create_time", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/create_time",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/modify_time", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/modify_time",tmpbuf);
            ibuff=adsxml_ExportXMLString_Encode_Nhead(g_xmlhandle,sbuff,sizeof(sbuff),"/mbase/root",1,"GB2312");
            if(ibuff == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"账号对应表t_gypay_uid_account导出XML数据失败");
                err_msg("[%s:%d] 账号对应表t_gypay_uid_account导出XML数据失败",__FILE__,__LINE__);
                return (-1);
            }

            //将for循环内处理的数据内存释放
            iRet=adsxml_DelElement( g_xmlhandle, "/mbase/root");
            if(iRet != 0)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
                err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
                return (-1);
            }
            //将数据写入内存 返回0成功
            iRet=adsmbase_set(key, sbuff, ibuff,g_ads_mem_ip,g_ads_mem_port);
            if(iRet == 0)
            {
                err_msg("[%s:%d] adsxml_DelElement写入内存: index=[%d]key=[%s]value=[%s]",__FILE__,__LINE__,index,key,sbuff);
            }
            else
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsmbase_set导入数据失败");
                err_msg("[%s:%d] adsmbase_set导入数据失败",__FILE__,__LINE__);
                return (-1);
            }

            #if 0
            
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- begin
            if(index==3)
            {
                memset(sbuff,0x00,sizeof(sbuff));
                //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
                ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
                if(ibuff <= 0)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
                    err_msg("[%s:%d] adsmbase_get获取数据失败",__FILE__,__LINE__);
                    return (-1);
                }

                //将数据导入xml
                if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase","GB2312") == -1)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
                    err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
                    return (-1);
                }
                snprintf(xml_path, sizeof(xml_path), "/ret/mbase/root/uid_pcid");
                adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
                err_msg("[%s:%d] adsxml_GetElement获取导入数据: index=[%d]key=[%s]value=[%s]",__FILE__,__LINE__,index,key,tmpbuf);
            }
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- end

            #endif
        }

        //将while循环内处理的数据内存释放
        iRet=adsxml_DelElement( g_xmlhandle, "/ret/root/T1");
        if(iRet != 0)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
            err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
            return (-1);
        }

        //设置while循环条件
        offset = offset + limit;
        total_num = total_num - limit;
        if(limit > total_num)
            limit=total_num;
    }
    return 0;
}



/*-----------------------------------------------------------------------
 * Function Name: gypay_session_set_t2
 *      Desc: 给gypay_session_set函数调用，
 *            将t_gypay_app_info数据刷入内存
 *      Auth: JiaYeHui
 *      Date: 2016-12-22
 *-----------------------------------------------------------------------*/
int gypay_session_set_t2()
{
    int iRet;
    int offset;
    int limit;
    int total_num;

    char tmpbuf[1024];
    char xml_path[128];
    char sbuff[10240];
    int  ibuff;
    char key[60];
    int  ilen;
    int  index;

    //获取待处理总笔数
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fsyscode) AS Ftotal_mbase_num  FROM adsdb5.t_gypay_app_info");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取系统密钥表总数失败");
        err_msg("[%s:%d] 获取系统密钥表总数失败", __FILE__,__LINE__);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T2");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取系统密钥表总数失败");
        err_msg("[%s:%d] 获取系统密钥表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else if (iRet == 0) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取系统密钥表总数失败");
        err_msg("[%s:%d] 获取系统密钥表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else 
    {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T2/total_mbase_num",tmpbuf,sizeof(tmpbuf));
        total_num = atoi(tmpbuf);
    }

    offset=0;
    limit=20;
    if(limit > total_num)
        limit=total_num;

    //将汇总统计的数据内存释放
    iRet=adsxml_DelElement( g_xmlhandle, "/ret/root/T2");
    if(iRet != 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
        err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
        return (-1);
    }

    while( limit > 0 ) 
    {
        //处理账号对应表记录
        snprintf(sql,sizeof(sql),"SELECT Fsyscode,Fuid,Fsys_desc,Fkey_app,Fkey_java,Fkey1,"
                "Fkey2,Fkey3,Fkey4,Fnotify_url,Fopay_notify_url,Fstate,Fopay_state,Fconn_mode "
                "FROM adsdb5.t_gypay_app_info "
                "ORDER BY Fsyscode ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询t_gypay_app_info系统密钥表失败");
            err_msg("[%s:%d] 查询t_gypay_app_info系统密钥表失败", __FILE__,__LINE__);
            return (-1);
        }

        strcpy(tmpbuf,"/ret/root/T1");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取t_gypay_app_info系统密钥表信息失败");
            err_msg("[%s:%d] 获取t_gypay_app_info系统密钥表信息失败", __FILE__,__LINE__);
            return (-1);
        } else if (iRet == 0) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"t_gypay_app_info系统密钥表信息为空");
            err_msg("[%s:%d] t_gypay_app_info系统密钥表信息为空", __FILE__,__LINE__);
            return (-1);
        }

        for(index = 1; index <= limit; index++)
        {
            memset(tmpbuf,0,sizeof(tmpbuf));
            memset(xml_path,0,sizeof(xml_path));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/syscode", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/syscode",tmpbuf);

            //syscode 作为key处理
            ilen=strlen(tmpbuf);
            if(ilen > 40)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"syscode作为主键超过key的长度");
                err_msg("[%s:%d] syscode作为主键超过key的长度 ilen=[%d]",__FILE__,__LINE__,ilen);
                return (-1);
            }
            memset(key,0x00,sizeof(key));
            snprintf(key, sizeof(key), "t_gypay_app_info_%s", tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/uid", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/uid",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/sys_desc", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/sys_desc",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/key_app", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/key_app",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/key_java", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/key_java",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/key1", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/key1",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/key2", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/key2",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/key3", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/key3",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/key4", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/key4",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/notify_url", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/notify_url",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/opay_notify_url", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/opay_notify_url",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/state", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/state",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/opay_state", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/opay_state",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/conn_mode", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/conn_mode",tmpbuf);

            ibuff=adsxml_ExportXMLString_Encode_Nhead(g_xmlhandle,sbuff,sizeof(sbuff),"/mbase/root",1,"GB2312");
            if(ibuff == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"系统密钥表t_gypay_app_info导出XML数据失败");
                err_msg("[%s:%d] 系统密钥表t_gypay_app_info导出XML数据失败",__FILE__,__LINE__);
                return (-1);
            }

            //将for循环内处理的数据内存释放
            iRet=adsxml_DelElement( g_xmlhandle, "/mbase/root");
            if(iRet != 0)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
                err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
                return (-1);
            }
            //将数据写入内存 返回0成功
            iRet=adsmbase_set(key, sbuff, ibuff,g_ads_mem_ip,g_ads_mem_port);
            if(iRet == 0)
            {
                err_msg("[%s:%d] adsmbase_set写入内存: index=[%d]key=[%s]value=[%s]",__FILE__,__LINE__,index,key,sbuff);
            }
            else
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsmbase_set导入数据失败");
                err_msg("[%s:%d] adsmbase_set导入数据失败",__FILE__,__LINE__);
                return (-1);
            }


            #if 0
            
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- begin
            if(index==3)
            {
                memset(sbuff,0x00,sizeof(sbuff));
                //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
                ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
                if(ibuff <= 0)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
                    err_msg("[%s:%d] adsmbase_get获取数据失败",__FILE__,__LINE__);
                    return (-1);
                }

                //将数据导入xml
                if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase","GB2312") == -1)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
                    err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
                    return (-1);
                }
                snprintf(xml_path, sizeof(xml_path), "/ret/mbase/root/syscode");
                adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
                err_msg("[%s:%d] adsxml_GetElement获取导入数据: index=[%d]key=[%s]value=[%s]",__FILE__,__LINE__,index,key,tmpbuf);
            }
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- end

            #endif
            
        }

        //将while循环内处理的数据内存释放
        iRet=adsxml_DelElement( g_xmlhandle, "/ret/root/T1");
        if(iRet != 0)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
            err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
            return (-1);
        }

        //设置while循环条件
        offset = offset + limit;
        total_num = total_num - limit;
        if(limit > total_num)
            limit=total_num;
    }
    return 0;
}



/*-----------------------------------------------------------------------
 * Function Name: gypay_session_set_t3
 *      Desc: 给gypay_session_set函数调用，
 *            将t_gypay_cmer_channel数据刷入内存
 *      Auth: JiaYeHui
 *      Date: 2016-12-22
 *-----------------------------------------------------------------------*/
int gypay_session_set_t3()
{
    int iRet;
    int offset;
    int limit;
    int total_num;

    char tmpbuf[1024];
    char xml_path[128];
    char sbuff[10240];
    char uni_no[14+1];
    int  prior = 0;
    int  ibuff;
    char key[60];
    int  ilen;
    int  index;
    
    //获取待处理总笔数
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fno) AS Ftotal_mbase_num  FROM adsdb5.t_gypay_cmer_channel");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户通道分配表总数失败");
        err_msg("[%s:%d] 获取商户通道分配表总数失败", __FILE__,__LINE__);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T3");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户通道分配表总数失败");
        err_msg("[%s:%d] 获取商户通道分配表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else if (iRet == 0) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户通道分配表总数失败");
        err_msg("[%s:%d] 获取商户通道分配表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else 
    {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T3/total_mbase_num",tmpbuf,sizeof(tmpbuf));
        total_num = atoi(tmpbuf);
    }

    offset=0;
    limit=20;
    if(limit > total_num)
        limit=total_num;

    //将汇总统计的数据内存释放
    iRet=adsxml_DelElement( g_xmlhandle, "/ret/root/T3");
    if(iRet != 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
        err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
        return (-1);
    }

    while( limit > 0 ) 
    {
        //处理账号对应表记录
        snprintf(sql,sizeof(sql),"SELECT Fno,Funi_no,Fsys_uid,Fpay_mode,Faging,Fprior,"
                "Fchannel,Fchannel_name,Fstate,Ffail_conn,Ffail_num,Ffail_time,Fcreate_time,Fmodify_time "
                "FROM adsdb5.t_gypay_cmer_channel "
                "ORDER BY Fno ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询t_gypay_cmer_channel商户通道分配表失败");
            err_msg("[%s:%d] 查询t_gypay_cmer_channel商户通道分配表失败", __FILE__,__LINE__);
            return (-1);
        }

        strcpy(tmpbuf,"/ret/root/T1");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询t_gypay_cmer_channel商户通道分配表失败");
            err_msg("[%s:%d] 查询t_gypay_cmer_channel商户通道分配表失败", __FILE__,__LINE__);
            return (-1);
        } else if (iRet == 0) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询t_gypay_cmer_channel商户通道分配表失败");
            err_msg("[%s:%d] 查询t_gypay_cmer_channel商户通道分配表失败", __FILE__,__LINE__);
            return (-1);
        }

        for(index = 1; index <= limit; index++)
        {
            memset(tmpbuf,0,sizeof(tmpbuf));
            memset(xml_path,0,sizeof(xml_path));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/no", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/no",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/uni_no", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/uni_no",tmpbuf);

            memset(uni_no,0,sizeof(uni_no));
            snprintf(uni_no, sizeof(uni_no), "%s", tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/sys_uid", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/sys_uid",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/pay_mode", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/pay_mode",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/aging", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/aging",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/prior", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/prior",tmpbuf);
            prior = atoi(tmpbuf);

            memset(tmpbuf,0x00,sizeof(tmpbuf));
            snprintf(tmpbuf, sizeof(tmpbuf), "%s%02d", uni_no,prior);

            // uni_no+prior作为key处理
            ilen=strlen(tmpbuf);
            if(ilen > 40)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"uni_no+prior作为主键超过key的长度");
                err_msg("[%s:%d] uni_no+prio作为主键超过key的长度 ilen=[%d]",__FILE__,__LINE__,ilen);
                return (-1);
            }
            memset(key,0x00,sizeof(key));
            snprintf(key, sizeof(key), "t_gypay_cmer_channel_%s", tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/channel", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/channel",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/channel_name", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/channel_name",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/state", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/state",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/fail_conn", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/fail_conn",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/fail_num", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/fail_num",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/fail_time", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/fail_time",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/create_time", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/create_time",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/modify_time", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/modify_time",tmpbuf);

            ibuff=adsxml_ExportXMLString_Encode_Nhead(g_xmlhandle,sbuff,sizeof(sbuff),"/mbase/root",1,"GB2312");
            if(ibuff == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"商户通道分配表t_gypay_cmer_channel导出XML数据失败");
                err_msg("[%s:%d] 商户通道分配表t_gypay_cmer_channel导出XML数据失败",__FILE__,__LINE__);
                return (-1);
            }


            //将for循环内处理的数据内存释放
            iRet=adsxml_DelElement( g_xmlhandle, "/mbase/root");
            if(iRet != 0)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
                err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
                return (-1);
            }
       
            //将数据写入内存 返回0成功
            iRet=adsmbase_set(key, sbuff, ibuff,g_ads_mem_ip,g_ads_mem_port);
            if(iRet == 0)
            {
                err_msg("[%s:%d] adsmbase_set写入内存: index=[%d]key=[%s]value=[%s]",__FILE__,__LINE__,index,key,sbuff);
            }
            else
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsmbase_set导入数据失败");
                err_msg("[%s:%d] adsxml_DelElement导入数据失败",__FILE__,__LINE__);
                return (-1);
            }

            #if 0
            
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- begin
            if(index==3)
            {
                memset(sbuff,0x00,sizeof(sbuff));
                //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
                ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
                if(ibuff <= 0)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
                    err_msg("[%s:%d] adsmbase_get获取数据失败",__FILE__,__LINE__);
                    return (-1);
                }

                //将数据导入xml
                if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase","GB2312") == -1)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
                    err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
                    return (-1);
                }
                snprintf(xml_path, sizeof(xml_path), "/ret/mbase/root/channel");
                adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
                err_msg("[%s:%d] adsxml_GetElement导入数据: index=[%d]key=[%s]value=[%s]",__FILE__,__LINE__,index,key,tmpbuf);
            }
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- end

            #endif

        }

        //将while循环内处理的数据内存释放
        iRet=adsxml_DelElement( g_xmlhandle, "/ret/root/T1");
        if(iRet != 0)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
            err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
            return (-1);
        }

        //设置while循环条件
        offset = offset + limit;
        total_num = total_num - limit;
        if(limit > total_num)
            limit=total_num;
    }
    return 0;
}




/*-----------------------------------------------------------------------
 * Function Name: gypay_session_set_t4
 *      Desc: 给gypay_session_set函数调用，
 *            将t_gypay_pay_mode数据刷入内存
 *      Auth: JiaYeHui
 *      Date: 2016-12-22
 *-----------------------------------------------------------------------*/
int gypay_session_set_t4()
{
    int iRet;
    int offset;
    int limit;
    int total_num;

    char tmpbuf[1024];
    char xml_path[128];
    char sbuff[10240];
    int  ibuff;
    char key[60];
    char uid[10+1];
    int  pm_id = 0;
    int  aging = 0;
    int  ilen;
    int  index;

    //获取待处理总笔数
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fuid) AS Ftotal_mbase_num  FROM adsdb5.t_gypay_pay_mode");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户支付方式表总数失败");
        err_msg("[%s:%d] 获取商户支付方式表总数失败", __FILE__,__LINE__);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T4");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户支付方式表总数失败");
        err_msg("[%s:%d] 获取商户支付方式表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else if (iRet == 0) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户支付方式表总数失败");
        err_msg("[%s:%d] 获取商户支付方式表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else 
    {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T4/total_mbase_num",tmpbuf,sizeof(tmpbuf));
        total_num = atoi(tmpbuf);
    }

    offset=0;
    limit=20;
    if(limit > total_num)
        limit=total_num;

    //将汇总统计的数据内存释放
    iRet=adsxml_DelElement( g_xmlhandle, "/ret/root/T4");
    if(iRet != 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
        err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
        return (-1);
    }

    while( limit > 0 ) 
    {
        //处理账号对应表记录
        snprintf(sql,sizeof(sql),"SELECT Fpm_no,Fuid,Fpm_id,Faging,Frate,Frate_1,Frate_2,"
                "Frate_3,Frate_4,Frate_5,Frate_6,Fvalid,Fcreate_time,Fmodify_time "
                "FROM adsdb5.t_gypay_pay_mode "
                "ORDER BY Fuid ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询t_gypay_pay_mode商户支付方式表失败");
            err_msg("[%s:%d] 查询t_gypay_pay_mode商户支付方式表失败", __FILE__,__LINE__);
            return (-1);
        }

        strcpy(tmpbuf,"/ret/root/T1");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询t_gypay_pay_mode商户支付方式表失败");
            err_msg("[%s:%d] 查询t_gypay_pay_mode商户支付方式表失败", __FILE__,__LINE__);
            return (-1);
        } else if (iRet == 0) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询t_gypay_pay_mode商户支付方式表失败");
            err_msg("[%s:%d] 查询t_gypay_pay_mode商户支付方式表失败", __FILE__,__LINE__);
            return (-1);
        }

        for(index = 1; index <= limit; index++)
        {
            memset(tmpbuf,0,sizeof(tmpbuf));
            memset(xml_path,0,sizeof(xml_path));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/pm_no", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/pm_no",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/uid", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/uid",tmpbuf);

            memset(uid,0x00,sizeof(uid));
            snprintf(uid, sizeof(uid), "%s", tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/pm_id", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/pm_id",tmpbuf);

            pm_id = atoi(tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/aging", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/aging",tmpbuf);

            aging = atoi(tmpbuf);
            
            memset(tmpbuf,0x00,sizeof(tmpbuf));
            snprintf(tmpbuf, sizeof(tmpbuf), "%s%02d%02d", uid,pm_id,aging);

            //syscode 作为key处理
            ilen=strlen(tmpbuf);
            if(ilen > 40)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"uid+pm_id+aging作为主键超过key的长度");
                err_msg("[%s:%d] uid+pm_id+aging作为主键超过key的长度 ilen=[%d]",
                    __FILE__,__LINE__,ilen);
                return (-1);
            }
            memset(key,0x00,sizeof(key));
            snprintf(key, sizeof(key), "t_gypay_pay_mode_%s", tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/rate",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate_1", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/rate_1",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate_2", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/rate_2",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate_3", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/rate_3",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate_4", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/rate_4",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate_5", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/rate_5",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/rate_6", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/rate_6",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/valid", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/valid",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/create_time", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/create_time",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/modify_time", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/modify_time",tmpbuf);

            ibuff=adsxml_ExportXMLString_Encode_Nhead(g_xmlhandle,sbuff,sizeof(sbuff),"/mbase/root",1,"GB2312");
            if(ibuff == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"商户支付方式表t_gypay_pay_mode导出XML数据失败");
                err_msg("[%s:%d] 商户支付方式表t_gypay_pay_mode导出XML数据失败",__FILE__,__LINE__);
                return (-1);
            }

            //将for循环内处理的数据内存释放
            iRet=adsxml_DelElement( g_xmlhandle, "/mbase/root");
            if(iRet != 0)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
                err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
                return (-1);
            }
            //将数据写入内存 返回0成功
            iRet=adsmbase_set(key, sbuff, ibuff,g_ads_mem_ip,g_ads_mem_port);
            if(iRet == 0)
            {
                err_msg("[%s:%d] adsmbase_set写入内存: index=[%d]key=[%s]value=[%s]",__FILE__,__LINE__,index,key,sbuff);
            }
            else
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsmbase_set导入数据失败");
                err_msg("[%s:%d] adsmbase_set导入数据失败",__FILE__,__LINE__);
                return (-1);
            }

            #if 0
            
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- begin
            if(index==3)
            {
                memset(sbuff,0x00,sizeof(sbuff));
                //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
                ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
                if(ibuff <= 0)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
                    err_msg("[%s:%d] adsmbase_get获取数据失败",__FILE__,__LINE__);
                    return (-1);
                }

                //将数据导入xml
                if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase","GB2312") == -1)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
                    err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
                    return (-1);
                }
                snprintf(xml_path, sizeof(xml_path), "/ret/mbase/root/uid");
                adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
                err_msg("[%s:%d] adsxml_GetElement获取导入数据: index=[%d]key=[%s]value=[%s]",__FILE__,__LINE__,index,key,tmpbuf);
            }
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- end

        #endif 

        }

        //将while循环内处理的数据内存释放
        iRet=adsxml_DelElement( g_xmlhandle, "/ret/root/T1");
        if(iRet != 0)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
            err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
            return (-1);
        }

        //设置while循环条件
        offset = offset + limit;
        total_num = total_num - limit;
        if(limit > total_num)
            limit=total_num;
    }
    return 0;
}




/*-----------------------------------------------------------------------
 * Function Name: gypay_session_set_t5
 *      Desc: 给gypay_session_set函数调用，
 *            将t_gypay_cmer_info数据刷入内存
 *      Auth: JiaYeHui
 *      Date: 2016-12-22
 *-----------------------------------------------------------------------*/
int gypay_session_set_t5()
{
    int iRet;
    int offset;
    int limit;
    int total_num;

    char tmpbuf[1024];
    char xml_path[128];
    char sbuff[10240];
    int  ibuff;
    char key[60];
    char uid[10+1];
    int  pm_id = 0;
    int  aging = 0;
    int  ilen;
    int  index;

    //获取待处理总笔数
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fuid) AS Ftotal_mbase_num  FROM adsdb5.t_gypay_cmer_info");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户基本信息表总数失败");
        err_msg("[%s:%d] 获取商户基本信息表总数失败", __FILE__,__LINE__);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T5");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户基本信息表总数失败");
        err_msg("[%s:%d] 获取商户基本信息表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else if (iRet == 0) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取商户基本信息表总数失败");
        err_msg("[%s:%d] 获取商户基本信息表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else 
    {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T5/total_mbase_num",tmpbuf,sizeof(tmpbuf));
        total_num = atoi(tmpbuf);
    }

    offset=0;
    limit=20;
    if(limit > total_num)
        limit=total_num;

    //将汇总统计的数据内存释放
    iRet=adsxml_DelElement( g_xmlhandle, "/ret/root/T5");
    if(iRet != 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
        err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
        return (-1);
    }

    while( limit > 0 ) 
    {
        //处理账号对应表记录
        snprintf(sql,sizeof(sql),"SELECT Fuid,Freg_type,Fsyscode,Fsys_uid,Fshort_name,"
                "Fcmer_type,Fcmer_level,Fname,Fcontact_phone,Fupper_uid,Fupper_short_name,Fuid_1,Fshort_name_1,"
                "Fuid_2,Fshort_name_2,Fuid_3,Fshort_name_3,Fuid_4,Fshort_name_4,"
                "Fuid_5,Fshort_name_5,Fuid_6,Fshort_name_6,Fqrcode_total_num,"
                "Fqrcode_left_num,Fqrcode_reg_num,Fqrcode_make_num,Fqrcode_id,"
                "Fqrcode_pay_url,Ffee_type,Fclean_mode,Fstate,Fpay_policy,Fslave_cmer_num "
                "FROM adsdb5.t_gypay_cmer_info "
                "ORDER BY Fuid ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询t_gypay_cmer_info商户基本信息表失败");
            err_msg("[%s:%d] 查询t_gypay_cmer_info商户基本信息表失败", __FILE__,__LINE__);
            return (-1);
        }

        strcpy(tmpbuf,"/ret/root/T1");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询t_gypay_cmer_info商户基本信息表失败");
            err_msg("[%s:%d] 查询t_gypay_cmer_info商户基本信息表失败", __FILE__,__LINE__);
            return (-1);
        } else if (iRet == 0) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询t_gypay_cmer_info商户基本信息表失败");
            err_msg("[%s:%d] 查询t_gypay_cmer_info商户基本信息表失败", __FILE__,__LINE__);
            return (-1);
        }

        for(index = 1; index <= limit; index++)
        {
            memset(tmpbuf,0,sizeof(tmpbuf));
            memset(xml_path,0,sizeof(xml_path));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/uid", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/uid",tmpbuf);

            //syscode 作为key处理
            ilen=strlen(tmpbuf);
            if(ilen > 40)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"uid作为主键超过key的长度");
                err_msg("[%s:%d] uid作为主键超过key的长度 ilen=[%d]",
                    __FILE__,__LINE__,ilen);
                return (-1);
            }
            memset(key,0x00,sizeof(key));
            snprintf(key, sizeof(key), "t_gypay_cmer_info_%s", tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/reg_type", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/reg_type",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/syscode", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/syscode",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/sys_uid", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/sys_uid",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/short_name", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/short_name",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/cmer_type", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/cmer_type",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/cmer_level", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/cmer_level",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/name", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/name",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/contact_phone", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/contact_phone",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/upper_uid", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/upper_uid",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/upper_short_name", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/upper_short_name",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/uid_1", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/uid_1",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/short_name_1", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/short_name_1",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/uid_2", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/uid_2",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/short_name_2", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/short_name_2",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/uid_3", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/uid_3",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/short_name_3", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/short_name_3",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/uid_4", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/uid_4",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/short_name_4", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/short_name_4",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/uid_5", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/uid_5",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/short_name_5", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/short_name_5",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/uid_6", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/uid_6",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/short_name_6", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/short_name_6",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/qrcode_total_num", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/qrcode_total_num",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/qrcode_left_num", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/qrcode_left_num",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/qrcode_reg_num", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/qrcode_reg_num",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/qrcode_make_num", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/qrcode_make_num",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/qrcode_id", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/qrcode_id",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/qrcode_pay_url", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/qrcode_pay_url",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/fee_type", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/fee_type",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/clean_mode", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/clean_mode",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/state", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/state",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/pay_policy", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/pay_policy",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/slave_cmer_num", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/slave_cmer_num",tmpbuf);

            ibuff=adsxml_ExportXMLString_Encode_Nhead(g_xmlhandle,sbuff,sizeof(sbuff),"/mbase/root",1,"GB2312");
            if(ibuff == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"商户基本信息表t_gypay_cmer_info导出XML数据失败");
                err_msg("[%s:%d] 商户基本信息表t_gypay_cmer_info导出XML数据失败",__FILE__,__LINE__);
                return (-1);
            }

            //将for循环内处理的数据内存释放
            iRet=adsxml_DelElement( g_xmlhandle, "/mbase/root");
            if(iRet != 0)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
                err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
                return (-1);
            }
            //将数据写入内存 返回0成功
            iRet=adsmbase_set(key, sbuff, ibuff,g_ads_mem_ip,g_ads_mem_port);
            if(iRet == 0)
            {
                err_msg("[%s:%d] adsmbase_set写入内存: index=[%d]key=[%s]value=[%s]",__FILE__,__LINE__,index,key,sbuff);
            }
            else
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsmbase_set导入数据失败");
                err_msg("[%s:%d] adsmbase_set导入数据失败",__FILE__,__LINE__);
                return (-1);
            }

            #if 0
            
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- begin
            if(index==3)
            {
                memset(sbuff,0x00,sizeof(sbuff));
                //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
                ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
                if(ibuff <= 0)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
                    err_msg("[%s:%d] adsmbase_get获取数据失败",__FILE__,__LINE__);
                    return (-1);
                }
                adsxml_DelElement( g_xmlhandle, "/ret/mbase");

                //将数据导入xml
                if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase","GB2312") == -1)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
                    err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
                    return (-1);
                }
                snprintf(xml_path, sizeof(xml_path), "/ret/mbase/root/short_name");
                adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
                err_msg("[%s:%d] adsxml_GetElement导入数据: index=[%d]key=[%s]value=[%s]",__FILE__,__LINE__,index,key,tmpbuf);
            }
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- end

            #endif 
             
        }

        //将while循环内处理的数据内存释放
        iRet=adsxml_DelElement( g_xmlhandle, "/ret/root/T1");
        if(iRet != 0)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
            err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
            return (-1);
        }

        //设置while循环条件
        offset = offset + limit;
        total_num = total_num - limit;
        if(limit > total_num)
            limit=total_num;
    }
    return 0;
}




/*-----------------------------------------------------------------------
 * Function Name: gypay_session_set_t6
 *      Desc: 给gypay_session_set函数调用，
 *            将t_gypay_cmer_group数据刷入内存
 *      Auth: JiaYeHui
 *      Date: 2016-12-22
 *-----------------------------------------------------------------------*/
int gypay_session_set_t6()
{
    int iRet;
    int offset;
    int limit;
    int total_num;

    char tmpbuf[4096];
    char xml_path[128];
    char sbuff[10240];
    int  ibuff;
    char key[60];
    int  ilen;
    int  index;
    char master_uid[10+1];

    //获取待处理总笔数
    snprintf(sql,sizeof(sql),"SELECT COUNT(DISTINCT(Fmaster_uid)) AS Ftotal_mbase_num  FROM adsdb5.t_gypay_cmer_group");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取账户对应表总数失败");
        err_msg("[%s:%d] 获取账户对应表总数失败", __FILE__,__LINE__);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T6");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取账户对应表总数失败");
        err_msg("[%s:%d] 获取账户对应表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else if (iRet == 0) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_NO_TRANS_RECORD);
        strcpy(g_hostio.pub_errmsg,"获取账户对应表总数失败");
        err_msg("[%s:%d] 获取账户对应表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else 
    {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T6/total_mbase_num",tmpbuf,sizeof(tmpbuf));
        total_num = atoi(tmpbuf);
    }

    offset=0;
    limit=20;
    if(limit > total_num)
        limit=total_num;

    //将汇总统计的数据内存释放
    iRet=adsxml_DelElement( g_xmlhandle, "/ret/root/T6");
    if(iRet != 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
        err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
        return (-1);
    }

    while( limit > 0 ) 
    {
        snprintf(sql,sizeof(sql),"SELECT DISTINCT Fmaster_uid "
                "FROM adsdb5.t_gypay_cmer_group "
                "ORDER BY Fmaster_uid ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询t_gypay_uid_account账号对应表失败");
            err_msg("[%s:%d] 查询t_gypay_uid_account账号对应表失败", __FILE__,__LINE__);
            return (-1);
        }

        strcpy(tmpbuf,"/ret/root/T1");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取t_gypay_cmer_group商户分组表信息失败");
            err_msg("[%s:%d] 获取t_gypay_cmer_group商户分组表信息失败", __FILE__,__LINE__);
            return (-1);
        } else if (iRet == 0) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"t_gypay_cmer_group商户分组表信息为空");
            err_msg("[%s:%d] t_gypay_cmer_group商户分组表信息为空", __FILE__,__LINE__);
            return (-1);
        }
        for(index = 1; index <= limit; index++)
        {
            memset(tmpbuf,0,sizeof(tmpbuf));
            memset(xml_path,0,sizeof(xml_path));
            memset(master_uid,0,sizeof(master_uid));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/master_uid", index);
            adsxml_GetElement(g_xmlhandle, xml_path, master_uid, sizeof(master_uid));

            //处理账号对应表记录
            snprintf(sql,sizeof(sql),"SELECT Fmaster_uid,Fslave_uid,Fstate "
                    "FROM adsdb5.t_gypay_cmer_group "
                    "WHERE Fmaster_uid = \'%s\' "
                    "ORDER BY Fslave_uid ASC ",master_uid);
            iRet = adssql_query(sql,strlen(sql));
            if(iRet == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"查询t_gypay_uid_account账号对应表失败");
                err_msg("[%s:%d] 查询t_gypay_uid_account账号对应表失败", __FILE__,__LINE__);
                return (-1);
            }

            strcpy(tmpbuf,"/mbase/root/master");
            iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
            if (iRet == -1) 
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"获取t_gypay_cmer_group商户分组表信息失败");
                err_msg("[%s:%d] 获取t_gypay_cmer_group商户分组表信息失败", __FILE__,__LINE__);
                return (-1);
            } else if (iRet == 0) 
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"t_gypay_cmer_group商户分组表信息为空");
                err_msg("[%s:%d] t_gypay_cmer_group商户分组表信息为空", __FILE__,__LINE__);
                return (-1);
            }

            //master_uid 作为key处理
            ilen=strlen(master_uid);
            if(ilen > 40)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"master_uid作为主键超过key的长度");
                err_msg("[%s:%d] master_uid作为主键超过key的长度 ilen=[%d]",__FILE__,__LINE__,ilen);
                return (-1);
            }
            memset(key,0x00,sizeof(key));
            snprintf(key, sizeof(key), "t_gypay_cmer_group_%s", master_uid);

            ibuff=adsxml_ExportXMLString_Encode_Nhead(g_xmlhandle,sbuff,sizeof(sbuff),"/mbase/root",1,"GB2312");
            if(ibuff == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"账号对应表t_gypay_cmer_group导出XML数据失败");
                err_msg("[%s:%d] 账号对应表t_gypay_cmer_group导出XML数据失败",__FILE__,__LINE__);
                return (-1);
            }
            err_msg("[%s:%d] sbuff=[%s]",__FILE__,__LINE__,sbuff);

            //将for循环内处理的数据内存释放
            iRet=adsxml_DelElement( g_xmlhandle, "/mbase/root");
            if(iRet != 0)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
                err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
                return (-1);
            }
            //将数据写入内存 返回0成功
            iRet=adsmbase_set(key, sbuff, ibuff,g_ads_mem_ip,g_ads_mem_port);
            if(iRet == 0)
            {
                err_msg("[%s:%d] adsxml_DelElement写入内存: index=[%d]key=[%s]value=[%s]",
                        __FILE__,__LINE__,index,key,sbuff);
            }
            else
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsmbase_set导入数据失败");
                err_msg("[%s:%d] adsmbase_set导入数据失败",__FILE__,__LINE__);
                return (-1);
            }

            #if 0
            
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- begin
            if(index==1)
            {
                memset(sbuff,0x00,sizeof(sbuff));
                //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
                ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
                if(ibuff <= 0)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
                    err_msg("[%s:%d] adsmbase_get获取数据失败",__FILE__,__LINE__);
                    return (-1);
                }

                //将数据导入xml
                if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase","GB2312") == -1)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
                    err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
                    return (-1);
                }
                snprintf(xml_path, sizeof(xml_path), "/ret/mbase/root/master|2/slave_uid");
                adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
                err_msg("[%s:%d] adsxml_GetElement获取导入数据: index=[%d]key=[%s]value=[%s]",
                        __FILE__,__LINE__,index,key,tmpbuf);
            }
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- end

            #endif

        }

        //将while循环内处理的数据内存释放
        iRet=adsxml_DelElement( g_xmlhandle, "/ret/root/T1");
        if(iRet != 0)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
            err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
            return (-1);
        }

        //设置while循环条件
        offset = offset + limit;
        total_num = total_num - limit;
        if(limit > total_num)
            limit=total_num;
    }
    return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: gypay_session_set_t7
 *      Desc: 给gypay_session_set函数调用，
 *            将t_gypay_pay_channel数据刷入内存
 *      Auth: WuZhiHao
 *      Date: 2018-05-09
 *-----------------------------------------------------------------------*/
int gypay_session_set_t7()
{
    int iRet;
    int offset;
    int limit;
    int total_num;

    char tmpbuf[1024];
    char xml_path[128];
    char sbuff[10240];
    int  ibuff;
    char key[60];
    int  ilen;
    int  index;

    //获取待处理总笔数
    snprintf(sql,sizeof(sql),"SELECT COUNT(Fchannel) AS Ftotal_mbase_num  FROM adsdb5.t_gypay_pay_channel");
    iRet = adssql_query(sql,strlen(sql));
    if(iRet == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取通道信息表总数失败");
        err_msg("[%s:%d] 获取通道信息表总数失败", __FILE__,__LINE__);
        return (-1);
    }

    strcpy(tmpbuf,"/ret/root/T7");
    iRet = adssql_fetch_resultxml_delF(tmpbuf);
    if (iRet == -1) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取通道信息表总数失败");
        err_msg("[%s:%d] 获取通道信息表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else if (iRet == 0) 
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"获取通道信息表总数失败");
        err_msg("[%s:%d] 获取通道信息表总数失败", __FILE__,__LINE__);
        return (-1);
    } 
    else 
    {
        adsxml_GetElement(g_xmlhandle,"/ret/root/T7/total_mbase_num",tmpbuf,sizeof(tmpbuf));
        total_num = atoi(tmpbuf);
    }

    offset=0;
    limit=20;
    if(limit > total_num)
        limit=total_num;

    //将汇总统计的数据内存释放
    iRet=adsxml_DelElement( g_xmlhandle, "/ret/root/T7");
    if(iRet != 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
        err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
        return (-1);
    }

    while( limit > 0 ) 
    {
        //处理账号对应表记录
        snprintf(sql,sizeof(sql),"SELECT Fchannel,Fchannel_name,Fpm,Faging,Famount_min,Famount_max,"
                "Fstate,Fsyt_state,Felem_state,Fbank_state "
                "FROM adsdb5.t_gypay_pay_channel "
                "ORDER BY Fchannel ASC LIMIT %d,%d",offset,limit);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询t_gypay_pay_channel通道信息表失败");
            err_msg("[%s:%d] 查询t_gypay_pay_channel通道信息表失败", __FILE__,__LINE__);
            return (-1);
        }

        strcpy(tmpbuf,"/ret/root/T1");
        iRet = adssql_fetch_resultxml_mul_delF(tmpbuf);//批量获取
        if (iRet == -1) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"获取t_gypay_pay_channel通道信息表信息失败");
            err_msg("[%s:%d] 获取t_gypay_pay_channel通道信息表信息失败", __FILE__,__LINE__);
            return (-1);
        } else if (iRet == 0) 
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"t_gypay_pay_channel通道信息表信息为空");
            err_msg("[%s:%d] t_gypay_pay_channel通道信息表信息为空", __FILE__,__LINE__);
            return (-1);
        }

        for(index = 1; index <= limit; index++)
        {
            memset(tmpbuf,0,sizeof(tmpbuf));
            memset(xml_path,0,sizeof(xml_path));

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/channel", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/channel",tmpbuf);

            //channel 作为key处理
            ilen=strlen(tmpbuf);
            if(ilen > 40)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"channel作为主键超过key的长度");
                err_msg("[%s:%d] channel作为主键超过key的长度 ilen=[%d]",__FILE__,__LINE__,ilen);
                return (-1);
            }
            memset(key,0x00,sizeof(key));
            snprintf(key, sizeof(key), "t_gypay_pay_channel_%s", tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/channel_name", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/channel_name",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/pm", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/pm",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/aging", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/aging",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/amount_min", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/amount_min",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/amount_max", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/amount_max",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/state", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/state",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/syt_state", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/syt_state",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/elem_state", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/elem_state",tmpbuf);

            snprintf(xml_path, sizeof(xml_path), "/ret/root/T1|%d/bank_state", index);
            adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
            adsxml_SetElement(g_xmlhandle,"/mbase/root/bank_state",tmpbuf);

            ibuff=adsxml_ExportXMLString_Encode_Nhead(g_xmlhandle,sbuff,sizeof(sbuff),"/mbase/root",1,"GB2312");
            if(ibuff == -1)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"通道信息表t_gypay_pay_channel导出XML数据失败");
                err_msg("[%s:%d] 通道信息表t_gypay_pay_channel导出XML数据失败",__FILE__,__LINE__);
                return (-1);
            }

            //将for循环内处理的数据内存释放
            iRet=adsxml_DelElement(g_xmlhandle, "/mbase/root");
            if(iRet != 0)
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
                err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
                return (-1);
            }
            //将数据写入内存 返回0成功
            iRet=adsmbase_set(key, sbuff, ibuff,g_ads_mem_ip,g_ads_mem_port);
            if(iRet == 0)
            {
                err_msg("[%s:%d] adsmbase_set写入内存: index=[%d]key=[%s]value=[%s]",__FILE__,__LINE__,index,key,sbuff);
            }
            else
            {
                strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                strcpy(g_hostio.pub_errmsg,"adsmbase_set导入数据失败");
                err_msg("[%s:%d] adsmbase_set导入数据失败",__FILE__,__LINE__);
                return (-1);
            }


            #if 0
            
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- begin
            if(index==1)
            {
                memset(sbuff,0x00,sizeof(sbuff));
                //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
                ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
                if(ibuff <= 0)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
                    err_msg("[%s:%d] adsmbase_get获取数据失败",__FILE__,__LINE__);
                    return (-1);
                }

                //将数据导入xml
                if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase","GB2312") == -1)
                {
                    strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
                    strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
                    err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
                    return (-1);
                }
                snprintf(xml_path, sizeof(xml_path), "/ret/mbase/root/channel");
                adsxml_GetElement(g_xmlhandle, xml_path, tmpbuf, sizeof(tmpbuf));
                err_msg("[%s:%d] adsxml_GetElement获取导入数据: index=[%d]key=[%s]value=[%s]",__FILE__,__LINE__,index,key,tmpbuf);
            }
            //校验数据 测试通过后要屏蔽  --- 当程序获取数据时，参考这段程序 --- end

            #endif
            
        }

        //将while循环内处理的数据内存释放
        iRet=adsxml_DelElement(g_xmlhandle, "/ret/root/T1");
        if(iRet != 0)
        {
            strcpy(g_hostio.pub_errcode,ERR_AUTH_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"adsxml_DelElement删除节点出错");
            err_msg("[%s:%d] adsxml_DelElement删除节点出错",__FILE__,__LINE__);
            return (-1);
        }

        //设置while循环条件
        offset = offset + limit;
        total_num = total_num - limit;
        if(limit > total_num)
            limit=total_num;
    }
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: gypay_session_get_t1 
 *          Desc: 根据根据uid_pcid获取支付账号
 *                将t_gypay_uid_account数据从内存取出
 *          Auth: baomingke
 *          Date: 2016-12-26
 *-----------------------------------------------------------------------*/
int gypay_session_get_t1(char *uid_pcid)
{
    char tmpbuf[128];
    char sbuff[10240];
    int  ibuff;
    char key[60];
    char account[32];
    int iRet;
    //从session获取获取商户号与注册状态
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(account,0x00,sizeof(account));
    memset(sbuff,0x00,sizeof(sbuff));
    memset(key,0x00,sizeof(key));
    snprintf(key, sizeof(key), "t_gypay_uid_account_%s",uid_pcid);
    
    //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
    ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
    if(ibuff <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
        err_msg("[%s:%d] adsmbase_get获取数据失败 key=[%s]",__FILE__,__LINE__,key);
        return (-1);
    }

    //将数据导入xml
    if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase/T1","GB2312") == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
        err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
        return (-1);
    }

#if 0
    err_msg("[%s:%d] 从session中获取商户号与注册状态",__FILE__,__LINE__);
    adsxml_GetElement(g_xmlhandle, "/ret/mbase/T1/root/account", account, sizeof(account));
    err_msg("[%s:%d] hhhhhhhhhhhhhhhhhhhh: key=[%s]value=[%s]",__FILE__,__LINE__,key,account);

    if(strlen(account)==0)
    {   
        //若从session中取不到，则从数据库中获取
        err_msg("[%s:%d] 从数据库中获取商户号与注册状态",__FILE__,__LINE__);
     
        snprintf(sql,sizeof(sql),"SELECT Faccount,Fstate FROM adsdb5.t_gypay_uid_account \
                WHERE Fuid_pcid = \'%s\'",uid_pcid);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询商户号与注册状态失败");
            err_msg("[%s:%d] 查询商户号与注册状态失败 uid_pcid[%s]",
                    __FILE__,__LINE__,uid_pcid);
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/mbase/T1/root");
        iRet = adssql_fetch_resultxml_delF(tmpbuf);
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询商户号与注册状态失败");
            err_msg("[%s:%d] 查询商户号与注册状态失败  uid_pcid[%s]",
                    __FILE__,__LINE__,uid_pcid);
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_NO_TRANS_RECORD);
            strcpy(g_hostio.pub_errmsg,"商户号与注册状态不存在");
            err_msg("[%s:%d] 商户号与注册状态不存在  uid_pcid[%s]",
                    __FILE__,__LINE__,uid_pcid);
            return (-1);
        }
    }
#endif
    
    return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: gypay_session_get_t2
 *          Desc: 根据根据系统号获取notify_url
 *                将t_gypay_app_info数据从内存取出
 *          Auth: baomingke
 *          Date: 2016-12-26
 *-----------------------------------------------------------------------*/
int gypay_session_get_t2(char *syscode)
{   
    char tmpbuf[128];
    char sbuff[10240];
    int iRet;
    int  ibuff;
    char key[60];
    char notify_url[128];

    //从session获取通知地址
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(notify_url,0x00,sizeof(notify_url));
    memset(sbuff,0x00,sizeof(sbuff));
    memset(key,0x00,sizeof(key));
    snprintf(key, sizeof(key), "t_gypay_app_info_%s",syscode);
    //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
    ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
    if(ibuff <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
        err_msg("[%s:%d] adsmbase_get获取数据失败 key=[%s]",__FILE__,__LINE__,key);
        return (-1);
    }

    //将数据导入xml
    if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase/T2","GB2312") == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
        err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
        return (-1);
    }
#if 0
    err_msg("[%s:%d] 从session获取通知地址",__FILE__,__LINE__);
    adsxml_GetElement(g_xmlhandle, "/ret/mbase/T2/root/notify_url", notify_url, sizeof(notify_url));
    err_msg("[%s:%d] gggggggggggggggggg: key=[%s]value=[%s]",__FILE__,__LINE__,key,notify_url);

    if(strlen(notify_url)==0)
    {
        //若从session中取不到，则从数据库中取
        err_msg("[%s:%d] 从数据库中获取通知地址",__FILE__,__LINE__);
        
        snprintf(sql,sizeof(sql),"SELECT Fnotify_url \
                FROM adsdb5.t_gypay_app_info WHERE Fsyscode = \'%s\'",syscode);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询notify_url失败");
            err_msg("[%s:%d] 查询notify_url失败 syscode=[%s]",
                    __FILE__,__LINE__,syscode);
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/mbase/T2/root");
        iRet = adssql_fetch_resultxml_delF(tmpbuf);
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询notify_url失败");
            err_msg("[%s:%d] 查询notify_url失败  syscode=[%s]",
                    __FILE__,__LINE__,syscode);
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_NO_TRANS_RECORD);
            strcpy(g_hostio.pub_errmsg,"notify_url不存在");
            err_msg("[%s:%d] notify_url不存在 syscode=[%s]",
                    __FILE__,__LINE__,syscode);
            return (-1);
        }
    }
#endif
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: gypay_session_get_t3
 *          Desc: 根据根据uni_no和prior获取通道号channel
 *                将t_gypay_cmer_channel数据从内存取出
 *          Auth: baomingke
 *          Date: 2016-12-26
 *-----------------------------------------------------------------------*/
int gypay_session_get_t3(char *uni_no,int prior)
{   
    char tmpbuf[128];
    char sbuff[10240];
    int  ibuff;
    char key[60];
    char channel[4];
    int iRet;
    
    //从session获取渠道号Channel
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(channel,0x00,sizeof(channel));
    memset(sbuff,0x00,sizeof(sbuff));
    memset(key,0x00,sizeof(key));
    snprintf(key, sizeof(key), "t_gypay_cmer_channel_%s%02d",uni_no,prior);
    
    //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
    ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
    if(ibuff <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
        err_msg("[%s:%d] adsmbase_get获取数据失败 key=[%s]",__FILE__,__LINE__,key);
        return (-1);
    }

    //将数据导入xml
    if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase/T3","GB2312") == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
        err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
        return (-1);
    }
#if 0
    err_msg("[%s:%d] 从session中获取渠道号Channel",__FILE__,__LINE__);
    adsxml_GetElement(g_xmlhandle, "/ret/mbase/T3/root/channel", channel, sizeof(channel));
    err_msg("[%s:%d] ffffffffffffffffff: key=[%s]value=[%s]",__FILE__,__LINE__,key,channel);

    if(strlen(channel)==0)
    {
        //若从session中取不到，则从数据库中获取
        err_msg("[%s:%d] 从数据库中获取渠道号Channel",__FILE__,__LINE__);
        
        snprintf(sql,sizeof(sql),"SELECT Fchannel FROM adsdb5.t_gypay_cmer_channel \
                WHERE Funi_no =\'%s\' AND Fprior= %d ",
                uni_no,prior);

        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询支付通道失败");
            err_msg("[%s:%d] 查询支付通道失败  uni_no=[%s]",
                    __FILE__,__LINE__,uni_no);
            rollback_trans();
            return (-1);
        }

        strcpy(tmpbuf,"/ret/mbase/T3/root");
        iRet = adssql_fetch_resultxml_delF(tmpbuf);
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询支付通道失败");
            err_msg("[%s:%d] 查询支付通道失败 uni_no=[%s]",
                    __FILE__,__LINE__,uni_no);
            return (-1);
        }
        else if(iRet == 0)
        {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"支付通道不存在");
            err_msg("[%s:%d] 支付通道不存在 uni_no=[%s]",
                    __FILE__,__LINE__,uni_no);
            rollback_trans();
            return (-1);
        }
    }
#endif
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: gypay_session_get_t4
 *          Desc: 根据根据uid,pay_mode和aging获取商户费率
 *                将t_gypay_pay_mode数据从内存取出
 *          Auth: baomingke
 *          Date: 2016-12-26
 *-----------------------------------------------------------------------*/
int gypay_session_get_t4(char *uid,int pay_mode,int aging)
{
    
    char tmpbuf[128];
    char sbuff[10240];
    int  ibuff;
    char key[60];
    char rate[8];
    int iRet;
    //从session中获取商户费率
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(rate,0x00,sizeof(rate));
    memset(sbuff,0x00,sizeof(sbuff));
    memset(key,0x00,sizeof(key));
    snprintf(key, sizeof(key), "t_gypay_pay_mode_%s%02d%02d",uid,pay_mode,aging);
    //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
    ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
    if(ibuff <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
        err_msg("[%s:%d] adsmbase_get获取数据失败 key=[%s]",__FILE__,__LINE__,key);
        return (-1);
    }

    //将数据导入xml
    if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase/T4","GB2312") == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
        err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
        return (-1);
    }

#if 0
    err_msg("[%s:%d] 从session中获取商户费率",__FILE__,__LINE__);
    adsxml_GetElement(g_xmlhandle, "/ret/mbase/T4/root/rate", rate, sizeof(rate));
    err_msg("[%s:%d] kkkkkkkkkkkkkkkk: key=[%s]value=[%s]",__FILE__,__LINE__,key,rate);

   if(strlen(rate) == 0)
    {
        //若从session中取不到，则从数据库中获取
        err_msg("[%s:%d] 从数据库中获取商户费率",__FILE__,__LINE__);
       
        snprintf(sql,sizeof(sql),"SELECT Fpm_no,Frate,Frate_1,Frate_2,Frate_3,Frate_4,Frate_5,Frate_6 \
                FROM adsdb5.t_gypay_pay_mode WHERE Fuid = \'%s\' AND Fpm_id= %d AND Faging = %d",uid,pay_mode,aging);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
            err_msg("[%s:%d] 查询支付费率失败 uid=[%s]",
                    __FILE__,__LINE__,uid);
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/mbase/T4/root");
        iRet = adssql_fetch_resultxml_delF(tmpbuf);
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
            err_msg("[%s:%d] 查询支付费率失败  uid=[%s]",
                    __FILE__,__LINE__,uid);
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_NO_TRANS_RECORD);
            strcpy(g_hostio.pub_errmsg,"查询支付费率失败");
            err_msg("[%s:%d] 查询支付费率失败 uid=[%s]",
                    __FILE__,__LINE__,uid);
            return (-1);
        } 
    }
#endif 
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: gypay_session_get_t5
 *          Desc: 根据根据uid获取商户信息
 *                将t_gypay_cmer_info数据从内存取出
 *          Auth: baomingke
 *          Date: 2016-12-26
 *-----------------------------------------------------------------------*/
int gypay_session_get_t5(char *uid)
{
    char tmpbuf[128];
    char sbuff[10240];
    char key[60];
    char short_name[32];
    int iRet;
    int  ibuff;
    
    //从session获取商户信息
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(short_name,0x00,sizeof(short_name));
    memset(sbuff,0x00,sizeof(sbuff));
    memset(key,0x00,sizeof(key));
    snprintf(key, sizeof(key), "t_gypay_cmer_info_%s",uid);
    //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
    ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
    if(ibuff <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
        err_msg("[%s:%d] adsmbase_get获取数据失败 key=[%s]",__FILE__,__LINE__,key);
        return (-1);
    }

    //将数据导入xml
    if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase/T5","GB2312") == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
        err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
        return (-1);
    }
#if 0
    err_msg("[%s:%d] 从session中获取商户信息",__FILE__,__LINE__);
    adsxml_GetElement(g_xmlhandle, "/ret/mbase/T5/root/short_name", short_name, sizeof(short_name));
    err_msg("[%s:%d] jjjjjjjjjjjjjjjjjj: key=[%s]value=[%s]",__FILE__,__LINE__,key,short_name);

    if(strlen(short_name) == 0)
    {
        //若从session中取不到，则从数据库中获取
        err_msg("[%s:%d] 从数据库中获取商户信息",__FILE__,__LINE__);
        
        snprintf(sql,sizeof(sql),"SELECT Fshort_name,Fcmer_level,Fupper_uid,Fupper_short_name \
                Fuid_1,Fshort_name_1,Fuid_2,Fshort_name_2,Fuid_3,Fshort_name_3, \
                Fuid_4,Fshort_name_4,Fuid_5,Fshort_name_5,Fuid_6,Fshort_name_6 \
                FROM adsdb5.t_gypay_cmer_info WHERE Fuid = \'%s\'",uid);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询用户信息失败");
            err_msg("[%s:%d] 查询用户信息失败 uid=[%s]",
                    __FILE__,__LINE__,uid);
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/mbase/T5/root");
        iRet = adssql_fetch_resultxml_delF(tmpbuf);
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询用户信息失败");
            err_msg("[%s:%d] 查询用户信息失败  uid=[%s]",
                    __FILE__,__LINE__,uid);
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_NO_TRANS_RECORD);
            strcpy(g_hostio.pub_errmsg,"该用户信息不存在");
            err_msg("[%s:%d] 该用户信息不存在 uid=[%s]",
                    __FILE__,__LINE__,uid);
            return (-1);
        } 
    }
#endif 
    return 0;
}



/*-----------------------------------------------------------------------
 * Function Name: gypay_session_get_t6
 *          Desc: 根据uid获取商户信息
 *                将t_gypay_cmer_group数据从内存取出
 *          Auth: baomingke
 *          Date: 2016-12-26
 *-----------------------------------------------------------------------*/
int gypay_session_get_t6(char *uid)
{
    char tmpbuf[128];
    char sbuff[10240];
    char key[60];
    char short_name[32];
    int  iRet;
    int  ibuff;
    
    //从session获取商户信息
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(short_name,0x00,sizeof(short_name));
    memset(sbuff,0x00,sizeof(sbuff));
    memset(key,0x00,sizeof(key));
    snprintf(key, sizeof(key), "t_gypay_cmer_group_%s",uid);
    //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
    ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
    if(ibuff <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
        err_msg("[%s:%d] adsmbase_get获取数据失败 key=[%s]",__FILE__,__LINE__,key);
        return (-1);
    }

    //将数据导入xml
    if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase/T6","GB2312") == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
        err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
        return (-1);
    }
#if 0
    err_msg("[%s:%d] 从session中获取商户信息",__FILE__,__LINE__);
    adsxml_GetElement(g_xmlhandle, "/ret/mbase/T5/root/short_name", short_name, sizeof(short_name));
    err_msg("[%s:%d] jjjjjjjjjjjjjjjjjj: key=[%s]value=[%s]",__FILE__,__LINE__,key,short_name);

    if(strlen(short_name) == 0)
    {
        //若从session中取不到，则从数据库中获取
        err_msg("[%s:%d] 从数据库中获取商户信息",__FILE__,__LINE__);
        
        snprintf(sql,sizeof(sql),"SELECT Fshort_name,Fcmer_level, \
                Fuid_1,Fshort_name_1,Fuid_2,Fshort_name_2,Fuid_3,Fshort_name_3, \
                Fuid_4,Fshort_name_4,Fuid_5,Fshort_name_5,Fuid_6,Fshort_name_6 \
                FROM adsdb5.t_gypay_cmer_info WHERE Fuid = \'%s\'",uid);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询用户信息失败");
            err_msg("[%s:%d] 查询用户信息失败 uid=[%s]",
                    __FILE__,__LINE__,uid);
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/mbase/T5/root");
        iRet = adssql_fetch_resultxml_delF(tmpbuf);
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询用户信息失败");
            err_msg("[%s:%d] 查询用户信息失败  uid=[%s]",
                    __FILE__,__LINE__,uid);
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_NO_TRANS_RECORD);
            strcpy(g_hostio.pub_errmsg,"该用户信息不存在");
            err_msg("[%s:%d] 该用户信息不存在 uid=[%s]",
                    __FILE__,__LINE__,uid);
            return (-1);
        } 
    }
#endif 
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: gypay_session_get_t7
 *          Desc: 根据channel获取通道信息
 *                将t_gypay_pay_channel数据从内存取出
 *          Auth: WuZhiHao
 *          Date: 2018-05-09
 *-----------------------------------------------------------------------*/
int gypay_session_get_t7(char *channel)
{   
    char tmpbuf[128];
    char sbuff[10240];
    int iRet;
    int  ibuff;
    char key[60];
    char notify_url[128];

    //从session获取通知地址
    memset(tmpbuf,0x00,sizeof(tmpbuf));
    memset(notify_url,0x00,sizeof(notify_url));
    memset(sbuff,0x00,sizeof(sbuff));
    memset(key,0x00,sizeof(key));
    snprintf(key, sizeof(key), "t_gypay_pay_channel_%s",channel);
    //根据key获取内存数据，并将数据出入sbuff中 返回写入的数据长度
    ibuff=adsmbase_get(key, sbuff, sizeof(sbuff),g_ads_mem_ip,g_ads_mem_port);
    if(ibuff <= 0)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsmbase_get获取内存数据失败");
        err_msg("[%s:%d] adsmbase_get获取数据失败 key=[%s]",__FILE__,__LINE__,key);
        return (-1);
    }

    //将数据导入xml
    if( adsxml_ImportXMLString_Encode(g_xmlhandle,sbuff,ibuff,"/ret/mbase/T7","GB2312") == -1)
    {
        strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
        strcpy(g_hostio.pub_errmsg,"adsxml_ImportXMLString_Encode导入数据失败");
        err_msg("[%s:%d] adsxml_ImportXMLString_Encode导入数据失败",__FILE__,__LINE__);
        return (-1);
    }
#if 0
    err_msg("[%s:%d] 从session获取通知地址",__FILE__,__LINE__);
    adsxml_GetElement(g_xmlhandle, "/ret/mbase/T2/root/notify_url", notify_url, sizeof(notify_url));
    err_msg("[%s:%d] gggggggggggggggggg: key=[%s]value=[%s]",__FILE__,__LINE__,key,notify_url);

    if(strlen(notify_url)==0)
    {
        //若从session中取不到，则从数据库中取
        err_msg("[%s:%d] 从数据库中获取通知地址",__FILE__,__LINE__);
        
        snprintf(sql,sizeof(sql),"SELECT Fnotify_url \
                FROM adsdb5.t_gypay_app_info WHERE Fsyscode = \'%s\'",syscode);
        iRet = adssql_query(sql,strlen(sql));
        if(iRet == -1)
        {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询notify_url失败");
            err_msg("[%s:%d] 查询notify_url失败 syscode=[%s]",
                    __FILE__,__LINE__,syscode);
            return (-1);
        }
        
        strcpy(tmpbuf,"/ret/mbase/T2/root");
        iRet = adssql_fetch_resultxml_delF(tmpbuf);
        if (iRet == -1) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_SQL_SELECT);
            strcpy(g_hostio.pub_errmsg,"查询notify_url失败");
            err_msg("[%s:%d] 查询notify_url失败  syscode=[%s]",
                    __FILE__,__LINE__,syscode);
            return (-1);
        } else if (iRet == 0) {
            strcpy(g_hostio.pub_errcode,ERR_GYPAY_NO_TRANS_RECORD);
            strcpy(g_hostio.pub_errmsg,"notify_url不存在");
            err_msg("[%s:%d] notify_url不存在 syscode=[%s]",
                    __FILE__,__LINE__,syscode);
            return (-1);
        }
    }
#endif
    return 0;
}



