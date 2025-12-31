/**
 * FileName: common_query_err.h
 * Author: Created by qiudelong 2014/01/20
 * Ds: 四位 且6开头
 */
#ifndef _COMMON_QUERY_ERR_H_
#define _COMMON_QUERY_ERR_H_

//系统或初始化错误 6000-6100
#define ERR_INI_OPEN_XML	                  "6000"        //打开XML失败
#define ERR_INI_DB_NO		                  "6001"        //db_no节点值误
#define ERR_INI_IP			                  "6002"        //ip节点值误
#define ERR_INI_PORT			              "6003"        //port节点值误
#define ERR_INI_USER			              "6004"        //user节点值误
#define ERR_INI_PASSWORD			          "6005"        //password节点值误
#define ERR_INI_REQID				          "6006"        //reqid节点值误
#define ERR_INI_REQCMDNODE				      "6007"        //申请模板节空间失败
#define ERR_INI_FLAG					      "6008"        //模板flag节点值误
#define ERR_INI_DB_TYPE					      "6009"        //模板db_type节点值误
#define ERR_INI_DB_FIELD					  "6010"        //模板db_field节点值误
#define ERR_INI_SQL							  "6011"        //模板sql节点值误
#define ERR_INI_NONODE						  "6012"        //XML文件里没有节点
#define ERR_INI_CFG						  	  "6013"        //打开CFG文件失败MaxRetRow
#define ERR_INI_MAXTOTALROW				      "6014"        //CFG文件中MAXTOTALROW值误
#define ERR_INI_MAXRETROW				      "6015"        //CFG文件中MaxRetRow值误
#define ERR_INI_NO_MODLEFILE				  "6016"        //找不到模板xml文件



//业务错误6101+
#define ERR_COMQ_PARAM                       "6101"        //入参错误
#define ERR_COMQ_GET_REQ                     "6102"       //找不到对应的模板
#define ERR_COMQ_GET_DBINFO                  "6103"       //找不到对应的数据库信息配置
#define ERR_COMQ_REPLACE                     "6104"       //替换模板SQL中的变量出错
#define ERR_COMQ_FLAG                        "6105"       //Flag 值不为1、2、3
#define ERR_COMQ_DBSELECT                    "6106"       //查询数据库失败
#define ERR_COMQ_OVERRETLOW                  "6107"       //超过最大检索行数
#define ERR_COMQ_SQL_MODEL                   "6108"       //模板SQL错误





#endif


