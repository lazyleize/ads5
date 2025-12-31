#include "comm_db_struct.h"

int DbsAuthUserVericode(int opr, char** userVericode)
{
	char sql[20480];
	int iRet;
    struct ST_AUTH_USER_VERICODE stUserVericode;
	
	memset(sql, 0x00, sizeof(sql));
	memset(stUserVericode, 0x00, sizeof(stUserVericode));
	memcpy(stUserVericode,userVericode, sizeof(stUserVericode));
	
	switch(opr){
		case SELECT1 :
		 snprintf(sql,sizeof(sql),"SELECT Fuid,Fverify_code,Fstate,Flast_fail_num " \
                        "FROM adsdb5.t_auth_user_vericode " \
                        "WHERE Fmobile = \'%s\' ",stUserVericode.sMobile);
		
		 if(adssql_query(sql,strlen(sql))==-1){
				 return (-1);
		 }
		
		break;

	}		
	memcpy(userVericode, stUserVericode, sizeof(stUserVericode));	
	return 0;
}	
