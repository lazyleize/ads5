/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2212.12
 *--------------------------------------------------------------------
 *
 * File Name: err_adsm.h
 *      Desc: ADSM管理平台错误码定义  范围:[2301-2399]
 *      Auth: JiaYeHui
 *      Date: 2013-09-27
 *====================================================================*/

#ifndef __ERR_ADSM_ADSM_H
#define __ERR_ADSM_ADSM_H

#define ERR_TPS_NO_TRANS_RECORD                          "2301"           //交易记录为空
#define ERR_ADSM_QUERY_BRCLVL_NULL                       "2302"           //请选择机构级别
#define ERR_ADSM_QUERY_AGENCYNO_PRE_NULL                 "2303"           //未查到上级机构
#define ERR_ADSM_QUERY_AGENCYNO_PRE                      "2304"           //上级机构等级不正确
#define ERR_ADSM_HAS_AGENCY                              "2305"           //此机构已存在
#define ERR_ADSM_INSERT_AGENCY_INFO                      "2306"           //插入机构信息失败
#define ERR_ADSM_UPDATE_AGENCY_INFO                      "2307"           //更新机构信息失败
#define ERR_ADSM_QUERY_TOTALCOUNT                        "2308"           //查询机构信息失败
#define ERR_ADSM_DELETE_AGENCY_INFO                      "2309"           //删除机构信息失败
#define ERR_ADSM_QUERY_AGENCY_INFO                       "2310"           //查询机构信息失败
#define ERR_ADSM_AGENCYNO_NULL                           "2311"           //请选择所属机构
#define ERR_ADSM_HAS_USER_INFO                           "2312"           //此用户已存在
#define ERR_ADSM_QUERY_AGENCY_INFO_NULL                  "2313"           //未查到机构信息
#define ERR_ADSM_ADD_OTHER_AGENCY_USER                   "2314"           //不能添加其他机构下级用户
#define ERR_ADSM_INSERT_USER_INFO                        "2315"           //插入用户信息失败
#define ERR_ADSM_QUERY_AGENCYNO                          "2316"           //查询机构号失败
#define ERR_ADSM_UPDATE_USER_INFO                        "2317"           //更新用户信息失败
#define ERR_ADSM_DELETE_USER_INFO                        "2318"           //删除用户信息失败
#define ERR_ADSM_QUERY_USER_INFO                         "2319"           //查询用户信息失败
#define ERR_ADSM_QUERY_ANAME                             "2320"           //查询机构名称失败
#define ERR_ADSM_QUERY_U_DROIT_VALUE                     "2321"           //查询用户权限位失败
#define ERR_ADSM_UPDATE_U_DROIT_VALUE                    "2322"           //更新用户权限位失败
#define ERR_ADSM_PASSWORD                                "2323"           //旧密码错误
#define ERR_ADSM_UPDATE_USER_PASSWORD                    "2324"           //更新用户密码失败
#define ERR_ADSM_QUERY_SYS_LOG_INFO                      "2325"           //查询系统日志失败
#define ERR_ADSM_QUERY_FSYS_PARA_INFO                    "2326"           //查询公告信息出错
#define ERR_ADSM_DELETE_FSYS_PARA_INFO                   "2327"           //删除公告信息失败
#define ERR_ADSM_INSERT_FSYS_PARA_INFO                   "2328"           //插入公告信息失败
#define ERR_ADSM_NO_ENAME                                "2329"           //用户登陆名为空
#define ERR_ADSM_NO_USER_PASSWORD                        "2330"           //密码为空
#define ERR_ADSM_QUERY_USER_LOGIN_STATE                  "2331"           //查询用户登录状态失败
#define ERR_ADSM_ENAME                                   "2332"           //登录柜员号错误
#define ERR_ADSM_QUERY_PASSWORD                          "2333"           //密码错误
#define ERR_ADSM_QUERY_SPVALUE                           "2334"           //查询sp_value失败
#define ERR_ADSM_QUERY_SHNAME                            "2335"           //查询aname失败
#define ERR_ADSM_OUT_EXCEL_INFO                          "2336"           //查询导出信息失败
#define ERR_ADSM_QUERY_SIGN_INFO                         "2337"           //查询签约资料失败
#define ERR_ADSM_ELEMENT_NULL                            "2338"           //卡号cardno为空
#define ERR_ADSM_NO_SIGNNO                               "2339"           //协议号signno为空
#define ERR_ADSM_QUERY_JRNL_INFO                         "2340"           //查询流水资料失败
#define ERR_ADSP_DATE                                    "2341"           //平台日期adsp_date为空
#define ERR_ADSM_QUERY_AUTH_INFO                         "2342"           //查询授信资料失败
#define ERR_ADSM_NO_CONTRACT_NO                          "2343"           //合同号为空
#define ERR_ADSM_QUERY_AUTH_MONTH_NUM                    "2344"           //查询授信月统计表失败
#define ERR_ADSM_QUERY_AUTH_YEAR_NUM                     "2345"           //查询授信年统计表失败
#define ERR_ADSM_QUERY_VOUCHER_INFO                      "2346"           //查询对账资料失败
#define ERR_ADSM_INSERT_FLOGS_INFO                       "2347"           //插入系统信息失败
#define ERR_ADSM_NO_AGENCY_NO                            "2348"           //机构编号为空
#define ERR_ADSM_NO_PERMISSION                           "2349"           //没权限操作其它同级机构
#define ERR_ADSM_QUERY_LOAN_BANKRATE_LIST                "2350"           //查询银行分配记录失
#define ERR_ADSM_PARAM_VALUE                             "2351"           //参数为空
#endif



