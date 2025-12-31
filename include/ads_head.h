/*********************************************
项目名称:ADS支付系统
版    本:V1.0
文件名称:ads_head.h
文件描述:ADS通用头文件
**********************************************/

#ifndef __ADS_HEAD_H__
#define __ADS_HEAD_H__

/*---系统-----*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>
#include <stdarg.h>
#include <sys/socket.h>
#include <sys/errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/times.h>

/*---xml-----*/
#include "xml/xml.h"
#include "xml/xmle.h"
#include "xml/xmlrel.h"
#include "xml/unicode.h"

/*---公共----*/
#include "adsstruct.h"
#include "rsparameter.h"
#include "db_stru.h"
#include "ipcdefine.h"
#include "hsmcmd.h"
#include "dataconst.h"
#include "iso8583.h"
#include "xmlapi.h"
#include "errmsg.h"
#include "packet.h"
#include "adsmon.h"

/*---函数----*/
#include "fn.h"

/*---tcp-----*/
#include "tcp/sysunix.h"
#include "tcp/adsdef.h"
#include "tcp/adsresp.h"
#include "tcp/adstcp.h"

/*---enc-----*/
#include "adsenc.h"

/*---http-----*/
#include "adshttp.h"

/*---adsdb-----*/
#include "mysql/mysql.h"
#include "mysql/errmsg.h"
#include <mysql/mysqld_error.h>
#include "dbini.h"

/*---mbase-----*/
#include "mbase.h"

#endif
