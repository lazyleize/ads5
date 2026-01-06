/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2012.12
 *--------------------------------------------------------------------
 *
 * File Name: err_auth.h
 *      Desc: AUTHSVR 用户管理错误码定义  范围:[2001-2199]
 *      Auth: WuZhiHao
 *      Date: 2013-07-28
 *====================================================================*/

#ifndef __ERR_AUTH_H
#define __ERR_AUTH_H

#define ERR_AUTH_SQL_ADD                           "2001"      //增加失败
#define ERR_AUTH_SQL_UPDATE                        "2002"      //更新失败
#define ERR_AUTH_SQL_SELECT                        "2003"      //查询失败
#define ERR_AUTH_SQL_DELETE                        "2004"      //删除失败
#define ERR_AUTH_NO_TRANS_RECORD                   "2005"      //交易记录为空
#define ERR_AUTH_NO_UIN                            "2006"      //UIN为空
#define ERR_AUTH_UIN_EXIST                         "2007"      //UIN已存在
#define ERR_AUTH_NO_ELEM                           "2008"      //元素为空
#define ERR_AUTH_ERR_ELEM                          "2009"      //元素值错误
#define ERR_AUTH_OUT_TIME                          "2010"      //时间值错误
#define ERR_AUTH_NO_UID                            "2011"      //UID为空
#define ERR_AUTH_NO_PARAM_VALUE                    "2012"      //参数缺失
#define ERR_AUTH_NO_USER_INFO                      "2013"      //用户实名信息不存在
#define ERR_AUTH_NO_USER                           "2014"      //用户登录信息不存在
#define ERR_AUTH_NO_USER_MOBILE                    "2015"      //用户手机信息不存在
#define ERR_AUTH_USER_STRENGTH                     "2016"      //用户密码强度不符合
#define ERR_AUTH_NO_USER_NAME                      "2017"      //用户名信息不存在
#define ERR_AUTH_USER_NAME                         "2018"      //用户名为空
#define ERR_AUTH_USER_ANSWER                       "2019"      //密保问题答案为空
#define ERR_AUTH_USER_QUESTION                     "2020"      //密保问题编号不符合
#define ERR_AUTH_USER_MOBILE                       "2021"      //用户手机号不符合
#define ERR_AUTH_NO_USER_EMAIL                     "2022"      //用户邮箱信息不存在
#define ERR_AUTH_USER_EMAIL                        "2022"      //用户邮箱未绑定
#define ERR_AUTH_USER_INFO                         "2023"      //实名信息已存在
#define ERR_AUTH_QUERY_USER_MOBILE                 "2024"      //查询手机信息失败
#define ERR_AUTH_MOBILE_UID                        "2025"      //手机号不符合
#define ERR_AUTH_QUERY_USER_EMAIL                  "2026"      //查询邮箱信息失败
#define ERR_AUTH_EMAIL_UID                         "2027"      //邮箱不符合
#define ERR_AUTH_ACTIVE_CODE                       "2028"      //用户激活码为空
#define ERR_AUTH_NO_MOBILE                         "2029"      //用户手机号为空
#define ERR_AUTH_NO_EMAIL                          "2029"      //用户邮箱号为空
#define ERR_AUTH_UPDATE_USER_EMAIL                 "2030"      //更新用户邮箱号失败
#define ERR_AUTH_QUERY_USER                        "2031"      //查询用户登录信息失败
#define ERR_AUTH_QUERY_USER_INFO                   "2032"      //查询用户实名信息失败
#define ERR_AUTH_ADD_ACTIVE_CODE                   "2033"      //保存用户激活码失败
#define ERR_AUTH_ADD_USER                          "2034"      //新增用户信息失败
#define ERR_AUTH_ADD_USER_NAME                     "2035"      //新增用户名信息失败
#define ERR_AUTH_ADD_USER_MOBILE                   "2036"      //新增用户手机号失败
#define ERR_AUTH_ADD_USER_EMAIL                    "2037"      //新增用户邮件号失败
#define ERR_AUTH_UPDATE_USER                       "2038"      //更新用户登录信息失败
#define ERR_AUTH_ADD_USER_INFO                     "2039"      //新增用户实名信息失败
#define ERR_AUTH_UPDATE_USER_INFO                  "2040"      //更新用户实名信息失败
#define ERR_AUTH_UPDATE_ACTIVE_CODE                "2042"      //更新帐号激活码失败
#define ERR_AUTH_QUERY_NO_RECORD                   "2043"      //查询记录不存在
#define ERR_AUTH_QUERY_HAS_RECORD                  "2044"      //查询记录已存在
#define ERR_AUTH_MOBILE                            "2045"      //用户手机号已绑定
#define ERR_AUTH_EMAIL                             "2046"      //用户邮箱号已绑定
#define ERR_AUTH_UNBIND_MOBILE                     "2047"      //用户未绑定手机号
#define ERR_AUTH_UPDATE_USER_MOBILE                "2048"      //更新用户手机号失败
#define ERR_AUTH_DELETE_USER_EMAIL                 "2050"      //删除原邮箱地址失败
#define ERR_AUTH_VERIFY_QUESTION                   "2051"      //密保问题不一致
#define ERR_AUTH_VERIFY_ANSWER                     "2052"      //密保答案不一致
#define ERR_AUTH_VERICODE_VALUE                    "2053"      //手机验证码错误
#define ERR_AUTH_VERICODE_USED                     "2054"      //手机验证码已使用
#define ERR_AUTH_VERICODE_NUM                      "2055"      //手机验证码超限
#define ERR_AUTH_VERICODE_EXPIRE                   "2056"      //手机验证码已过期
#define ERR_AUTH_LOGIN_NUM                         "2057"      //用户登陆超限
#define ERR_AUTH_USER_STATUS                       "2058"      //用户登陆状态异常
#define ERR_AUTH_SEND_VERICODE                     "2059"      //发送验证码失败
#define ERR_AUTH_ANSWER_WRONG                      "2060"      //用户密保答案不正确
#define ERR_AUTH_TRAN_PWD_WRONG                    "2061"      //用户交易密码错误
#define ERR_AUTH_ANSWER_STATUS                     "2062"      //用户密保已绑定
#define ERR_AUTH_PWDTRAN_STATUS                    "2063"     //用户交易密码已绑定
#define ERR_AUTH_TRUENAME_STATUS                   "2064"     //用户已实名认证
#define ERR_AUTH_CARD_STATUS                       "2065"     //用户已绑定银行卡
#define ERR_AUTH_EMAIL_STATUS                      "2066"     //用户已绑定邮箱
#define ERR_AUTH_REAL_NAME_NUM                     "2067"     //超过用户实名失败次数
#define ERR_AUTH_ID_NO_VALUE                       "2068"     //身份证号码重复
#define ERR_AUTH_USER_FREEZE                       "2069"      //用户被冻结
#define ERR_AUTH_USER_EXIST                        "2070"      //APP账号已存在
#define ERR_AUTH_USER_STATE                        "2071"      //APP账号状态重复
#define ERR_AUTH_HAVENO_KEY                        "2072"      //APP账号状态重复


#endif

