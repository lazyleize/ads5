#include "common_query_pub.h"

/*-----------------------------------------------------------------------
 * Function Name: my_escape
 *          Desc: 把源串中的目标串代换成子串
 *       Input: src 源串 org目标串 sub子串 
 *      Output: src  替换后的字符串
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int  my_escape(char* src,const char* org,const char* sub)
{		
		char tmpstr[1024*2];
		char* pi = src; 
		char* po = tmpstr; 
		
		int orglen = strlen(org); 
		int sublen = strlen(sub); 
		
		char *p = NULL; 
		int nLen = 0; 

		memset(tmpstr, 0x00, sizeof(tmpstr));
		do 
		{
			p = strstr(pi, org); 
			
			if(p != NULL) 
			{ 
				nLen = p - pi; 
				memcpy(po, pi, nLen);
				memcpy(po + nLen, sub, sublen); 
			} 
			else 
			{ 
				strcpy(po, pi); 
				break;
			} 
			
			pi = p + orglen; 
			po = po + nLen + sublen; 
		
		} while (p != NULL); 

		strcpy(src,tmpstr);
        return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: xml_escape
 *          Desc: xml字符串特殊字符转义
 *       Input: src 源串 
 *      Output: src  转义后串
 *      Return: 转义后串
 *-----------------------------------------------------------------------*/
char* xml_escape(char* src)
{
	my_escape(src,"&","&amp;");
	my_escape(src,"<","&lt;");
	my_escape(src,">","&gt;");
	my_escape(src,"\"","&#x22;");
	my_escape(src,"'","&#x27;");
	my_escape(src,"/","&#x2f;");
	return src;
}


/*-----------------------------------------------------------------------
 * Function Name: get_now_time
 *          Desc: 获取%04d-%02d-%02d %02d:%02d:%02d格式的当前时间
 *       Input: str 接收字符串指针
 *      Output: str 时间字符串
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_now_time(char *str)
{
		ads_get_date_time("%04d-%02d-%02d %02d:%02d:%02d", str);
        return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: check_date_time
 *          Desc: 检查字符串是否为YYYY-MM-DD式的日期类型且数值正确
 *       Input: src 
 *      Output: 无
 *      Return: 返回0表是，其它表否
 *-----------------------------------------------------------------------*/
int check_date_time(const char * pstrDateTime)
{
    int year = 0, month = 0, day = 0;
    char tempStr[5];
    
    if (pstrDateTime == NULL)
    {
            return -1;
    }
    if ((strlen(pstrDateTime) < 10) 
         || pstrDateTime[4] != '-' || pstrDateTime[7] != '-')
    {
        return -1;
    }
    
    memcpy(tempStr, pstrDateTime, 4);
    tempStr[4] = '\0';
    year = atoi(tempStr);

    memcpy(tempStr, pstrDateTime + 5, 2);
    tempStr[2] = '\0';
    month = atoi(tempStr);

    memcpy(tempStr, pstrDateTime + 8, 2);
    tempStr[2] = '\0';
    day = atoi(tempStr);

    if (year <= 0) 
    {
        return -1;
    }
    if (!(month >= 1 && month <= 12))
    {
        return -1;
    }
    if ((day <= 0) || (day > 31))  

  {
        return -1;
    }

    switch (month)
    {
    case 2:
        if (((year % 4 == 0) && (year % 100 != 0)) || (year % 400 == 0))
        {
            if (day > 29)
            {
                return -1;
            }
        }
        else if (day > 28)
        {
            return -1;
        }
        break;
    case 4:
    case 6:
    case 9:
    case 11:
        if (day > 30)
        {
            return -1;
        }
        break;
    default:
        if (day > 31)
        {
            return -1;
        }
        break;
    }

    return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: cq_get_value
 *			Desc: 获取字段值和名字
 *		 Input: fldset入参字段集 db_field关键字段名 stReqCmd模板信息
 *		Output: name字段名串 value字段值串
 *		Return: 返回0成功，其它失败返回值
				< 0 //出错了
				= 0  //找到了对应的变量
				= 1 //没有找到对应的变量
 *-----------------------------------------------------------------------*/
int cq_get_value(char* name, char* value, FieldInfo *fldset
, char* db_field, STReqCmd* stReqCmd)
{
	char tmp[128]={0};
	int flag = -1;
	FieldInfo *pfinfo = NULL;
	int icount;

	err_msg("[%s:%d] db_field [%s]",_FL_,db_field);		
	
	 //关键字段为空, 返回错误
	 if(strlen(db_field) == 0)
	{
		err_msg("[%s:%d] db_field empty\n",_FL_);
		return -1;
	}

	//替换分库分表
	if(stReqCmd->db_type == 1)	//按后3位分库分表		
	{	
		if(strcmp(name, "AA") == 0)
		{			
			sprintf(value, "%02d", Sdb2(db_field));
			return 1;
		}
		if(strcmp(name, "B") == 0)
		{			
			sprintf(value, "%01d", Stb2(db_field));
			return  1;
		}	
	}
	else if(stReqCmd->db_type == 2)	//按日期分库分表	
	{
		flag = check_date_time(db_field);		
		err_msg("[%s:%d] 12432423423423412 name [%s]",_FL_,name);	
		   //yyyy-MM-DD		
		if(strcmp(name, "YYYY") == 0)
		{	
			if(flag != 0)
			{
				err_msg("[%s:%d] 日期格式不正确%s",_FL_,db_field);		
				return -1;
			}			
			
			strncpy(value, db_field, 4);	
			return  1;
		}

		if(strcmp(name, "YY") == 0)
		{
			if(flag != 0)
				return -1;
		
			strncpy(value, db_field+2, 4);	
			return  1;
		}

		if(strcmp(name, "MM") == 0)
		{	
			if(flag != 0)
				return -1;
		
			strncpy(value, db_field+ 5, 2);	
			return  1;
		}
		if(strcmp(name, "M") == 0)
		{	
			if(flag != 0)
				return -1;		
			
			strncpy(tmp, db_field+ 5, 2);	
			sprintf(value, "%01d", atoi(tmp));
			return  1;
		}
		if(strcmp(name, "DD") == 0)
		{	
			if(flag != 0)
				return -1;
		
			
			strncpy(value, db_field+ 8, 2);	
			return  1;
		}
		if(strcmp(name, "D") == 0)
		{	
			if(flag != 0)
				return -1;
		
			strncpy(tmp, db_field+ 8, 2);	
			sprintf(value, "%01d", atoi(tmp));
			return  1;
		}		
	
	}
	else if( stReqCmd->db_type == 3)
	{
		if(strcmp(name, "AA") == 0)
		{			
			sprintf(value, "%02d", md5_Sdb1(db_field));
			return 1;
		}
		if(strcmp(name, "B") == 0)
		{			
			sprintf(value, "%01d", md5_Stb1(db_field));
			return  1;
		}	
	}

	pfinfo = fldset;
	icount = 0;
	while(icount < 20)
	{
		if(strcmp(name, 	pfinfo->field_name) == 0)
		{
			memset(value, 0, sizeof(value));
			strncpy(value, pfinfo->field_value, MAX_FLD_LENGTH -1);				
			return  1;
		}
		icount++;
		pfinfo++;
	}

	return 0;

}

/* 这两个平台已存在。删去。保留注释以备用
int Sdb2(const char *s)
{
        if (s == NULL) return -1;
        
        char buf[8];
        bzero(buf, 8);
        //sprintf(buf, "%s", s[strlen(s)-2]);
        memcpy(buf, s+strlen(s)-2, 2);
        return atoi(buf);
}

int Stb2(const char *s)
{
        if (s == NULL) return -1;

        char buf[8];
        bzero(buf, 8);
        memcpy(buf, s+strlen(s)-3, 1);
        return atoi(buf);
}
*/
	
/*-----------------------------------------------------------------------
 * Function Name: md5_Sdb1
 *			Desc: 根据关键字段值生成分库分表库键值
 *		 Input: szStr 分库分表关键字段值 
 *		Output: 无
 *		Return: md5分库分表库键值
 *-----------------------------------------------------------------------*/
int md5_Sdb1(char* szStr)
{
	    int s = get_hash_num(szStr);
		s = s + 1000;
        
        if (s < 1000) return -1;
        
        char buf[8], sz[16];
        bzero(buf, 8);
        bzero(sz, 16);

        sprintf(sz, "%d", s);
        memcpy(buf, sz+strlen(sz)-2, 2);		
        return atoi(buf);
}

/*-----------------------------------------------------------------------
 * Function Name: md5_Stb1
 *          Desc: 根据关键字段值生成分库分表表键值
 *       Input: szStr 分库分表关键字段值 
 *      Output: 无
 *      Return: md5分库分表表键值
 *-----------------------------------------------------------------------*/

int md5_Stb1(char* szStr)
{
	    int s = get_hash_num(szStr);
		s = s + 1000;
        
        if (s < 1000) return -1;

        char buf[8], sz[16];
        bzero(buf, 8);
        bzero(sz, 16);

        sprintf(sz, "%d", s);
        memcpy(buf, sz+strlen(sz)-3, 1);
        return atoi(buf);
}


/*-----------------------------------------------------------------------
 * Function Name: replace_fld
 *			Desc: 把入参集中的对应字段值替换到模板中
 *		 Input: source替换前的串 stReqCmd查询模板信息 db_field关键字段 fldset入参字段集
 *		Output: source替换后的串
 *		Return: 返回值
				< 0 //出错了
				= 0  //变量没有被替换
				= 1 //变量被替换
 *-----------------------------------------------------------------------*/
int replace_fld(char* source,  FieldInfo* fldset
	, char* db_field, STReqCmd* stReqCmd)
{
	int flag = 0, len = 0, sourcelen = 0;
	int bFound = adsfalse;
	char name[MAX_FLD_LENGTH], value[MAX_FLD_LENGTH], dest[MAX_FLD_LENGTH]={0};

	char* begin = source;	
	sourcelen = strlen(source);
	char* p0 =  strstr(begin, "$");
	if(p0 == NULL) //该行不用替换
		return 1;
	
	char* p1 = NULL;
	char* p2 = p0;
	while(p0 &&  p0 < source + sourcelen)		
	{
		p1 =  strstr(p0+1, "$");		
		if(p1 == NULL || p1 - p0 > 256)  //变量名太长，可能是sql配置错误		
		{
			err_msg("[%s:%d] Format eroor ",_FL_);
			return -2;
		}	

		bFound = adsfalse;
		memset(name, 0, sizeof(name));
		memset(value, 0, sizeof(value));
		strncpy(name, p0+1, p1 - p0 - 1);		
		flag = cq_get_value(name, value, fldset, db_field, stReqCmd);		
		if(flag  < 0)  //出错了.
			return -1;
        else  if(flag == 0)////该变量没有被替换
       		return 0;
		   
		len  = strlen(dest) + p0 -begin;		
		strcat(dest,  begin);				
		dest[len] = 0;
		strcat(dest, value);			
		begin = p1 + 1;//p0 + namelen;
		p2 = p1 + 1;//p0 + namelen;
		p0 =  strstr(begin, "$");
	}
	if(p2)
	{	
		strcat(dest, p2);				
	}
	strncpy(source, dest, MAX_FLD_LENGTH -1);
	return 1;
	
}


/*-----------------------------------------------------------------------
 * Function Name: get_fld
 *          Desc: 把入参字段列表加到fldset 并把关键字段存到db_field 并检查关键字段是否存在
 *       Input: stQyeryInfo入参集  
 *      Output: db_field关键字段 fldset入参字段集 stAns返回结果集
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/

int get_fld(ST_QUERYINFO *stQyeryInfo, char* db_field, FieldInfo* fldset, ST_PUB_ANS* stAns)
{
	FieldInfo  *fldInfo = fldset;
	int bFound = adsfalse;
	char* p = NULL;	
	char* szTemp = NULL;	

	szTemp = strtok(stQyeryInfo->fields, "|"); 	
	while (szTemp)
	{

		p =  strstr(szTemp, ":"); //TODO 传过来的键值对 符要测试我们平台的是=还是:
		if(p != NULL )
		{
			strncpy(fldInfo->field_name, 	szTemp,  p - szTemp);
			fldInfo->field_name[p - szTemp] = 0;
			strncpy(fldInfo->field_value, 	p+1 , sizeof(fldInfo->field_value) -1);
			//sql转义
			/*JiaTest -- 因不支持IN多字符串查询，可作此一句屏蔽*/
			escape_string(fldInfo->field_value, strlen(fldInfo->field_value), sizeof(fldInfo->field_value) - 1);
			if(strcmp(fldInfo->field_name, db_field) == 0 && fldInfo->field_value[0] != '\0')
			{
				strncpy(db_field, fldInfo->field_value, MAX_FLD_LENGTH -1);
				bFound = adstrue;
			}	
			if(fldInfo->field_name[0]  != '\0')
			{
				fldInfo++;
			}
		}
		else
		{
	        err_msg("[%s:%d] ******err input format :%s ******",_FL_,szTemp);
			strcpy(stAns->sResult, ERR_COMQ_PARAM);
			sprintf(stAns->szErrInfo, "err input format:%s\n", szTemp);
			return (-1);
		}
		szTemp = strtok(NULL, "|");		
	}

	if(bFound == adsfalse)
	{
		strcpy(stAns->sResult, ERR_COMQ_PARAM);
		err_msg("[%s:%d] key field is null",_FL_);
		sprintf(stAns->szErrInfo, "key field is null\n");
		return -2;		
	}
	return 0;
	
}

/*-----------------------------------------------------------------------
 * Function Name: get_sql_cmd
 *          Desc: 替换模板变量生成最后的SQL 保存在stQyeryInfo的sql_cmd中
 *       Input: stReqCmd 模板信息结构体
 *      Output: stQyeryInfo入参集 stAns 返回结果集
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int  get_sql_cmd(ST_QUERYINFO *stQyeryInfo, STReqCmd* stReqCmd, ST_PUB_ANS* stAns)
{
	char source[MAX_FLD_LENGTH];
	char db_field[MAX_FLD_LENGTH];
	char sql_cmd[MAX_SQLCMD_LENGTH];
	FieldInfo fldset[20];//20个字段够了	
	int i = 0;//循环用
	int flag;

	memset(stQyeryInfo->sql_cmd, 0x00, sizeof(stQyeryInfo->sql_cmd));
	memset(sql_cmd, 0x00, sizeof(sql_cmd));

	for(i = 0; i < 20; i++)
	{
		memset(fldset, 0x00, sizeof(fldset));
	}
	
	memset(db_field, 0x00, sizeof(db_field));	
	//取数据库关键字段/分库分表字段
	strncpy(db_field, stReqCmd->db_field,  sizeof(db_field) -1);
	//解析fields
	//把入参字段列表加到fldset 并把关键字段存到db_field 并检查关键字段是否存在
	if(get_fld(stQyeryInfo, db_field, fldset, stAns) != 0)
	{
		err_msg("[%s:%d] key field [%s] is null ,reqid:%d\n",_FL_,db_field,stQyeryInfo->reqid);		
		return atoi(stAns->sResult);
	}

	//替换模版中的变量, 一行一行替换
	for(i = 0; i < MAX_LINE_SIZE; i++)
	{	
		if(stReqCmd->sReqSQL[i][0] == '\0')
		{
			break;
		}
		//先替换分库分表变量
		memset(source, 0, sizeof(source));
		strncpy(source,  stReqCmd->sReqSQL[i], sizeof(stReqCmd->sReqSQL[i]) -1);
		//替换字段变量
		flag = replace_fld(source,  fldset, db_field, stReqCmd);
		
		if(flag == 0)		
		{	
			err_msg("[%s:%d] flag:0 continue",_FL_);
			continue;
		}
		else if(flag == 1)
		{
			//增加支持IN查询功能
			//如果是想传入数值非字符串时，请用小写的in
			if(strstr(stReqCmd->sReqSQL[i]," IN ")!=NULL)
			{
				//值间,替换为  ','
				my_escape(source,",","','");

			}		    

			strcat(sql_cmd, " ");
			strcat(sql_cmd, source);
			//err_msg("[%s:%d] append [%d]%s",_FL_,i, source);
		}
		else //if(flag < 0)
		{
			strcpy(stAns->sResult, ERR_COMQ_REPLACE);
			sprintf(stAns->szErrInfo, "replace err!\n");
			err_msg("[%s:%d] replace err [%d][%s]\n",_FL_, i, source);
			return -1;

		}
	}

	//得到最后的sql
	strncpy(stQyeryInfo->sql_cmd, sql_cmd, sizeof(stQyeryInfo->sql_cmd)-1);

	err_msg("[%s:%d] final SQL:%s ",_FL_,stQyeryInfo->sql_cmd);
	return 0;
}



/*-----------------------------------------------------------------------
 * Function Name: get_single_rec
 *          Desc: 单笔执行函数
 *         Input: stQyeryInfo入参信息结构体指针 pDbNode数据库信息结构体
 *        Output: sRecInfo返回结果串 total记录总条数
 *				  ret_num 返回记录数 stAns返回结果集
 *        Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_single_rec(ST_QUERYINFO stQyeryInfo, char* sRecInfo, int *total
	, int  *ret_num, STDBInfo *pDbNode,  ST_PUB_ANS* stAns)
{
	char sTmp[MAX_FLD_LENGTH], szFiledValue[MAX_FLD_LENGTH];
	unsigned long *lengths;
	int    num_fields=0;
	char strValue[MAX_FLD_LENGTH]; 
	int i;//循环
	char respathbuf[256];
        
    if (my_query_select(pDbNode, stQyeryInfo.sql_cmd, strlen(stQyeryInfo.sql_cmd))  !=  0)
	{
		err_msg("[%s:%d] exec Wrong:%s \n",_FL_, mysql_error(pDbNode->sqlConn));
		sprintf(stAns->szErrInfo, "sql select exec Wrong ");	
		//stAns->sResult = ERR_COMQ_DBSELECT;		
		strcpy(stAns->sResult, ERR_COMQ_DBSELECT);
		return -2;
    }

	//err_msg("[%s:%d] GetSingle result!",_FL_);	
	strcpy(respathbuf,"/outbuf/root");//TODO
	*ret_num = cq_sql_fetch_resultxml(respathbuf, pDbNode->sqlConn);
    
	//err_msg("[%s:%d] get %d record",_FL_,*ret_num);
    if (*ret_num == 0)
	{
		err_msg("[%s:%d] GetSpInfo:no such result,sql:%s",_FL_,stQyeryInfo.sql_cmd);
		sprintf(stAns->szErrInfo, "no such result");		
		return 0; // no such result
    }
    else if (*ret_num < 0)
	{
		err_msg("[%s:%d] DB ERROR, cat't get result",_FL_);
		sprintf(stAns->szErrInfo, "DB ERROR, can't get result\n");
		strcpy(stAns->sResult, ERR_COMQ_DBSELECT);		
		return -2;
    }
    else if (*ret_num > 1)
	{
		err_msg("[%s:%d] DB ERROR, result not Equ 1 ",_FL_);
		sprintf(stAns->szErrInfo, "DB ERROR, result not Equ 1\n");
		strcpy(stAns->sResult, ERR_COMQ_DBSELECT);		
		return -2;
    }

	*total = 1;
	
    //err_msg("[%s:%d] Get single record suc",_FL_);
    return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: get_total
 *          Desc: 查询总笔数
 *       Input: stQyeryInfo入参信息结构体指针 pDbNode数据库信息结构体
 *      Output: total记录总条数 stAns返回结果集
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_total(ST_QUERYINFO stQyeryInfo,  int *total, STDBInfo *pDbNode,  ST_PUB_ANS* stAns)
{
  	char sCmd[10240]= {0}, field[MAX_FLD_LENGTH]={0};
	char toCount[MAX_FLD_LENGTH]={0};
    MYSQL_RES *result = NULL;
	MYSQL_ROW row;
    int     ret_num = 0;	
    char* p = strstr(stQyeryInfo.sql_cmd, "FROM");
	char* tmpP = NULL;
	     
	if(p == NULL)
	{	
		strcpy(stAns->sResult, ERR_COMQ_SQL_MODEL);
		sprintf(stAns->szErrInfo, "SQL  ERROR, cann't find FROM");	
		return -1;		
	}

	char* p1 = strstr(stQyeryInfo.sql_cmd, "DISTINCT");//distinct	
	if(p1)
	{
		// 找到 FROM 的位置（p已经在第653行找到）
		// 提取从 DISTINCT 开始到 FROM 之前的所有内容（包括所有字段）
		// 需要跳过 FROM 前面的空格、换行符等空白字符
		
		// 从 FROM 往前找，跳过所有空白字符，找到最后一个非空白字符
		char* pDistinctEnd = p - 1; // p指向"FROM"的第一个字符，所以从p-1开始往前找
		while(pDistinctEnd > p1 && (*pDistinctEnd == ' ' || *pDistinctEnd == '\t' || *pDistinctEnd == '\n' || *pDistinctEnd == '\r'))
		{
			pDistinctEnd--;
		}
		pDistinctEnd++; // 指向最后一个有效字符之后的位置
		
		// 计算要提取的长度
		int fieldLen = pDistinctEnd - p1;
		if(fieldLen > 0 && fieldLen < MAX_FLD_LENGTH)
		{
			strncpy(field, p1, fieldLen);
			field[fieldLen] = '\0'; // 确保字符串结束
		}
		else
		{
			// 如果长度异常，使用安全的方式提取
			strncpy(field, p1, MAX_FLD_LENGTH - 1);
			field[MAX_FLD_LENGTH - 1] = '\0';
		}
		
		snprintf(sCmd, sizeof(sCmd) - 1, "SELECT COUNT(%s) %s", field, p);
	}
	else
	{
		tmpP = strstr(p, "ORDER");
		if(tmpP == NULL)
		{
			err_msg("[%s:%d] p:%s, 批量查询没有ORDER语句\n", _FL_);
			return -2;
		}

		strncpy(toCount,p,tmpP-p);
		err_msg("[%s:%d] p:%s, toCount=%s\n", _FL_,p,toCount);
		snprintf(sCmd, sizeof(sCmd) -1, "SELECT COUNT(*) %s",  toCount );	
	}

        if (my_query_select(pDbNode, sCmd, strlen(sCmd))  !=  0){
		strcpy(stAns->sResult, ERR_COMQ_DBSELECT);		
		sprintf(stAns->szErrInfo, "sql exec Wrong");	
        err_msg("[%s:%d] exec Wrong:%s \n", _FL_,mysql_error(pDbNode->sqlConn));
        return -2;
        }

        result = mysql_store_result(pDbNode->sqlConn);
        if (result == NULL){
		strcpy(stAns->sResult, ERR_COMQ_DBSELECT);		
        err_msg("[%s:%d] sql:%s\n", _FL_,sCmd);
		sprintf(stAns->szErrInfo, "sql exec Wrong");			
        return -2;
        }

        ret_num = mysql_num_rows(result);
	 if(ret_num != 1)
	 {
		strcpy(stAns->sResult, ERR_COMQ_DBSELECT);		
	 	mysql_free_result(result);
		sprintf(stAns->szErrInfo, "DB ERROR, ret_num != 1");		
	 	return -2;
	}
	 

	row = mysql_fetch_row(result);
	*total = atoi(row[0]);
	mysql_free_result(result);
	//err_msg("[%s:%d] get_total end!");
	return 0;
}




/*-----------------------------------------------------------------------
 * Function Name: get_multi_rec
 *          Desc: 多笔查询执行函数
 *       Input: stQyeryInfo入参信息结构体指针 pDbNode数据库信息结构体
 *      Output: sRecInfo返回结果串 total记录总条数
 				ret_num 返回记录数 stAns返回结果集
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_multi_rec(ST_QUERYINFO stQyeryInfo, char* sRecInfo,  int *total
	, int  *ret_num, STDBInfo *pDbNode,  ST_PUB_ANS* stAns)
{
	char sCmd[MAX_SQLCMD_LENGTH],  sTmp[MAX_FLD_LENGTH], szFiledValue[MAX_FLD_LENGTH];
	unsigned long *lengths;
	int num_fields=0;
	int i;
	char strRec[MAX_FLD_LENGTH*MAX_LINE_SIZE], strValue[MAX_FLD_LENGTH];
	char respathbuf[256];
	char tmpbuf[32];
	//计算总条数
	int iResult = get_total(stQyeryInfo, total, pDbNode, stAns);
	if(iResult != 0)
	{		
		return iResult;
	}

	//总条数太大， 报错
	if(*total > MaxTotalRow)
	{
		strcpy(stAns->sResult, ERR_COMQ_OVERRETLOW);
		sprintf(stAns->szErrInfo, " 该次检索返回条数太多，大于%d", MaxTotalRow);
		err_msg("[%s:%d] 该次检索返回条数太多，大于%d",_FL_,MaxTotalRow);
		return -1;

	}
	
	//加上limit条件 
	snprintf(sCmd, sizeof(sCmd) -1, "%s  LIMIT %d, %d", stQyeryInfo.sql_cmd, stQyeryInfo.offset, stQyeryInfo.limit);
        
	//取记录
    if (my_query_select(pDbNode, sCmd, strlen(sCmd))  !=  0)
	{
		strcpy(stAns->sResult, ERR_COMQ_DBSELECT);		
		sprintf(stAns->szErrInfo, "sql select exec Wrong ");	
		err_msg("[%s:%d] exec select Wrong:%s \n",_FL_,mysql_error(pDbNode->sqlConn));
		return -2;
    }

	strcpy(respathbuf,"/outbuf/root");//TODO
	*ret_num = cq_sql_fetch_resultxml(respathbuf, pDbNode->sqlConn);
	
	sprintf(tmpbuf,"%d",*total);
    adsxml_SetElement(g_xmlhandle,"/outbuf/root/total",tmpbuf);

	
	if(*ret_num == 0)
 	{
	 	err_msg("[%s:%d] no records select!",_FL_);
	 	return 0;
	}

	//err_msg("[%s:%d] get_multi_rec end!");	
    return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: get_multi_rec_nototal
 *          Desc: 多笔查询执行函数 --- 不返回
 *       Input: stQyeryInfo入参信息结构体指针 pDbNode数据库信息结构体
 *      Output: sRecInfo返回结果串 total记录总条数
 				ret_num 返回记录数 stAns返回结果集
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int get_multi_rec_nototal(ST_QUERYINFO stQyeryInfo, char* sRecInfo,  int *total
	, int  *ret_num, STDBInfo *pDbNode,  ST_PUB_ANS* stAns)
{
	err_msg("[%s:%d] get_multi_rec begin!");	
	char sCmd[MAX_SQLCMD_LENGTH],  sTmp[MAX_FLD_LENGTH], szFiledValue[MAX_FLD_LENGTH];
	unsigned long *lengths;
	int num_fields=0;
	int i;
	char strRec[MAX_FLD_LENGTH*MAX_LINE_SIZE], strValue[MAX_FLD_LENGTH];
	char respathbuf[256];
	char tmpbuf[32];

	//加上limit条件 
	snprintf(sCmd, sizeof(sCmd) -1, "%s  LIMIT %d, %d", stQyeryInfo.sql_cmd, stQyeryInfo.offset, stQyeryInfo.limit);
        
	//取记录
    if (my_query_select(pDbNode, sCmd, strlen(sCmd))  !=  0)
	{
		strcpy(stAns->sResult, ERR_COMQ_DBSELECT);		
		sprintf(stAns->szErrInfo, "sql select exec Wrong ");	
		err_msg("[%s:%d] exec select Wrong:%s \n", _FL_,mysql_error(pDbNode->sqlConn));
		return -2;
    }

	strcpy(respathbuf,"/outbuf/root");//TODO
	*ret_num = cq_sql_fetch_resultxml(respathbuf, pDbNode->sqlConn);
	
    /*
    total=0;
	sprintf(tmpbuf,"%d",*total);
    adsxml_SetElement(g_xmlhandle,"/outbuf/root/total",tmpbuf);
    */
	
	if(*ret_num == 0)
 	{
	 	err_msg("[%s:%d] no records select!",_FL_);
	 	return 0;
	}

	//err_msg("[%s:%d] get_multi_rec end!");	
    return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: get_stat_rec
 *          Desc: 统计查询执行函数
 *       Input: stQyeryInfo入参信息结构体指针 pDbNode数据库信息结构体
 *      Output: sRecInfo返回结果串 total记录总条数
 				ret_num 返回记录数 stAns返回结果集
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/

int get_stat_rec(ST_QUERYINFO stQyeryInfo, char* sRecInfo,  int *total
	, int  *ret_num, STDBInfo *pDbNode,  ST_PUB_ANS* stAns)
{	
	char sTmp[MAX_FLD_LENGTH], szFiledValue[MAX_FLD_LENGTH];
	unsigned long *lengths;
	int num_fields=0;
	int i;//循环
	char strRec[MAX_FLD_LENGTH*MAX_LINE_SIZE], strValue[MAX_FLD_LENGTH];
	char respathbuf[256];
	
	//取记录
    if (my_query_select(pDbNode, stQyeryInfo.sql_cmd, strlen(stQyeryInfo.sql_cmd))  !=  0)
	{
		strcpy(stAns->sResult, ERR_COMQ_DBSELECT);
		sprintf(stAns->szErrInfo, "sql select exec Wrong");	
		err_msg("[%s:%d] exec Wrong:%s \n",_FL_,mysql_error(pDbNode->sqlConn));
		return -2;
    }

	strcpy(respathbuf,"/outbuf/root");//TODO
	*ret_num = cq_sql_fetch_resultxml(respathbuf, pDbNode->sqlConn);
	
	*total = *ret_num;
	
	if(*ret_num == 0)
	{
		err_msg("[%s:%d] no record selecet",_FL_);
		return 0;
	}

	//err_msg("[%s:%d] get_stat_rec end!");	
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: do_query
 *          Desc: common query 查询主函数 查询并返回查询结果XML
 *       Input: 无 
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/

int do_query()
{
	ST_PUB_ANS stAns;
	int iResult = -1;
	int total = 0, ret_num = 0;
	char sRecInfo[1024*100];//TODO 先定这么大吧。
	char tmp[MAX_FLD_LENGTH]={0};

	STReqCmd* stReqCmd= NULL;	
	STDBInfo *pDbNode = NULL;
	ST_QUERYINFO stQyeryInfo;
	memset(&stQyeryInfo, 0, sizeof(stQyeryInfo));
	    
	//取条件  仅把字段串放到stQyeryInfo 还有一些固定入参
	if(get_query_info(&stQyeryInfo, &stAns) != 0)
	{  		
		goto ERROR;
	}
	//取sql模版
	stReqCmd = get_reqcmd_node(stQyeryInfo.reqid);
	if(stReqCmd == NULL)
	{
		strcpy(stAns.sResult, ERR_COMQ_GET_REQ);
		sprintf(stAns.szErrInfo, "No ReqCmd Temple to mate as reqid:%d",stQyeryInfo.reqid);
		err_msg("[%s:%d] No ReqCmd Temple to mate as reqid:%d\n",_FL_, stQyeryInfo.reqid);		
		goto ERROR;
	}

	//TODO 这个flag 应该不要作为入参
	stQyeryInfo.flag = stReqCmd->flag;
	if(stReqCmd->flag == 2 && (stQyeryInfo.limit == -1 || stQyeryInfo.offset == -1))
	{
		err_msg("[%s:%d] Param error: offset/limit is NULL or error",_FL_);
		sprintf(stAns.szErrInfo, "Param error: offset/limit is NULL or error\n");
		strcpy(stAns.sResult, ERR_COMQ_PARAM);
		goto ERROR;
	}

	//取数据库信息
	if((pDbNode = get_dbconn(stReqCmd->db_no)) == NULL)
	{
		strcpy(stAns.sResult, ERR_COMQ_GET_DBINFO);
		sprintf(stAns.szErrInfo, "can not find the db info as reqid:%d db_no:%d"
			,stQyeryInfo.reqid,stReqCmd->db_no);
		err_msg("[%s:%d] can not find the db info as reqid:%d db_no:%d\n",_FL_,stQyeryInfo.reqid, stReqCmd->db_no);		
		goto ERROR;
	}
	  
	//替换模版中的变量
	if(get_sql_cmd(&stQyeryInfo,  stReqCmd, &stAns) != 0)
	{
		err_msg("[%s:%d] GetSqlCmd error reqid:%d\n", _FL_,stQyeryInfo.reqid);
		goto ERROR;		
	}
	else
	{	
		err_msg("[%s:%d] GetSqlCmd error reqid:%d\n", _FL_,stQyeryInfo.flag);
		if(stQyeryInfo.flag == 1)//单笔
		{
			iResult = get_single_rec(stQyeryInfo,  sRecInfo, &total, &ret_num, pDbNode, &stAns);
		}
		else if(stQyeryInfo.flag == 2)//批量
		{
			iResult = get_multi_rec(stQyeryInfo, sRecInfo, &total, &ret_num, pDbNode, &stAns);
		}
		else if(stQyeryInfo.flag == 3)//统计
		{
			iResult = get_stat_rec(stQyeryInfo, sRecInfo, &total, &ret_num, pDbNode, &stAns);
		}
		else
		{
			iResult = atoi(ERR_COMQ_FLAG);
			strcpy(stAns.sResult, ERR_COMQ_FLAG);
			err_msg("[%s:%d] flag error:%d",_FL_,stQyeryInfo.flag);
			sprintf(stAns.szErrInfo, "flag error :%d", stQyeryInfo.flag);
		
		}
		//err_msg("[%s:%d] =====iResult:%d\n",  iResult);
		
		
		if(iResult != 0)
		{
			goto ERROR;
		}
		else
		{	
			//应该可略去
			strcpy(retsult_info.sResult,"0000");
   			strcpy(retsult_info.szErrInfo,"交易成功");
			return 0;
		}
		
	}
ERROR:
	
	strcpy(retsult_info.sResult,stAns.sResult);
   	strcpy(retsult_info.szErrInfo,stAns.szErrInfo);
	return atoi(stAns.sResult);
}

/*-----------------------------------------------------------------------
 * Function Name: do_query_nototal
 *          Desc: common query 查询主函数 查询并返回查询结果XML 
 *          Desc: 单笔交易跟do_query函数相同，批量交易不返回total
 *       Input: 无 
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int do_query_nototal()
{
	ST_PUB_ANS stAns;
	int iResult = -1;
	int total = 0, ret_num = 0;
	char sRecInfo[1024*100];//TODO 先定这么大吧。
	char tmp[MAX_FLD_LENGTH]={0};

	STReqCmd* stReqCmd= NULL;	
	STDBInfo *pDbNode = NULL;
	ST_QUERYINFO stQyeryInfo;
	memset(&stQyeryInfo, 0, sizeof(stQyeryInfo));
	    
	//取条件  仅把字段串放到stQyeryInfo 还有一些固定入参
	if(get_query_info(&stQyeryInfo, &stAns) != 0)
	{  		
		goto ERROR;
	}
	//取sql模版
	stReqCmd = get_reqcmd_node(stQyeryInfo.reqid);
	if(stReqCmd == NULL)
	{
		strcpy(stAns.sResult, ERR_COMQ_GET_REQ);
		sprintf(stAns.szErrInfo, "No ReqCmd Temple to mate as reqid:%d",stQyeryInfo.reqid);
		err_msg("[%s:%d] No ReqCmd Temple to mate as reqid:%d\n",_FL_,stQyeryInfo.reqid);		
		goto ERROR;
	}

	//TODO 这个flag 应该不要作为入参
	stQyeryInfo.flag = stReqCmd->flag;
	if(stReqCmd->flag == 2 && (stQyeryInfo.limit == -1 || stQyeryInfo.offset == -1))
	{
		err_msg("[%s:%d] Param error: offset/limit is NULL or error",_FL_);
		sprintf(stAns.szErrInfo, "Param error: offset/limit is NULL or error\n");
		strcpy(stAns.sResult, ERR_COMQ_PARAM);
		goto ERROR;
	}

	//取数据库信息
	if((pDbNode = get_dbconn(stReqCmd->db_no)) == NULL)
	{
		strcpy(stAns.sResult, ERR_COMQ_GET_DBINFO);
		sprintf(stAns.szErrInfo, "can not find the db info as reqid:%d db_no:%d"
			,stQyeryInfo.reqid,stReqCmd->db_no);
		err_msg("[%s:%d] can not find the db info as reqid:%d db_no:%d\n", _FL_,stQyeryInfo.reqid, stReqCmd->db_no);		
		goto ERROR;
	}
	  
	//替换模版中的变量
	if(get_sql_cmd(&stQyeryInfo,  stReqCmd, &stAns) != 0)
	{
		err_msg("[%s:%d] GetSqlCmd error reqid:%d\n",_FL_, stQyeryInfo.reqid);
		goto ERROR;		
	}
	else
	{	
		err_msg("[%s:%d] GetSqlCmd error reqid:%d\n",_FL_, stQyeryInfo.reqid);
		if(stQyeryInfo.flag == 1)//单笔
		{
			iResult = get_single_rec(stQyeryInfo,  sRecInfo, &total, &ret_num, pDbNode, &stAns);
		}
		else if(stQyeryInfo.flag == 2)//批量
		{
			iResult = get_multi_rec_nototal(stQyeryInfo, sRecInfo, &total, &ret_num, pDbNode, &stAns);
		}
		else if(stQyeryInfo.flag == 3)//统计
		{
			iResult = get_stat_rec(stQyeryInfo, sRecInfo, &total, &ret_num, pDbNode, &stAns);
		}
		else
		{
			iResult = atoi(ERR_COMQ_FLAG);
			strcpy(stAns.sResult, ERR_COMQ_FLAG);
			err_msg("[%s:%d] flag error:%d",_FL_,stQyeryInfo.flag);
			sprintf(stAns.szErrInfo, "flag error :%d", stQyeryInfo.flag);
		
		}
		//err_msg("[%s:%d] =====iResult:%d\n",  iResult);
		
		
		if(iResult != 0)
		{
			goto ERROR;
		}
		else
		{	
			//应该可略去
			strcpy(retsult_info.sResult,"0000");
   			strcpy(retsult_info.szErrInfo,"交易成功");
			return 0;
		}
		
	}
ERROR:
	
	strcpy(retsult_info.sResult,stAns.sResult);
   	strcpy(retsult_info.szErrInfo,stAns.szErrInfo);
	return atoi(stAns.sResult);
}



//获取结构信息(查询列表)
/*-----------------------------------------------------------------------
 * Function Name: get_query_info
 *          Desc: 从xml中获取入参信息(字段)
 *       Input: 无
 *      Output: stQyeryInfo 入参接收结构体 stAns返回结果信结构体
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/

int get_query_info(ST_QUERYINFO *stQyeryInfo, ST_PUB_ANS* stAns)
{
	char temValue[16];
	//先处理三个固定必传  TODO测试一下。空值 能不能通过判断是否纯数字
	if(adsxml_GetElement(g_xmlhandle,"/inbuf/root/reqid",temValue,sizeof(temValue)) == -1
		|| !ads_isnum(temValue))
	{
		err_msg("[%s:%d] Param error: reqid[%s] is NULL or err",_FL_, temValue);
		sprintf(stAns->szErrInfo, "Param error: reqid is NULL or error :%s\n", temValue);
		strcpy(stAns->sResult, ERR_COMQ_PARAM);
		return (-1);
	}
	err_msg("[%s:%d] debug reqid[%s]",_FL_, temValue);
	stQyeryInfo->reqid = atoi(temValue);

	if(adsxml_GetElement(g_xmlhandle,"/inbuf/root/offset",temValue,sizeof(temValue)) == -1
		|| !ads_isnum(temValue))
	{
		err_msg("[%s:%d] Param error: offset[%s] is NULL or err",_FL_, temValue);
		stQyeryInfo->offset = -1;
		//return (-1);
	}
	else
	{
		err_msg("[%s:%d] debug offset[%s]",_FL_, temValue);
		stQyeryInfo->offset = atoi(temValue);
	}

	if(adsxml_GetElement(g_xmlhandle,"/inbuf/root/limit",temValue,sizeof(temValue)) == -1
		|| !ads_isnum(temValue))
	{
		err_msg("[%s:%d] Param error: limit[%s] is NULL or err",_FL_, temValue);
		stQyeryInfo->limit = -1;
		//return (-1);
	}
	else
	{
		err_msg("[%s:%d] debug limit[%s]",_FL_, temValue);
		stQyeryInfo->limit = atoi(temValue);
	}

	//最少要传关键字段的
	if(adsxml_GetElement(g_xmlhandle,"/inbuf/root/fields",stQyeryInfo->fields,MAX_FLD_LENGTH+1) == -1
		|| '\0' == stQyeryInfo->fields[0])
	{
		err_msg("[%s:%d] Param error: fields is NULL or err:%s",_FL_, stQyeryInfo->fields);
		sprintf(stAns->szErrInfo, "Param error: fields is NULL or err\n");
		//stAns->sResult = ERR_COMQ_PARAM;
		strcpy(stAns->sResult, ERR_COMQ_PARAM);
		return (-1);
	}
	err_msg("[%s:%d] debug fields[%s]",_FL_, stQyeryInfo->fields);
	
	//err_msg("[%s:%d] get input params finish!");
	
	return 0;
}

//-------------


//SQL串转义
//static void escape_string(char *szStr, int len, int size)
/*-----------------------------------------------------------------------
 * Function Name: escape_string
 *          Desc: 字符串SQL 转义
 *       Input: szStr 源串 len串长度 size容串大小 
 *      Output: szStr  转义后的字符串
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/

void escape_string(char *szStr, int len, int size)
{
	char szTmp[len*2 + 1];
	memset(szTmp, 0, sizeof(szTmp));
	mysql_escape_string(szTmp, szStr, len);
	strncpy(szStr, szTmp, size);
	szStr[size] = '\0';
}


/*-----------------------------------------------------------------------
 * Function Name: list_connet_db
 *          Desc: 发起所有的数据库链接 并记入全局数据库信息结构体数组
 *       Input: 无 
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/

int list_connet_db()
{	
	int i;
	
	for(i = 0 ; i < MAX_DB_CONN; i++)
	{		
		if(DBList[i].db_no == -1)continue;//未配置
		
		err_msg("[%s:%d] db_list_connet db_no[%d]  ip[%s] user[%s] passwd[%s]",_FL_,
                 DBList[i].db_no,DBList[i].ip,DBList[i].user,DBList[i].password);
			
		DBList[i].sqlConn= (MYSQL *)malloc(sizeof(MYSQL));

		if (DBList[i].sqlConn == NULL)
		{
			err_msg("[%s:%d] retry to malloc memory!",_FL_);
			DBList[i].sqlConn= (MYSQL *)malloc(sizeof(MYSQL));
			
		}
		 
		mysql_init(DBList[i].sqlConn);
		
		if (DBList[i].sqlConn == NULL)
		{
			err_msg("[%s:%d] mysql init error:%s",_FL_,mysql_error(DBList[i].sqlConn));
			sigle_reconnet_db(&DBList[i]);
			continue;
			
		}
		
		mysql_options(DBList[i].sqlConn, MYSQL_OPT_CONNECT_TIMEOUT,  (char *)&iDbConnectTimeOut);
		if (!mysql_real_connect(DBList[i].sqlConn, DBList[i].ip,  DBList[i].user, 
			DBList[i].password, NULL,(unsigned int)DBList[i].port, NULL, 0))
		{
			err_msg("[%s:%d] cannot connect to the mysql_server:%s \n",_FL_, mysql_error(DBList[i].sqlConn));
			sigle_reconnet_db(&DBList[i]);
			continue;
		}

		if (mysql_set_character_set(DBList[i].sqlConn, "utf8") != 0)
    	{
        	err_msg("[%s:%d] cannot connect to the mysql_server:%s \n",_FL_, mysql_error(DBList[i].sqlConn));
			sigle_reconnet_db(&DBList[i]);
			continue;
    	}
	}
	
	err_msg("[%s:%d] dblist connnet finish!",_FL_);
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: sigle_reconnet_db
 *          Desc: 重新链接单个数据库链接
 *       Input: dbinfo 数据库信息结构体指针
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/

int sigle_reconnet_db(STDBInfo *dbinfo)
{	
	//TODO 先这样写着。回头测试优化成不用重新分配内存
	//close_one_db(dbinfo->sqlConn);
	
	err_msg("[%s:%d] db_re_connet db_no[%d]  ip[%s] user[%s] passwd[%s] ",_FL_,
        dbinfo->db_no,dbinfo->ip,dbinfo->user,dbinfo->password);
		
	//dbinfo->sqlConn= (MYSQL *)malloc(sizeof(MYSQL));
	 
	mysql_init(dbinfo->sqlConn);
	
	if (dbinfo->sqlConn == NULL)
	{
			
		err_msg("[%s:%d] mysql init error:%s",_FL_, mysql_error(dbinfo->sqlConn));
		return -1;
	}
	
	mysql_options(dbinfo->sqlConn, MYSQL_OPT_CONNECT_TIMEOUT,  (char *)&iDbConnectTimeOut);
	if (!mysql_real_connect(dbinfo->sqlConn, dbinfo->ip,  dbinfo->user, 
		dbinfo->password, NULL,(unsigned int)dbinfo->port, NULL, 0))
	{
	
			err_msg("[%s:%d] cannot connect to the mysql_server:%s \n",_FL_, mysql_error(dbinfo->sqlConn));
			return -1;
	}
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: list_close_alldb
 *          Desc: 释放所有数据库链接
 *       Input: 无
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int list_close_alldb()
{
	int i;
	for(i = 0 ; i < MAX_DB_CONN; i++)
	{
		//if(DBList[i].db_no == -1)continue;
		
		if (DBList[i].sqlConn)
		{
		
			mysql_close(DBList[i].sqlConn);
			free(DBList[i].sqlConn);
			DBList[i].sqlConn = NULL;
		}		
		
	}
	err_msg("[%s:%d] db list free end!",_FL_);
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: close_one_db
 *          Desc: 释放某个数据库链接
 *       Input: sqlConn 数据库链接句柄
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/

int close_one_db(MYSQL* sqlConn)
{
	if (sqlConn)
	{
		mysql_close(sqlConn);
		free(sqlConn);
		sqlConn = NULL;
	}
	err_msg("[%s:%d] close one db connet!",_FL_);
	return 0;
}



/*-----------------------------------------------------------------------
 * Function Name: ping_db
 *          Desc: 对数据库链接句柄发起ping检查是否通
 *       Input: sqlConn 数据库链接句柄
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/

int ping_db(MYSQL* sqlConn)
{
	err_msg("[%s:%d] ping db_conn",_FL_);
	if (mysql_ping(sqlConn)  !=  0 )
	{
			err_msg("[%s:%d] Mysql ping:%s\n",_FL_,mysql_error(sqlConn));
			return -1;
	}
	err_msg("[%s:%d] ping db succ!",_FL_);
	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: my_query_select
 *          Desc: 执行输入的SQL串 
 *       Input: mysql 数据库链接句柄 query SQL串 length SQL串长度
 *      Output: 无(实事上,SQL返回结果已存在)
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/

int my_query_select(STDBInfo *pDbNode, 
        const char *query, 
        unsigned int length)
{
	struct timeval start, end;
    int iCount = 0;
    adsbool bSuc = adsfalse;
	MYSQL* mysql = pDbNode->sqlConn;

	// 若处于断连状态，则进行重连
    if (!mysql)
    {
        err_msg("[%s:%d] [%s]",_FL_,"reconnect db...");
        if(sigle_reconnet_db(pDbNode) == -1)
    	{
			err_msg("[%s:%d] reconnect db fail",_FL_);
			return (-1);
    	}
    }

	//debug
	//err_msg("[%s:%d] SQL:%s",query);

	// 获取调用起始时间
    gettimeofday(&start, NULL);

	while(iCount < 2)//重试两次
	{
		iCount++;
		
	    if (mysql_real_query(mysql, query, length)  ==  0 )
		{
			bSuc = adstrue;
			break;
		}
		
		err_msg("[%s:%d] exec error:%s\t%s \n",_FL_,query, mysql_error(mysql));
		if ( mysql_errno(mysql) == CR_SERVER_LOST || mysql_errno(mysql) == CR_SERVER_GONE_ERROR)
		{
			err_msg("[%s:%d] sql exce fail retry to connect db...",_FL_);
			sigle_reconnet_db(pDbNode);			
		}

	}

	// 获取调用结束时间
    gettimeofday(&end, NULL);

	// 记录日志
    err_msg("[%s:%d] sql[%dms[%s]",_FL_,
            (end.tv_sec - start.tv_sec) * 1000 + (end.tv_usec - start.tv_usec) / 1000, query);
	if(bSuc == adsfalse)
	{
		err_msg("[%s:%d] sql exec fail return -1",_FL_);
		return (-1);
	}
	return 0;

}

/*-----------------------------------------------------------------------
 * Function Name: get_dbconn
 *          Desc: 查换对应数据库信息结构体
 *       Input: db_no 值于间 0-99
 *      Output: 无
 *      Return: 成功返回节点指针 失败返回NULL
 *-----------------------------------------------------------------------*/

STDBInfo* get_dbconn(int db_no)
{
	//err_msg("[%s:%d] get_dbconn  db_no=%d ",db_no);
	//DBList[].db_no 为 -1 证明没有配置
	if(db_no < MAX_DB_CONN && db_no >= 0 && DBList[db_no].db_no != -1)
		return  &DBList[db_no];
	else
		return NULL;
}


/*-----------------------------------------------------------------------
 * Function Name: get_dbinfo_list
 *          Desc: 从xml获取数据库信息记入数据库信息结构体数组
 *       Input: db.xml路径
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/

int get_dbinfo_list(char *dbxml_path)
{
	//---
	//DBCount = 0;
	char tmp_value[128];
	HXMLTREE hxml;
	char filename[256];//XML文件路径
	char xmlpath[256];//节点路径
	int i;//仅用于各种循环临时计数
	int tmp_iSize;//仅用于临时记录sizeof()
	int tmp_dbno;
	

	//---------
	memset(filename, 0x00, sizeof(filename));
	strcpy(filename,dbxml_path);
	strcat(filename,"/db.xml");
	err_msg("[%s:%d] xml path:%s",_FL_,filename);
	hxml = adsxml_CreateXMLFromFile_EnCode(filename,"gb2312");
	//debuglog
	err_msg("[%s:%d] debuglog_hxml:[%ld]",_FL_,hxml);
	
	if(hxml == -1)//打开失败
	{
		err_msg("[%s:%d] Open DB.XML fail!",_FL_);
		sprintf(retsult_info.szErrInfo, "Open file fail:%s\n", filename);
		strcpy(retsult_info.sResult, ERR_INI_OPEN_XML);
		return (-1);
	}
	
	tmp_iSize = sizeof(tmp_value);

	//get all nodes
	for(i = 0 ; i < MAX_DB_CONN; i++)
	{
		memset(&DBList[i], 0x00, sizeof(DBList[i]) );
		DBList[i].db_no = -1;//置-1作无用标志
	}

	//循环读取所有db节点。从1开始
	i = 1;
	memset(xmlpath,0x00,sizeof(xmlpath));
	sprintf(xmlpath,"/db|%d",i);
	while(adsxml_GetElement(hxml,xmlpath,tmp_value,tmp_iSize) != -1 )
	{	
		tmp_dbno = -1;
		
		memset(xmlpath,0x00,sizeof(xmlpath));
		sprintf(xmlpath,"/db|%d/no",i);
		if(adsxml_GetElement(hxml,xmlpath,tmp_value,tmp_iSize) == -1
			||!ads_isnum(tmp_value))
		{
			adsxml_Destroy(hxml);
			err_msg("[%s:%d] Get [%s]'s node[%d]:no fail! Pls check it out!", _FL_,filename,i);
			sprintf(retsult_info.szErrInfo, "node[%d]'s db_no err!path:%s\n", i, filename);
			strcpy(retsult_info.sResult, ERR_INI_DB_NO);
			return (-1);
		}
		tmp_dbno = atoi(tmp_value);

		//适当验证 保证有用的DB节点的db_no都是正确的
		if(tmp_dbno < 0 || tmp_dbno > 99)
		{
			adsxml_Destroy(hxml);
			err_msg("[%s:%d] db_no[%d] must be between 0-99!",_FL_,tmp_dbno);
			sprintf(retsult_info.szErrInfo, "node[%d]'s db_no[%d] err!not between 0-99\n", i, tmp_dbno);
			strcpy(retsult_info.sResult, ERR_INI_DB_NO);
			return (-1);
		}
		if(tmp_dbno == DBList[tmp_dbno].db_no)
		{
			adsxml_Destroy(hxml);
			err_msg("[%s:%d] db_no[%d] must be different with others!",_FL_,tmp_dbno);
			sprintf(retsult_info.szErrInfo, "node[%d]'s db_no[%d] must be different with others\n", i, tmp_dbno);
			strcpy(retsult_info.sResult, ERR_INI_DB_NO);
			return (-1);	
		}
		DBList[tmp_dbno].db_no = tmp_dbno;

		memset(xmlpath,0x00,sizeof(xmlpath));
		sprintf(xmlpath,"/db|%d/ip",i);
		if(adsxml_GetElement(hxml,xmlpath,DBList[tmp_dbno].ip,sizeof(DBList[tmp_dbno].ip)) == -1
			||'\0' == DBList[tmp_dbno].ip[0])
		{
			adsxml_Destroy(hxml);
			err_msg("[%s:%d] Get [%s]'s node[%d] db_no[%d]:ip fail! Pls check it out!", _FL_,filename,i,tmp_dbno);
			sprintf(retsult_info.szErrInfo, "node[%d]'s db_no[%d] get ip fail\n", i, tmp_dbno);
			strcpy(retsult_info.sResult, ERR_INI_IP);
			return (-1);
		}
		err_msg("[%s:%d] db[%d],ip[%s]",_FL_,tmp_dbno,DBList[tmp_dbno].ip);

		memset(xmlpath,0x00,sizeof(xmlpath));
		sprintf(xmlpath,"/db|%d/port",i);
		if(adsxml_GetElement(hxml,xmlpath,tmp_value,tmp_iSize) == -1
			||!ads_isnum(tmp_value))
		{
			adsxml_Destroy(hxml);
			err_msg("[%s:%d] Get [%s]'s node[%d] db_no[%d]:port fail! Pls check it out!", _FL_,filename,i,tmp_dbno);
			sprintf(retsult_info.szErrInfo, "node[%d]'s db_no[%d] get port fail\n", i, tmp_dbno);
			strcpy(retsult_info.sResult, ERR_INI_PORT);
			return (-1);
		}
		DBList[tmp_dbno].port = atoi(tmp_value);

		memset(xmlpath,0x00,sizeof(xmlpath));
		sprintf(xmlpath,"/db|%d/user",i);
		if(adsxml_GetElement(hxml,xmlpath,DBList[tmp_dbno].user,sizeof(DBList[tmp_dbno].user)) == -1
			||'\0' == DBList[tmp_dbno].user[0])
		{
			adsxml_Destroy(hxml);
			err_msg("[%s:%d] Get [%s]'s node[%d] db_no[%d]:user fail! Pls check it out!", _FL_,filename,i,tmp_dbno);
			sprintf(retsult_info.szErrInfo, "node[%d]'s db_no[%d] get user fail\n", i, tmp_dbno);
			strcpy(retsult_info.sResult, ERR_INI_USER);
			return (-1);
		}

		memset(xmlpath,0x00,sizeof(xmlpath));
		sprintf(xmlpath,"/db|%d/password",i);
		if(adsxml_GetElement(hxml,xmlpath,DBList[tmp_dbno].password,sizeof(DBList[tmp_dbno].password)) == -1
			||'\0' == DBList[tmp_dbno].password[0])
		{
			adsxml_Destroy(hxml);
			err_msg("[%s:%d] Get [%s]'s node[%d] db_no[%d]:password fail! Pls check it out!", _FL_,filename,i,tmp_dbno);
			sprintf(retsult_info.szErrInfo, "node[%d]'s db_no[%d] get password fail\n", i, tmp_dbno);
			strcpy(retsult_info.sResult, ERR_INI_PASSWORD);
			return (-1);
		}

		memset(xmlpath,0x00,sizeof(xmlpath));
		sprintf(xmlpath,"/db|%d/charset",i);
		if(adsxml_GetElement(hxml,xmlpath,DBList[tmp_dbno].charset,sizeof(DBList[tmp_dbno].charset)) == -1
			||'\0' == DBList[tmp_dbno].charset[0])
		{
			//给默认值 utf8
			strcpy(DBList[tmp_dbno].charset, "utf8");
		}

		//下一个db节点
		i++;
		memset(xmlpath,0x00,sizeof(xmlpath));
		sprintf(xmlpath,"/db|%d",i);
	}
	adsxml_Destroy(hxml);
	err_msg("[%s:%d] dblist ini finish! total db node:%d",_FL_,i-1);

	if(i == 1)
    {   
        err_msg("[%s:%d] The file:[%s] has no node:db! " ,_FL_,filename);
		sprintf(retsult_info.szErrInfo, "The file:[%s] has no node:db!!"
				,filename);
		strcpy(retsult_info.sResult, ERR_INI_NONODE);
        return (-1);
    }

	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: get_req_cmd_list
 *          Desc: 从xml中获取模板信息并记入链表
 *       Input: reqcmdpath  ../**.xml 完整文件路径
 *      Output: 无
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/

int get_req_cmd_list(char* reqcmdpath)
{
	//---
	int req_count = 0;
	char tmp_value[10240];//TODO
	HXMLTREE hxml;
	char filename[256];//XML路径
	char xmlpath[256];//节点路径
	int i;//仅用于各种循环临时计数
	int tmp_iSize;//仅用于临时记录sizeof()

	//---------
	memset(filename, 0x00, sizeof(filename));
	strcpy(filename,reqcmdpath);
	err_msg("[%s:%d] xml path:%s",_FL_,filename);
	hxml = adsxml_CreateXMLFromFile_EnCode(filename,"gb2312");

	if(hxml == -1)
	{
		err_msg("[%s:%d] Open %s fail!",_FL_,filename);
		sprintf(retsult_info.szErrInfo, "Open file fail:%s\n", filename);
		strcpy(retsult_info.sResult, ERR_INI_OPEN_XML);
		return (-1);
	}

	tmp_iSize = sizeof(tmp_value);
	memset(tmp_value, 0x00, tmp_iSize);

	/*
	//循环读取所有moddle节点。从1开始
	ReqCmdNode **pReq_add;
	pReq_add = &HeadReqCmdNode;
	*/
	
	i = 1;
	memset(xmlpath,0x00,sizeof(xmlpath));
    sprintf(xmlpath,"/request|%d",i);
	while(adsxml_GetElement(hxml,xmlpath,tmp_value,tmp_iSize) != -1 )
	{	
		int tmp_reqid = -1;

		/*
		*pReq_add = add_reqcmd_node();//ReqCmdList
		if(*pReq_add == NULL)
		{	
			//TODO 返回结果
			err_msg("[%s:%d] Fail to get ReqCmdNode memery",_FL_);
			return (-1);
		}
		
		STReqCmd *ptmpStreqcmd = &((*pReq_add) ->reqCmdInfo);
		//指向next指针
		pReq_add = &((*pReq_add)->next);
		*/
		
		char temSql[MAX_SQLCMD_LENGTH];
		char *p = NULL;
		char *p2 = NULL;
	
		memset(xmlpath,0x00,sizeof(xmlpath));
		sprintf(xmlpath,"/request|%d/reqid",i);
		if(adsxml_GetElement(hxml,xmlpath,tmp_value,tmp_iSize) == -1
			,!ads_isnum(tmp_value))
		{
			//adsxml_Destroy(hxml);
			err_msg("[%s:%d] Get [%s]'s /request node[%d]:reqid fail! Pls check it out!", _FL_,filename,i);
			sprintf(retsult_info.szErrInfo, "Get [%s]'s /request node[%d]:reqid fail! Pls check it out!"
					, filename,i);
			strcpy(retsult_info.sResult, ERR_INI_REQID);
			//return (-1);
			goto NEXT;
		}
		tmp_reqid = atoi(tmp_value);

		if(tmp_reqid < 0 || tmp_reqid > MAX_REQCMD)
		{
			//adsxml_Destroy(hxml);
			err_msg("[%s:%d] node[%d] wrong reqid[%d] value must between 0 - %d" ,_FL_,i,tmp_reqid,MAX_REQCMD);	
			sprintf(retsult_info.szErrInfo, "node[%d] wrong reqid[%d] value must between 0 - %d"
				,i,tmp_reqid,MAX_REQCMD);
			strcpy(retsult_info.sResult, ERR_INI_REQID);
			//return (-1);	
			goto NEXT;
		}

		if(ReqCmdList[tmp_reqid] != NULL)//不为空证明有相同的reqid
		{
		
			//adsxml_Destroy(hxml);
			err_msg("[%s:%d] node[%d] reqid[%d] must be difference with others" ,_FL_,i,tmp_reqid);
			sprintf(retsult_info.szErrInfo, "node[%d] reqid[%d] must be difference with others"
				,i,tmp_reqid);
			strcpy(retsult_info.sResult, ERR_INI_REQID);
			//return (-1);
			goto NEXT;

		}

		ReqCmdList[tmp_reqid] = add_reqcmd_node();
		if(ReqCmdList[tmp_reqid] == NULL)
		{
			//adsxml_Destroy(hxml);
			err_msg("[%s:%d] add new reqcmdlist node fail!!",_FL_);
			sprintf(retsult_info.szErrInfo, "reqid[%d] add new reqcmdlist node fail!"
				,tmp_reqid);
			strcpy(retsult_info.sResult, ERR_INI_REQCMDNODE);
			//return (-1);
			goto NEXT;
		}
		ReqCmdList[tmp_reqid]->reqid = tmp_reqid;

		memset(xmlpath,0x00,sizeof(xmlpath));
		sprintf(xmlpath,"/request|%d/flag",i);
		if(adsxml_GetElement(hxml,xmlpath,tmp_value,tmp_iSize) == -1
			||!ads_isnum(tmp_value))
		{
			//adsxml_Destroy(hxml);
			err_msg("[%s:%d] Get [%s]'s /request reqid[%d]:flag fail! Pls check it out!", _FL_,filename,ReqCmdList[tmp_reqid]->reqid);
			sprintf(retsult_info.szErrInfo, "get reqid[%d]:flag fail! Pls check it out!"
				,tmp_reqid);
			strcpy(retsult_info.sResult, ERR_INI_FLAG);
			//return (-1);
			ReqCmdList[tmp_reqid]->reqid = -1; //置-1视节点配置有问题
			goto NEXT;
		}
		ReqCmdList[tmp_reqid]->flag = atoi(tmp_value);

		if(ReqCmdList[tmp_reqid]->flag < 1 || ReqCmdList[tmp_reqid]->flag > 3)
		{
			//adsxml_Destroy(hxml);
			err_msg("[%s:%d] flag must be between 1-3 reqid:%d",_FL_,ReqCmdList[tmp_reqid]->reqid );
			sprintf(retsult_info.szErrInfo, "flag must be between 1-3 reqid:%d!"
				,tmp_reqid);
			strcpy(retsult_info.sResult, ERR_INI_FLAG);
			//return (-1);
			ReqCmdList[tmp_reqid]->reqid = -1; //置-1视节点配置有问题
			goto NEXT;
		}

		memset(xmlpath,0x00,sizeof(xmlpath));
		sprintf(xmlpath,"/request|%d/db_no",i);
		if(adsxml_GetElement(hxml,xmlpath,tmp_value,tmp_iSize) == -1
			||!ads_isnum(tmp_value))
		{
			//adsxml_Destroy(hxml);
			err_msg("[%s:%d] Get [%s]'s /request reqid[%d]:db_no fail! Pls check it out!",_FL_,
                     filename,ReqCmdList[tmp_reqid]->reqid );
			sprintf(retsult_info.szErrInfo, "reqid[%d]:db_no fail! Pls check it out!"
				,tmp_reqid);
			strcpy(retsult_info.sResult, ERR_INI_DB_NO);
			//return (-1);
			ReqCmdList[tmp_reqid]->reqid = -1; //置-1视节点配置有问题
			goto NEXT;
		}
		ReqCmdList[tmp_reqid]->db_no = atoi(tmp_value);

		if(ReqCmdList[tmp_reqid]->db_no< 0 || ReqCmdList[tmp_reqid]->db_no > 99)
		{
			//adsxml_Destroy(hxml);
			err_msg("[%s:%d] db_no must be between 0-99 reqid:%d",_FL_,ReqCmdList[tmp_reqid]->reqid );
			sprintf(retsult_info.szErrInfo, "db_no must be between 0-99 reqid:%d",tmp_reqid);
			strcpy(retsult_info.sResult, ERR_INI_DB_NO);
			//return (-1);
			ReqCmdList[tmp_reqid]->reqid = -1; //置-1视节点配置有问题
			goto NEXT;
		}

		if(get_dbconn(ReqCmdList[tmp_reqid]->db_no) == NULL)
		{
			//adsxml_Destroy(hxml);
			err_msg("[%s:%d] db_no[%d] node unconfig in db.xml... reqid:%d",_FL_,
                     ReqCmdList[tmp_reqid]->db_no,ReqCmdList[tmp_reqid]->reqid );
			sprintf(retsult_info.szErrInfo, "db_no[%d] node unconfig in db.xml... reqid:%d"
				,ReqCmdList[tmp_reqid]->db_no,tmp_reqid);
			strcpy(retsult_info.sResult, ERR_INI_DB_NO);
			//return (-1);
			ReqCmdList[tmp_reqid]->reqid = -1; //置-1视节点配置有问题
			goto NEXT;
		}

		memset(xmlpath,0x00,sizeof(xmlpath));
		sprintf(xmlpath,"/request|%d/db_type",i);
		if(adsxml_GetElement(hxml,xmlpath,tmp_value,tmp_iSize) == -1
			||!ads_isnum(tmp_value))
		{
			//adsxml_Destroy(hxml);
			err_msg("[%s:%d] Get [%s]'s /request reqid[%d]:db_type fail! Pls check it out!",_FL_,
                     filename,ReqCmdList[tmp_reqid]->reqid );
			sprintf(retsult_info.szErrInfo, "reqid[%d]:db_type fail! Pls check it out!"
				,tmp_reqid);
			strcpy(retsult_info.sResult, ERR_INI_DB_TYPE);
			//return (-1);
			ReqCmdList[tmp_reqid]->reqid = -1; //置-1视节点配置有问题
			goto NEXT;
		}
		ReqCmdList[tmp_reqid]->db_type = atoi(tmp_value);

		if(ReqCmdList[tmp_reqid]->db_type< 0 || ReqCmdList[tmp_reqid]->db_type> 3)
		{
			//adsxml_Destroy(hxml);
			err_msg("[%s:%d] db_type must be between 0-3 reqid[%d] db_type:%d",_FL_,
					ReqCmdList[tmp_reqid]->reqid,ReqCmdList[tmp_reqid]->db_type);
			sprintf(retsult_info.szErrInfo, "db_type must be between 0-3 reqid[%d] db_type:%d!"
				,tmp_reqid,ReqCmdList[tmp_reqid]->db_type);
			strcpy(retsult_info.sResult, ERR_INI_DB_TYPE);
			//return (-1);
			ReqCmdList[tmp_reqid]->reqid = -1; //置-1视节点配置有问题
			goto NEXT;
		}
		
		memset(xmlpath,0x00,sizeof(xmlpath));
		sprintf(xmlpath,"/request|%d/db_field",i);
		if(adsxml_GetElement(hxml,xmlpath,ReqCmdList[tmp_reqid]->db_field,sizeof(ReqCmdList[tmp_reqid]->db_field)) == -1
			||'\0' == ReqCmdList[tmp_reqid]->db_field[0])
		{
			//adsxml_Destroy(hxml);
			err_msg("[%s:%d] Get [%s]'s /request reqid[%d]:db_field fail! Pls check it out!",_FL_,
                     filename,ReqCmdList[tmp_reqid]->reqid );
			sprintf(retsult_info.szErrInfo, "reqid[%d]:db_field fail! Pls check it out!!"
				,tmp_reqid);
			strcpy(retsult_info.sResult, ERR_INI_DB_FIELD);
			//return (-1);
			ReqCmdList[tmp_reqid]->reqid = -1; //置-1视节点配置有问题
			goto NEXT;
		}

		memset(xmlpath,0x00,sizeof(xmlpath));
		sprintf(xmlpath,"/request|%d/sql",i);
		if(adsxml_GetElement(hxml,xmlpath,temSql,sizeof(temSql)) == -1
			||'\0' == temSql[0])
		{
			//adsxml_Destroy(hxml);
			err_msg("[%s:%d] Get [%s]'s /request reqid[%d]:sql fail! Pls check it out!",_FL_,
                     filename,ReqCmdList[tmp_reqid]->reqid );
			sprintf(retsult_info.szErrInfo, "reqid[%d]:sql fail! Pls check it out!!"
				,tmp_reqid);
			strcpy(retsult_info.sResult, ERR_INI_SQL);
			//return (-1);
			ReqCmdList[tmp_reqid]->reqid = -1; //置-1视节点配置有问题
			goto NEXT;
		}

		int line = 0; 
		p = strstr(temSql, "\\");
		p2= temSql;
	
		while (p)
		{
			strncpy(ReqCmdList[tmp_reqid]->sReqSQL[line], p2, p - p2);		
			line++;
			p2 = p + 1;
			
			p = strstr(p+1, "\\");
		}
		//ReqCmdList[tmp_reqid]->sReqSQL[line][0] = '\0';


		NEXT:
		//设置下一个节点
		i++;
		req_count++;

		memset(xmlpath,0x00,sizeof(xmlpath));
    	sprintf(xmlpath,"/request|%d",i);

	}
	
	if(req_count < 1)
    {   
        adsxml_Destroy(hxml);
        err_msg("[%s:%d] The file:[%s] has no node:request! ",_FL_,filename);
		sprintf(retsult_info.szErrInfo, "The file:[%s] has no node:request!!"
				,filename);
		strcpy(retsult_info.sResult, ERR_INI_NONODE);
        //return (-1);
    }
	adsxml_Destroy(hxml);
	err_msg("[%s:%d] reqcmd list ini finish! total node:%d",_FL_,req_count);

	return 0;
}


/*-----------------------------------------------------------------------
 * Function Name: get_reqcmd_node
 *          Desc: 从连表中查找对应的模板信息节点并返回模板信息结构体
 *       Input: reqid 模板id
 *      Output: 无
 *      Return: 成功返回模板信息结构体指针 失败返回NULL
 *-----------------------------------------------------------------------*/

STReqCmd* get_reqcmd_node(int reqid )
{
	
	if(reqid < MAX_REQCMD && reqid >= 0 && NULL != ReqCmdList[reqid])
	{
		if(ReqCmdList[reqid]->reqid == -1)
		{
			err_msg("[%s:%d] reqid[%d]'s conf node must be sth wrong in it!",_FL_,reqid);
			return NULL;
		}
		//err_msg("[%s:%d] Find ReqCmdNode!");
		return ReqCmdList[reqid];
	}
	return NULL;
	
}

//新增节点
/*-----------------------------------------------------------------------
 * Function Name: add_reqcmd_node
 *          Desc: 新增一个模板信息节点空间
 *       Input: 无 
 *      Output: 无
 *      Return: 成功返回节点指针 失败返回NULL
 *-----------------------------------------------------------------------*/
STReqCmd* add_reqcmd_node()
{
	STReqCmd *p =(STReqCmd *)malloc(sizeof(STReqCmd)); 

	memset(p, 0x00, sizeof(STReqCmd));
	if(p == NULL)
	{
		return NULL;
	}

	return p;

}

//释放所有节点
/*-----------------------------------------------------------------------
 * Function Name: free_reqcmd_nodelist
 *          Desc: 释放所有模板信息数组指向的空间
 *       Input: 无
 *      Output: 无
 *      Return: 无
 *-----------------------------------------------------------------------*/
void free_reqcmd_nodelist()
{
	int free_count = 0;
	int i = 0;
	while(i < MAX_REQCMD)
	{
		if(ReqCmdList[i] != NULL)
		{
			free_count++;
			free(ReqCmdList[i]);
			ReqCmdList[i] = NULL;
		}
		i++;
	}
	err_msg("[%s:%d] free reqcmd [%d] nodes end!",_FL_,free_count);
}

/*-----------------------------------------------------------------------
 * Function Name: cq_sql_fetch_resultxml
 *          Desc: 取数据库查询结果数据，并写入xml路径中。
 *                执行此函数前，先调用my_query_select(sqlconn, sql, strlen(sql))。
 *                支持多笔查询，如传入/root/db 则分别写入/root/db1~dbn中
 *                最大查询数不能超过MaxRetRow定义值(在db.xml里配置)
 *         Input: path 传入的xml路径
 *        Return: 成功返回查询返回记录数 >= 0，-1失败
 *-----------------------------------------------------------------------*/
int cq_sql_fetch_resultxml(char *path, MYSQL* sqlConn)
{
    int iNumberFields;
    int sql_num;
    int i,j;
    unsigned long *lengths;
    char xmlpath[512];
    char tmpbuf[20];

    MYSQL_RES* pRes;
    MYSQL_ROW sql_row;
    MYSQL_FIELD * pField;

    if( path[0] != '/' )
    {
        err_msg("[%s:%d] [%s] ", _FL_,"输入path参数不对");
        return(-1);
    }

    pRes = mysql_store_result(sqlConn);
    if (pRes == NULL)
    {
        err_msg("[%s:%d] %s",_FL_,"查询结果没数据");
        return(-1);
    }
	sql_num = 0;
    sql_num = mysql_num_rows(pRes);

	sprintf(tmpbuf,"%d",sql_num);
    snprintf(xmlpath,sizeof(xmlpath),"%s/ret_num",path);
    adsxml_SetElement(g_xmlhandle,xmlpath,tmpbuf);

    if (sql_num == 0)
    {
        mysql_free_result(pRes);
        err_msg("[%s:%d] 取查询结果行数为[%d]",_FL_,sql_num);
        return(sql_num);
    }
    if (sql_num > MaxRetRow)
    {
        mysql_free_result(pRes);
        err_msg("[%s:%d] 取查询结果行数[%d]大于最大数[%d]",_FL_,sql_num,MaxRetRow);
        return(-1);
    }
	
	/*
    sprintf(tmpbuf,"%d",sql_num);
    snprintf(xmlpath,sizeof(xmlpath),"%s/ret_num",path);
    adsxml_SetElement(g_xmlhandle,xmlpath,tmpbuf);
	*/
    lengths = mysql_fetch_lengths(pRes);
    iNumberFields = mysql_num_fields(pRes);
    pField = mysql_fetch_fields(pRes);

    j=0;
    while(sql_row = mysql_fetch_row(pRes))
    {
        ++j;
        for (i = 0; i < iNumberFields; i++)
        {
            memset(xmlpath,0x00,sizeof(xmlpath));

            snprintf(xmlpath,sizeof(xmlpath),"%s/record|%d/%s",path,j,pField[i].name);
			//err_msg("[%s:%d] xmlpath:%s",_FL_,xmlpath);//debug -- JiaYeHui
			//err_msg("[%s:%d] row info:%s",_FL_,adssql_valistr(sql_row[i]));//debug
            if(adsxml_SetElement(g_xmlhandle,xmlpath,adssql_valistr(sql_row[i])) == -1)
            {
                mysql_free_result(pRes);
                err_msg("[%s:%d] 设置xml数据失败[%s][%s]",_FL_,xmlpath,adssql_valistr(sql_row[i]));
                return(-1);
            }
        }
    }

    mysql_free_result(pRes);

    return(sql_num);
}

/*-----------------------------------------------------------------------
 * Function Name: common_query_free
 *          Desc: 释放common_query环境资源
 *         Input: 
 *        Return: 成功返回 0，失败返回其它
 *-----------------------------------------------------------------------*/

int common_query_free()
{	
	err_msg("[%s:%d] common_query_free...",_FL_);
	list_close_alldb();
	free_reqcmd_nodelist();
	return 0;
}

/*-----------------------------------------------------------------------
 * Function Name: common_query_init
 *          Desc: 读取common_query.cfg初始化common_query环境
 *         Input: 
 *        Return: 成功返回 0，失败返回其它
 *-----------------------------------------------------------------------*/

int common_query_init()
{
	FILE * fp;
    char buffer[256];
	char conf_path[256];
	char cmd_file[2560];
	char* p = NULL;	
	char* szTemp = NULL;
	char tmpReqcmdpath[256];
	int sign = 0;
	char tmp_cmd_file[256];
	int i;
	
	err_msg("[%s:%d] common_query_init...",_FL_);

    sprintf(buffer,"%s/etc/common_query.cfg",getenv("WORKDIR"));//TODO
	
	/* 打开参数文件 */
	if((fp=fopen(buffer,"r")) == NULL)
	{
		fprintf(stderr,"[%s:%d] Cann't open the %s!\n",_FL_,buffer);
		sprintf(retsult_info.szErrInfo, "Cann't open the %s!\n", buffer);
		strcpy(retsult_info.sResult, ERR_INI_CFG);
		return -1;
	}

	memset(cmd_file, 0x00, sizeof(cmd_file));
	/* 读入参数 */
    while(fgets(buffer,256,fp) != NULL)
    {
        if(buffer[0]=='#'||buffer[0]==' '||buffer[0]=='\n')
            continue;

        if(memcmp(buffer,"CONF_PATH",9) == 0)
        {
            sscanf(buffer,"%*s %s",conf_path);
			//err_msg("[%s:%d] conf_path:%s",conf_path);
			continue;
        }
		
        if(memcmp(buffer,"CMD_FILE",8) == 0)
        {
            sscanf(buffer,"%*s %s",tmp_cmd_file);			
			//err_msg("[%s:%d] tmp_cmd_file:%s",tmp_cmd_file);
			if(sign == 0)//找到首条记录
			{
				strcpy(cmd_file,tmp_cmd_file);
				sign = 1;
				continue;
			}
			
			strcat(cmd_file,",");
			strcat(cmd_file,tmp_cmd_file);
			
        }
		
        if(memcmp(buffer,"MAX_TOTAL_RAW",13) == 0)
        {
            sscanf(buffer,"%*s %d",&MaxTotalRow);	
			//err_msg("[%s:%d] MaxTotalRow:%d",MaxTotalRow);		
			continue;
        }
		
        if(memcmp(buffer,"MAX_RET_ROW",11) == 0)
        {
            sscanf(buffer,"%*s %d",&MaxRetRow);
			//err_msg("[%s:%d] MaxRetRow:%d",MaxRetRow);		
			continue;
        }
    }
	
    fclose(fp);

	//对配置文件进行验证
	if(MaxTotalRow <= 0)
	{
		err_msg("[%s:%d] MaxTotalRow value err!",_FL_);
		sprintf(retsult_info.szErrInfo, "MaxTotalRow[%d] value err!", MaxTotalRow);
		strcpy(retsult_info.sResult, ERR_INI_MAXTOTALROW);
		return (-1);

	}

	if(MaxRetRow <= 0 || MaxRetRow > MaxTotalRow)
	{
		err_msg("[%s:%d] MaxRetRow value err!",_FL_);
		sprintf(retsult_info.szErrInfo, "MaxTotalRow[%d] value err!", MaxRetRow);
		strcpy(retsult_info.sResult, ERR_INI_MAXRETROW);
		return (-1);

	}

	if(sign == 0)//说明没有找到CMD_FILE
	{
		err_msg("[%s:%d] CMD_FILE lost",_FL_);
		strcpy(retsult_info.szErrInfo, "CMD_FILE lost!");
		strcpy(retsult_info.sResult, ERR_INI_MAXRETROW);
		return (-1);
	}
		

	//必须先读取db.xml配置
	if(get_dbinfo_list(conf_path) != 0)
	{
		err_msg("[%s:%d] read db.xml fail! check path or db.xml",_FL_);
		return (-1);
	}

	i = 0;
	while(i < MAX_REQCMD)//在初始化前先置NULL
	{
		ReqCmdList[i] = NULL;
		i++;
	}

	sign = 0;
	strcat(conf_path,"/");
	szTemp = strtok(cmd_file, ",");	
	while (szTemp)
	{	
	
		memset(tmpReqcmdpath, 0x00, sizeof(tmpReqcmdpath));
		strcpy(tmpReqcmdpath,conf_path);
		strcat(tmpReqcmdpath,szTemp);
		//err_msg("[%s:%d] read reqcmd path:%s",tmpReqcmdpath);
		if(0 == get_req_cmd_list(tmpReqcmdpath))
		{
			sign = 1;
			//free_reqcmd_nodelist();
		}
		szTemp = strtok(NULL, ","); 	
	}

	if(sign== 0)
	{	
		err_msg("[%s:%d] can not find the modle xml file",_FL_);
		strcpy(retsult_info.szErrInfo, "can not find the modle xml file");
		strcpy(retsult_info.sResult, ERR_INI_NO_MODLEFILE);
		return (-1);
	}

	list_connet_db();
}

