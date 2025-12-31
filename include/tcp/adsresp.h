/*====================================================================
 * (C) Copyright Guangzhou Dangda Info-Tech co. Ltd. 2012.12
 *--------------------------------------------------------------------
 *
 * File Name: adslres.h
 *      Desc: ads响应码定义
 *      Auth: JiaYeHui
 *    Date: 2012-12-05
 *====================================================================*/

#ifndef __ADSRESP_H
#define __ADSRESP_H

#define  CHECK(elem)  if((elem) != 0) { return -1; }    

/* 系统错误                 1000-1030*/
#define    E_SYS_MES           "1000"     /* %s */
#define    E_SYS_ERR           "1001"     /* 系统内部错误 */
#define    E_SYS_FORK          "1002"     /* 父进程[%d]启动子进程失败 */
#define    E_SYS_DEAMON        "1003"     /* 启动常驻进程[%s]失败 */
#define    E_SYS_ALLOC         "1004"     /* 分配空间[%d]字节失败 */

/* SOCKET错误               1031-1059*/
#define    E_SOCKET_ERR        "1031"     /* SOCKET操作执行失败[errno=%d] */
#define    E_SOCKET_CONNECT    "1032"     /* 连接地址[%s:%hd]失败 */
#define    E_SOCKET_LISTEN     "1033"     /* 监听地址[%s:%hd]失败 */
#define    E_SOCKET_ACCEPT     "1034"     /* 接收[socket]请求失败 */
#define    E_SOCKET_ADDR       "1035"     /* 根据名称[%s]取地址值失败 */
#define    E_SOCKET_PORT       "1036"     /* 根据名称[%s]取端口值失败 */
#define    E_SOCKET_CONN       "1037"     /* 连接地址[%d]端口[%hd]失败 */
#define    E_SOCKET_SEND       "1038"     /* 发送[%ld]字节数据失败 */
#define    E_SOCKET_RECV       "1039"     /* 接受[%ld]字节数据失败 */
#define    E_SOCKET_SERV       "1040"     /* 监听地址[%d]端口[%hd]失败 */
#define    E_SOCKET_REQU       "1041"     /* 请求地址[%d]端口[%hd]服务失败 */
#define    E_SOCKET_INIT       "1042"     /* 调用初始化函数失败 */
#define    E_SOCKET_MAX        "1043"     /* 连接请求超过配置的最大数[%d] */
#define    E_SOCKET_TERM       "1044"     /* 服务监听管理进程[%s]异常退出 */
#define    E_SOCKET_TIMEOUT    "1045"     /* SOCKET超时 */
#define    E_SOCKET_NODATA     "1046"     /* SOCKET接收数据为空 */
#define    E_SOCKET_BIND       "1047"     /* SOCKET绑定失败 */

/* 共享内存错误              1060-1089*/
#define    E_SHM_PAR_HDR       "1060"   /* 取管理参数共享内存头失败 */
#define    E_SHM_DB_HDR        "1061"   /* 取数据库参数共享内存头失败 */
#define    E_SHM_PAR_ATT       "1062"   /* 连接管理参数共享内存失败 */
#define    E_SHM_DB_ATT        "1063"   /* 连接数据库参数共享内存失败 */
#define    E_SHM_PAR_DATA      "1064"   /* 读取参数管理共享内存失败 */
#define    E_SHM_DB_DATA       "1065"   /* 读取数据库参数共享内存失败 */
#define    E_SHM_PAR_LOAD      "1066"   /* 装载参数管理共享内存失败 */
#define    E_SHM_DB_LOAD       "1067"   /* 装载数据库参数共享内存失败 */
#define    E_SHM_PAR_REMOVE    "1068"   /* 删除参数管理共享内存失败 */
#define    E_SHM_DB_REMOVE     "1069"   /* 删除数据库共享内存失败 */


/* 函数错误                 1100-1199*/
#define    E_FUNC_OSCALL       "1101"     /* 系统函数(%s)调用出错! */
#define    E_FUNC_CALL         "1102"     /* 平台函数(%s)调用出错! */
#define    E_FUNC_INVALARG     "1103"     /* 函数参数(%s)不正确! */
#define    E_FUNC_NOEXEC       "1104"     /* 文件(%s)不能执行! */
#define    E_FUNC_NOREC        "1105"     /* 不存在要查找的数据(%s)! */
#define    E_FUNC_SQL          "1106"     /* SQL执行错(%s)! */
#define    E_FUNC_SEQ          "1107"     /* 取得并更新流水号失败 */


/* 应用错误                  1200-1299*/
#define    E_APP_NOENV         "1200"     /* 未设置环境变量[%s] */
#define    E_APP_PTRNULL       "1201"     /* 指针变量[%s]为空 */
#define    E_APP_IP            "1202"     /* 非法IP[%s] */
#define    E_APP_FILE          "1208"     /* 文件[%s]操作失败 */
#define    E_APP_STRING        "1204"     /* 字符串[%s]操作失败 */
#define    E_APP_VALUE_STRING  "1205"     /* 错误的字符串[%d] */
#define    E_APP_VALUE_SHORT   "1206"     /* 错误的整数[%d] */
#define    E_APP_SIZE_OVER     "1207"     /* 空间[%d]超过限制[%d] */
#define    E_APP_FILE_FORMAT   "1208"     /* 文件[%s]格式错误 */
#define    E_APP_PACK_TRANCODE "1209"     /* 交易Packet未配置 */
#define    E_APP_ITEM_FALSE    "1210"     /* 解析报文失败 */
#define    E_APP_NO_TRANCODE   "1211"     /* 交易表未配置 */
#define    E_APP_NOSTART_TRAN  "1212"     /* 交易未配置启动 */
#define    E_APP_TRANS_FALSE   "1213"     /* 核心返回交易失败 */

/* 数据库封装模块              1300-1320 */
#define    E_DB_OPEN           "1300"    /* 打开数据库出错 */
#define    E_DB_EXE_FAULT      "1301"    /* 数据库操作错误 */
#define    E_DB_CUR_OPEN       "1302"    /* 游标打开出错 */
#define    E_DB_INITIAL        "1304"    /* 分配数据库连接失败 */
#define    E_DB_CONNECT        "1305"    /* 连接数据库失败 */
#define    E_DB_LOST           "1306"    /* 和数据库断开连接 */
#define    E_DB_NULL_RESULT    "1307"    /* 获取到空数据库结果集 */
#define    E_DB_AFFECT_ROW     "1308"    /* 获取到空数据库结果集 */
#define    E_DB_AUTO_CMMIT     "1309"    /* 设置自动提交模式失败 */
#define    E_DB_BEGIN          "1310"    /* 开始事务失败 */
#define    E_DB_COMMIT         "1311"    /* 提交事务失败 */
#define    E_DB_ROLLBACK       "1312"    /* 回滚事务失败 */
#define    E_DB_NONE_ROW       "1313"    /* 没有取到任何结果 */
#define    E_DB_MULTI_ROW      "1314"    /* 取到结果多于一行 */
#define    E_DB_FETCH_ROW      "1315"    /* 取结果行错误 */
#define    E_DB_UNKNOW_FAULT   "1316"    /* 意外错误 */
#define    E_DB_ROW_LENGTH     "1317"    /* 结果行数过长 */
#define    E_DB_SQL_NOVALUE    "1318"    /* 拼接SQL语句错误,没有值 */

/* 报文解析模块                1400-1499*/
#define    E_IOF_MSG_ERR       "1400"     /* 报文消息不对 */
#define    E_IOF_GET_TYPE      "1401"     /* 取报文[%s]的类型失败 */
#define    E_IOF_IOTYPE        "1402"     /* 报文[%s]的输出类型[%d]错误 */
#define    E_IOF_SIGN_NAME     "1403"     /* 标记类报文[%s]未定义标记集名称 */
#define    E_IOF_BUILD         "1404"     /* 组织报文[%s]失败 */
#define    E_IOF_PARSE         "1405"     /* 解析报文[%s]失败 */
#define    E_IOF_ITEM_DEF      "1406"     /* 报文[%s]的第[%d]个格式项定义非法 */
#define    E_IOF_ITEM_BUILD    "1407"     /* 组织报文[%s]的第[%d]个格式项失败 */
#define    E_IOF_CALC_SUB      "1408"     /* 取报文[%s]的第[%d]个格式项的子格式名称失败 */
#define    E_IOF_CALC_SUBREC   "1409"     /* 取报文[%s]的第[%d]个格式项的子格式记录数失败 */
#define    E_IOF_BLD_DATA      "1410"     /* 组织报文[%s]的第[%d]个格式项的数据值失败 */
#define    E_IOF_CALC_ALIGN    "1411"     /* 计算长度为[%d]的报文对类型[%d]的偏移量失败 */
#define    E_IOF_XFML_PUT      "1412"     /* 存储类FML标记集[%s]的标记[%s]失败 */
#define    E_IOF_XFML_FILE     "1413"     /* 无法将文件与类FML格式[%s]关联 */
#define    E_IOF_RECV_FILE     "1414"     /* 无法对文件类型格式[%s]进行边收边解 */
#define    E_IOF_RECV_BUF      "1415"     /* 通讯描述符或内存地址或长度非法-检查协议报文的定制是否正确 */
#define    E_IOF_PARSE_LEN     "1416"     /* 从报文的第[%d]个字节读取长度为[%d]的数据失败 */
#define    E_IOF_ITEM_PARSE    "1417"     /* 解析报文[%s]的第[%d]个格式项失败 */
#define    E_IOF_PARSE_DATA    "1418"     /* 解析报文[%s]的第[%d]个格式项的数据值失败 */
#define    E_IOF_PARSE_SIGN    "1419"     /* 从报文的第[%d]个字节读取指定标记[%s]失败 */
#define    E_IOF_EXPRTYPE      "1420"     /* 表达式[%s]返回类型与数据元素[%s]类型不相同 */
#define    E_IOF_XFML_GET      "1421"     /* 获取类FML标记集[%s]的标记[%s]失败 */
#define    E_IOF_SIGN_DEF      "1422"     /* 标记集[%s]定义错误 */
#define    E_IOF_XFMLNULL      "1423"     /* 类FML类型报文的接口[%s]未客户化 */

/* 数据元素模块           1500-1599 */
#define    E_ELEM_NOELEM       "1500"       /* 没有数据元素定义 */
#define    E_ELEM_NOELN        "1501"       /* 数据元素[%s]不存在 */
#define    E_ELEM_NOVAL        "1502"       /* 数据元素[%s]没有值 */
#define    E_ELEM_USERMEM      "1503"       /* 用户提供空间为空 */
#define    E_ELEM_COMPRESS     "1504"       /* 压缩出错 */
#define    E_ELEM_UNCOMPRESS   "1505"       /* 解压缩出错 */
#define    E_ELEM_TOOBIG       "1506"       /* 数据元素[%s]值长度[%d]超过最大长度[%d] */
#define    E_ELEM_ELEXIST      "1507"       /* 数据元素[%s]已存在 */
#define    E_ELEM_OPELTYP      "1508"       /* 不能变更常量[%s]的内容 */
#define    E_ELEM_TWOELTYP     "1509"       /* 数据元素[%s]和[%s]的类型不一致 */
#define    E_ELEM_BLDBUF       "1510"       /* 组织数据元素池数据到缓冲区错误 */
#define    E_ELEM_BUFDATA      "1511"       /* 分解缓冲区数据到数据元素池错误 */
#define    E_ELEM_DATALEN      "1512"       /* 数据元素[%s]存值长度[%d]错误 */
#define    E_ELEM_NOEXIST      "1513"       /* [%s]定制的数据元[%s]不存在 */
#define    E_ELEM_TYPE         "1514"       /* 取数据元[%s]的类型失败 */
#define    E_ELEM_TYPELEN      "1515"       /* 取数据元[%s]类型[%d][%d]折换长度失败 */
#define    E_ELEM_DEIDX        "1516"       /* 下标数据元素[%s]值[%d]不能小与零 */

#endif
