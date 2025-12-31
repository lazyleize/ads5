#ifndef    _FN_ALL_H_
#define    _FN_ALL_H_

#define F_SET_ERRCODE(CODEBUF)  strcpy(g_hostio.pub_errcode,CODEBUF)
#define F_SET_ERRMSG(MSGBUF)    strcpy(g_hostio.pub_errmsg,MSGBUF)
#define F_CLR_MEM(NAMEBUF)       memset( NAMEBUF , 0x00 , sizeof(NAMEBUF) )
#define F_GET_XML_CGI(NAME,NAMEBUF)  adsxml_GetElement( g_xmlhandle , "/inbuf/root/" #NAME , NAMEBUF, sizeof(NAMEBUF))
#define F_GET_XML_CGI_SAME(NAME)  adsxml_GetElement( g_xmlhandle , "/inbuf/root/" #NAME , NAME, sizeof(NAME))
#define F_GET_XML(PATHNAME,NAMEBUF)  adsxml_GetElement( g_xmlhandle , PATHNAME , NAMEBUF, sizeof(NAMEBUF))
#define F_SET_XML(PATHNAME,NAMEBUF)  adsxml_SetElement( g_xmlhandle , PATHNAME , NAMEBUF)
#define F_DBG_MSG(NAME,NAMEBUF)  err_msg("[%s:%d] "  #NAME "=[%s]", __FILE__,__LINE__, NAMEBUF)
#define F_DBG_COM(NAME)  err_msg("[%s:%d] "  #NAME "=[%s]", __FILE__,__LINE__, NAME)
#define F_CHECK_IN(NAME,MSG)     if(strlen(NAME) < 1) \
                                 { \
                                      strcpy(g_hostio.pub_errcode,ERR_GYPAY_NO_ELEM);\
                                      sprintf(g_hostio.pub_errmsg,"[%s]不能为空，请输入%s！",#NAME,MSG);\
                                      err_msg("[%s:%d] [%s]不能为空，请输入%s！", __FILE__,__LINE__, #NAME,MSG);\
                                      return (-1);\
                                 }

#define F_CHECK_PUT(NAME,MSG,CODE)     if(strlen(NAME) < 1) \
                                 { \
                                      strcpy(g_hostio.pub_errcode,CODE);\
                                      sprintf(g_hostio.pub_errmsg,"[%s]不能为空，请输入%s！",#NAME,MSG);\
                                      err_msg("[%s:%d] [%s]不能为空，请输入%s！", __FILE__,__LINE__, #NAME,MSG);\
                                      return (-1);\
                                 }


extern TransTab * g_TransTab;
extern Exchange g_hostio;
extern long g_xmlhandle;
extern int g_from_atm;

extern char    g_adsno_server_ip[17];
extern int     g_adsno_server_port;
extern int     g_adsno_server_timeout;

extern char    g_ads_sms_ip[17];
extern int     g_ads_sms_port;
extern int     g_ads_sms_timeout;

extern char    g_ads_mem_ip[17];
extern int     g_ads_mem_port;
extern int     g_ads_mem_timeout;

extern struct T_ADSP_JRNL g_adsp_jrnl;
extern struct T_ADSP_KEY  g_adsp_key;

extern struct T_USER           g_user;
extern struct T_AUTH_USERS     g_auth_users;
extern struct T_ADSM_USERS        g_adsm_users;     
extern struct T_ADSM_USERS_MENU   g_adsm_users_menu;
extern struct T_ADSM_ROLES        g_adsm_roles;     
extern struct T_ADSM_ROLES_MENU   g_adsm_roles_menu;
extern struct T_ADSM_MPARA_KID    g_adsm_mpara_kid; 
extern struct T_ADSM_MPARA_MANA   g_adsm_mpara_mana;
extern struct T_ADSM_MENU         g_adsm_menu;      
extern struct T_ADSM_FSYS_PARA    g_adsm_fsys_para; 
extern struct T_ADSM_FLOGS        g_adsm_flogs;     
extern struct T_ADSM_AGENCY       g_adsm_agency;    
extern struct T_ADSM_VOUCHER      g_adsm_voucher;  

#endif
