#include "fn_cmq.h"
#include "common_query.h"

extern ST_PUB_ANS retsult_info;

/*-----------------------------------------------------------------------
 *  Function Name: cmq_pub_query_nototal
 *           Desc: 第99号 公共查询 
 *           Auth: JiaYeHui
 *           Date: 2016-12-13
 *-----------------------------------------------------------------------*/
short cmq_pub_query_nototal()
{
    //初始化 
    //主函数
    do_query_nototal();

    strcpy(g_hostio.pub_errcode,retsult_info.sResult);
    strcpy(g_hostio.pub_errmsg,retsult_info.szErrInfo);

    return(0);
}

/*-----------------------------------------------------------------------
 *  Function Name: cmq_pub_query
 *           Desc: 第100号 公共查询 批量查询时返回total，其它跟99号函数相同
 *           Auth: JiaYeHui
 *           Date: 2015-01-29
 *-----------------------------------------------------------------------*/
short cmq_pub_query()
{
    //初始化 
    //主函数
    do_query();

    strcpy(g_hostio.pub_errcode,retsult_info.sResult);
    strcpy(g_hostio.pub_errmsg,retsult_info.szErrInfo);

    return(0);
}


