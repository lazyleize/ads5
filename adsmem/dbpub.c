#include "ads_head.h"
#include "dbini.h"
#include "adsdb.h"

/*------------------------------------------------------
 *  * Function Name: sel_uni_rec
 *   *        DESC: 查讯唯一记录
 *    *-----------------------------------------------------*/
int sel_uni_rec( char *table_name, char *table_stru)
{
    MYSQL_ROW sql_row;
    MYSQL_RES* pRes;
    int sql_num;
    char  sql[4096];

    if(strcmp(table_name,"T_ADSP_SYS")==0) /* T_ADSP_SYS */
    {
        strcpy(sql,"select adsp_no,adsp_name,adsp_stat,adsp_date,clear_date,act_date,"
                   "dayend_flag,dayend_date,dayend_time,dayend_sec,file_len,chk_keep,rmrk from adsdb5.t_adsp_sys");
        CHECK(adssql_query(sql, strlen(sql)));
    
        //检索完整的结果集至客户端
        pRes = mysql_store_result(g_sqlhandle);
        if (pRes == NULL)
        {
            err_msg("[%s:%d] Load SYS error![%s]",__FILE__,__LINE__,"查询结果没数据");
            return(0);
        }

        //返回结果集中的行数
        sql_num = mysql_num_rows(pRes);
        if (sql_num != 1)
        {
            mysql_free_result(pRes);
            err_msg("[%s:%d] Load SYS error![%d][%s]",__FILE__,__LINE__,sql_num,"取查询结果行数不对");
            return(0);
        }
    
        //返回结果集中的列数
        //iNumberFields = mysql_num_fields(pRes);
        //返回所有字段结构的数组 pField = mysql_fetch_fields(pRes);
        //for (int i = 0; i < iNumberFields; i++) { } 

        //从结果集中获取下一行
        sql_row = mysql_fetch_row(pRes);

        strcpy(t_adsp_sys.adsp_no,adssql_valistr(sql_row[0]));
        strcpy(t_adsp_sys.adsp_name,adssql_valistr(sql_row[1]));
        strcpy(t_adsp_sys.adsp_stat,adssql_valistr(sql_row[2]));
        strcpy(t_adsp_sys.adsp_date,adssql_valistr(sql_row[3]));
        strcpy(t_adsp_sys.clear_date,adssql_valistr(sql_row[4]));
        strcpy(t_adsp_sys.act_date,adssql_valistr(sql_row[5]));
        t_adsp_sys.dayend_flag=atoi(adssql_valistr(sql_row[6]));
        strcpy(t_adsp_sys.dayend_date,adssql_valistr(sql_row[7]));
        strcpy(t_adsp_sys.dayend_time,adssql_valistr(sql_row[8]));
        t_adsp_sys.dayend_sec=atoi(adssql_valistr(sql_row[9]));
        t_adsp_sys.file_len=atoi(adssql_valistr(sql_row[10]));
        t_adsp_sys.chk_keep=atoi(adssql_valistr(sql_row[11]));
        strcpy(t_adsp_sys.rmrk,adssql_valistr(sql_row[12]));

        //释放结果集使用的内存 
        mysql_free_result(pRes);

        memcpy(table_stru,(char *)&t_adsp_sys,sizeof(t_adsp_sys));
        return(0);
    }
    else return(-1);
}
