/*====================================================================
 * (C) Copyright XGD Info-Tech co. Ltd. 3012.12
 *--------------------------------------------------------------------
 *
 * File Name: err_gypay.h
 *      Desc: IDENTSVR 用户管理错误码定义  范围:[3001-3199]
 *      Auth: leize
 *      Date: 2022-06-15
 *====================================================================*/

#ifndef __ERR_TRANSMIT_H
#define __ERR_TRANSMIT_H

#define ERR_TRANS_SQL_ADD                           "3001"      //增加失败
#define ERR_TRANS_SQL_UPDATE                        "3002"      //更新失败
#define ERR_TRANS_SQL_SELECT                        "3003"      //查询失败
#define ERR_TRANS_SQL_DELETE                        "3004"      //删除失败
#define ERR_TRANS_NO_TRANS_RECORD                   "3005"      //交易记录为空
#define ERR_TRANS_NO_UIN                            "3006"      //UIN为空
#define ERR_TRANS_UIN_EXIST                         "3007"      //UIN已存在
#define ERR_TRANS_NO_ELEM                           "3008"      //元素为空
#define ERR_TRANS_ERR_ELEM                          "3009"      //元素值错误
#define ERR_TRANS_OUT_TIME                          "3010"      //时间值错误
#define ERR_TRANS_NO_UID                            "3011"      //UID为空
#define ERR_TRANS_NO_PARAM_VALUE                    "3012"      //参数缺少
#define ERR_TRANS_ALREADY_EXAMINE                   "3013"      //已审核
#define ERR_TRANS_LEVEL_NOT_MATCH                   "3014"      //升级当前级别已经高于升级到的级别
#define ERR_TRANS_SEND_VERICODE                     "3015"      //发送验证码失败
#define ERR_TRANS_SEND_ACCOUNT_FAIL                 "3016"      //对账失败
#define ERR_TRANS_CONN_KMS_FAIL                     "3017"      //连接KMS失败
#define ERR_TRANS_RETURN_AMOUNT_ERR                 "3018"      //返回金额错误
#define ERR_TRANS_VERICODE_EXPIRE                   "3019"      //验证码已过期
#define ERR_TRANS_VERICODE_NUM                      "3020"      //验证码错误数次超限
#define ERR_TRANS_VERICODE_VALUE                    "3021"      //验证码错误
#define ERR_TRANS_APP_USER_NO_RECORD                "3022"      //app用户信息不存在
#define ERR_TRANS_CODE_ERROR                        "3023"      //转码失败
#define ERR_TRANS_SEND_ERROR                        "3024"      //发送KMS失败
#define ERR_TRANS_RECV_ERROR                        "3025"      //接收KMS失败
#define ERR_TRANS_DLL_VERSION                       "3026"      //版本信息已存在


#endif

