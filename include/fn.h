#ifndef    _fn_h_
#define    _fn_h_

typedef struct
{ 
    short   (*funname)();
}RoutineTab;

extern RoutineTab routine[];

extern void    * g_shmptr;

extern char    g_adsno_server_ip[17];
extern int     g_adsno_server_port;
extern int     g_adsno_server_timeout;

extern char    g_ads_sms_ip[17];
extern int     g_ads_sms_port;
extern int     g_ads_sms_timeout;

extern char    g_ads_mem_ip[17];
extern int     g_ads_mem_port;
extern int     g_ads_mem_timeout;

extern int     g_kms_soket;


extern struct T_ADSP_SYS  g_adsp_sys;
extern struct T_ADSP_CHN  g_adsp_chn;
extern struct T_ADSP_SEQ  g_adsp_seq;
extern struct T_ADSP_JRNL g_adsp_jrnl;
extern struct T_ADSP_KEY  g_adsp_key;
extern struct T_ADSP_KEY  g_adsp_key;
extern struct STRU_COMM_MON  g_stru_comm_mon;


/*公共函数定义*/
int ads_get_seq_sem( int id, int step );

/*-----------------------------------------------------------------------
 * Function Name: ads_socket_get_lsh
 *          Desc: 生成流水号
 *       Input: ip,port,timeout, id流水号ID[1~100]，step流水号间隔[1~10000]
 *      Output: lsh,返回8位流水号，前补0
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int ads_socket_get_lsh(char *ip,int port,int timeout,const int id,const int step,char *lsh);

/*-----------------------------------------------------------------------
 * Function Name: ads_get_seq
 *          Desc: 生成流水号
 *          Desc: 调用此函数的进程，要先给3全局变量赋值
 * extern char    g_adsno_server_ip[17];
 * extern int     g_adsno_server_port;
 * extern int     g_adsno_server_timeout;
 *-----------------------------------------------------------------------*/
int ads_get_seq(int id,int seq);

/*-----------------------------------------------------------------------
 * Function Name: ads_send_sms_socket
 *          Desc: 发送短信
 *       Input: ip,port,timeout, ID[0~19],手机号,手机验证码
 *      Return: 返回0成功，其它失败
 *-----------------------------------------------------------------------*/
int ads_send_sms_socket(char *ip,int port,int timeout,const int id,const char *mobile,const char *verify_code);

/*-----------------------------------------------------------------------
 * Function Name: ads_send_sms
 *          Desc: 发送短信
 *          Desc: 调用此函数的进程，要先给3全局变量赋值
 * extern char    g_ads_sms_ip[17];
 * extern int     g_ads_sms_port;
 * extern int     g_ads_sms_timeout;
 *-----------------------------------------------------------------------*/
int ads_send_sms(int id,char *mobile,char *verify_code);

/************************************************************************
*  Subroutine: ads_des_idstr_see(option, id, source, sourcelen, dest)       *
*  Input:                                                               *
*    unsigned char *option : 选项("D":解密; "E":加密)                   *
*    unsigned char *id     : 支持(0-39)个选项加解密 0登录密码 1交易密码 *
*    unsigned char *source : 输入串                                     *
*    unsigned char *sourcelen : 输入串长度，字符不超过512,16进制<=1024  *
*    unsigned char *dest   : 输出串 大于输入串长度  ((sourcelen/8)+1)*8 *
*  Return:                                                              *
*    返回dest字符串长度  返回-1是错误                                   *    
*  Description:                                                         *
*    DES算法 内设40组密钥 对字符串加密解密                              *
*    (1)加密的时候，输入的是字符串明文，                                *
*           输出的是16进制的明文,输出长度=(((sourcelen/8)+1)*8)*2 ?    *
*    (2)解密的时候，输入的是16进制明文，                                *
*           输出的是字符串明文,输出长度约=sourcelen/2                   *
*    DES算法 内设40组密钥 对字符串加密解密                              *
*   Auth: JiaYeHui
*   Date: 2015-04-09
************************************************************************/
int ads_des_idstr_see(char *option,int id,char *instr,int instrlen,char *outstr);

/*---------------------------------------------------------
 * Function Name: ads_pub_snd_to_oth
 *        Desc: 向第三方发送数据并读取返回
 *---------------------------------------------------------*/
int ads_pub_snd_to_oth(char *cli_addr,char *chn_no,char *p_buf_out,int i_buf_out,char *p_buf_in,int i_buf_in,int timeout);

/*-----------------------------------------------------------------------
 * Function Name: ads_pub_conn_model
 *        Desc: 第三方报文应用处理
 *        Desc: 调用此函数前要给g_shmptr赋值 一般在进程里赋值 如credit.ec
 *-----------------------------------------------------------------------*/
int ads_pub_conn_model(char *cli_addr,char *chn_no,char *trancode,char *excode,char *p_buf_in,int i_buf_in,char *p_buf_out,int i_buf_out);

/*****************************************************************************/
/* Function Name:void ads_get_current_time (char *sCurrentTime);                   */
/* INPUT:  <none>                                                            */
/* OUTPUT: sCurrentTime   -- the string of current time                      */
/* RETURN: <none>                                                            */
/* DESC:   Get the system time with the format (YYYYMMDDhhmmss).             */
/*****************************************************************************/
void ads_get_current_time(char *sCurrentTime);

int ads_fen_to_yan(char *sFen,char *dYuan);


/*  0   */ short empty();
/*  1   */ short adsm_add_agency_info();
/*  2   */ short adsm_modify_agency_info();
/*  3   */ short adsm_delete_agency_info();
/*  4   */ short adsm_query_agency_list();
/*  5   */ short adsm_query_agency_modify_info();
/*  6   */ short adsm_add_user_info();
/*  7   */ short adsm_modify_user_info();
/*  8   */ short adsm_delete_user_info();
/*  9   */ short adsm_query_user_list();
/*  10  */ short adsm_query_user_modify_info();
/*  11  */ short adsm_query_login_user_droit_view();
/*  12  */ short adsm_query_login_user_droit();
/*  13  */ short adsm_modify_user_pwd_info();
/*  14  */ short adsm_query_sys_log_mana();
/*  15  */ short adsm_tab_mana_list();
/*  16  */ short adsm_tab_mana_save();
/*  17  */ short adsm_check_login_state();
/*  18  */ short adsm_query_jsp_getname_flag_value();
/*  19  */ short adsm_query_jsp_select_flag_value();
/*  20  */ short adsm_print_out_excel_1();
/*  21  */ short adsm_print_out_excel_2();
/*  22 */ short empty();
/*  23 */ short empty();
/*  24 */ short empty();
/*  25 */ short empty();
/*  26 */ short empty();
/*  27 */ short empty();
/*  28 */ short empty();
/*  29 */ short empty();
/*  30 */ short empty();
/*  31 */ short empty();
/*  32 */ short empty();
/*  33 */ short empty();
/*  34 */ short empty();
/*  35 */ short empty();
/*  36  */ short adsm_query_higher_agencyno();
/*  37  */ short adsm_query_users_agencyno();
/*  38 */ short empty();
/*  39 */ short empty();
/*  40  */ short chk_amt();
/*  41  */ short testfunc();
/*  42 */ short empty();
/*  43 */ short empty();
/*  44 */ short empty();
/*  45 */ short empty();
/*  46 */ short empty();
/*  47 */ short empty();
/*  48 */ short empty();
/*  49 */ short empty();
/*  50 */ short empty();
/*  51 */ short empty();
/*  52 */ short empty();
/*  53 */ short empty();
/*  54 */ short empty();
/*  55 */ short empty();
/*  56 */ short empty();
/*  57 */ short empty();
/*  58 */ short empty();
/*  59 */ short empty();
/*  60 */ short empty();
/*  61 */ short empty();
/*  62 */ short empty();
/*  63 */ short empty();
/*  64 */ short empty();
/*  65 */ short empty();
/*  66 */ short empty();
/*  67 */ short empty();
/*  68 */ short empty();
/*  69 */ short empty();
/*  70 */ short empty();
/*  71 */ short empty();
/*  72 */ short empty();
/*  73 */ short empty();
/*  74 */ short empty();
/*  75 */ short empty();
/*  76 */ short empty();
/*  77 */ short empty();
/*  78 */ short empty();
/*  79 */ short empty();
/*  80 */ short empty();
/*  81 */ short empty();
/*  82 */ short empty();
/*  83 */ short empty();
/*  84 */ short empty();
/*  85 */ short empty();
/*  86 */ short empty();
/*  87 */ short empty();
/*  88 */ short empty();
/*  89 */ short empty();
/*  90 */ short empty();
/*  91 */ short empty();
/*  92 */ short empty();
/*  93 */ short empty();
/*  94 */ short empty();
/*  95 */ short empty();
/*  96 */ short empty();
/*  97 */ short empty();
/*  98 */ short empty();
/*  99  */ short cmq_pub_query_nototal();           
/*  100 */ short cmq_pub_query();           
/*  101 */ short empty();
/*  102 */ short empty();
/*  103 */ short auth_create_user_info();
/*  104 */ short auth_user_login();
/*  105 */ short auth_login_inform();
/*  106 */ short auth_logout_inform();
/*  107 */ short auth_create_pwd_tran();
/*  108 */ short auth_modify_pwd();
/*  109 */ short auth_modify_app_pwd();
/*  110 */ short auth_set_new_pwd();
/*  111 */ short auth_set_app_new_pwd();
/*  112 */ short empty();
/*  113 */ short auth_set_auth_email();
/*  114 */ short auth_set_auth_mobile();
/*  115 */ short auth_query_login_info();
/*  116 */ short auth_modify_email();
/*  117 */ short auth_get_photo_vericode();
/*  118 */ short auth_GetTotpSecret();
/*  119 */ short auth_check_phone_vericode();
/*  120 */ short auth_App_user_Login();
/*  121 */ short auth_App_user_Create();
/*  122 */ short auth_App_update_state();
/*  123 */ short empty();
/*  124 */ short empty();
/*  125 */ short empty();
/*  126 */ short empty();
/*  127 */ short empty();
/*  128 */ short empty();
/*  129 */ short empty();
/*  130 */ short empty();
/*  131 */ short empty();
/*  132 */ short empty();
/*  133 */ short empty();
/*  134 */ short empty();
/*  135 */ short empty();
/*  136 */ short empty();
/*  137 */ short empty();
/*  138 */ short empty();
/*  139 */ short empty();
/*  140 */ short empty();
/*  141 */ short empty();
/*  142 */ short empty();
/*  143 */ short empty();
/*  144 */ short empty();
/*  145 */ short empty();
/*  146 */ short empty();
/*  148 */ short empty();
/*  149 */ short empty();
/*  150 */ short UpdateTestState();
/*  151 */ short empty();
/*  152 */ short empty();
/*  153 */ short empty();
/*  154 */ short empty();
/*  155 */ short empty();
/*  156 */ short empty();
/*  157 */ short empty();
/*  158 */ short empty();
/*  159 */ short empty();
/*  160 */ short empty();
/*  161 */ short empty();
/*  162 */ short empty();
/*  163 */ short empty();
/*  164 */ short empty();
/*  165 */ short empty();
/*  166 */ short empty();
/*  167 */ short empty();
/*  168 */ short empty();
/*  169 */ short empty();
/*  170 */ short empty();
/*  171 */ short empty();
/*  172 */ short empty();
/*  173 */ short empty();
/*  174 */ short empty();
/*  175 */ short empty();
/*  176 */ short empty();
/*  177 */ short empty();
/*  178 */ short empty();
/*  179 */ short empty();
/*  180 */ short empty();
/*  181 */ short empty(); 
/*  182 */ short empty();
/*  183 */ short empty();
/*  184 */ short empty();
/*  185 */ short empty();
/*  186 */ short empty();
/*  187 */ short empty();
/*  188 */ short empty();
/*  189 */ short empty();
/*  190 */ short empty();
/*  191 */ short empty();
/*  192 */ short empty();
/*  193 */ short empty();
/*  194 */ short empty();
/*  195 */ short empty();
/*  196 */ short empty();
/*  197 */ short empty();
/*  198 */ short empty();
/*  199 */ short empty();
/*  200 */ short trans_kms_dll();
/*  201 */ short record_log();
/*  202 */ short save_dll_file();
/*  203 */ short get_dll_path();
/*  204 */ short save_log_file();
/*  205 */ short create_factory();
/*  206 */ short Update_factory();
/*  207 */ short Modify_factory();
/*  208 */ short Update_dll_state();
/*  209 */ short Week_statis();
/*  210 */ short NormUploadLog();
/*  211 */ short DataAcquisition();
/*  212 */ short GetAssPack();
/*  213 */ short TermLogUpload();
/*  214 */ short FirmDownLoadSet();
/*  215 */ short FirmDownLoadUpdate();
/*  216 */ short GetFirmDownLoadPath();
/*  217 */ short CheckFirmDownLoadHash();
/*  218 */ short TermFirmUpdateNotify();
/*  219 */ short Indent_comm_sem_pv();
/*  220 */ short FirmStateUpdate();
/*  221 */ short FirmInfoUpdate();
/*  222 */ short ATELogUpload();
/*  223 */ short GetDownloadMethod();
/*  224 */ short TermCloseGO();
/*  225 */ short SignFirmInsert();
/*  226 */ short UpdatePreFirmInfo();
/*  227 */ short DeleteFirmInfo();
/*  228 */ short ProductMonthReport();
/*  229 */ short InsertReportRecord();
/*  230 */ short InsertFirmReportRecord();
/*  231 */ short UpdateFirmReportRecord();
/*  232 */ short CreateFirmReport();
/*  233 */ short GetOrderMinPID();
/*  234 */ short UpdateUserFirst();
/*  235 */ short CheckPosName();
/*  236 */ short InsertPosName();
/*  237 */ short AlarmSet();
/*  238 */ short SetMessageBindUser();
/*  239 */ short GetSerialNum();
/*  240 */ short UpdateTermRecord();
/*  241 */ short UpdateMessageList();
/*  242 */ short GetTermProduceInfo();
/*  243 */ short TermGoLogRecord();
/*  244 */ short CreateOrderChange();
/*  245 */ short SaveAPInfo();
/*  246 */ short SaveACInfo();
/*  247 */ short SaveACPeakTraffic();
/*  248 */ short SaveAPTodayTraffic();
/*  249 */ short SavehostryTraffic();
/*  250 */ short GetTotpSecret();
/*  251 */ short empty();
/*  252 */ short empty();
/*  253 */ short empty();
/*  254 */ short empty();
/*  255 */ short empty();
/*  256 */ short empty();
/*  257 */ short empty();
/*  258 */ short empty();
/*  259 */ short empty();
/*  260 */ short empty();
/*  261 */ short empty();
/*  262 */ short empty();
/*  263 */ short empty();
/*  264 */ short empty();
/*  265 */ short empty();
/*  266 */ short empty();
/*  267 */ short empty();
/*  268 */ short empty();
/*  269 */ short empty();
/*  270 */ short empty();
/*  271 */ short empty();
/*  272 */ short empty();
/*  273 */ short empty();
/*  274 */ short empty();
/*  275 */ short empty();
/*  276 */ short empty();
/*  277 */ short empty();
/*  278 */ short empty();
/*  279 */ short empty();
/*  280 */ short empty();
/*  281 */ short empty();
/*  282 */ short empty();
/*  283 */ short empty();
/*  284 */ short empty();
/*  285 */ short empty();
/*  286 */ short empty();
/*  287 */ short empty();
/*  288 */ short empty();
/*  289 */ short empty();
/*  290 */ short empty();
/*  291 */ short empty();
/*  292 */ short empty();
/*  293 */ short empty();
/*  294 */ short empty();
/*  295 */ short empty();
/*  296 */ short empty();
/*  297 */ short empty();
/*  298 */ short empty();

#endif

