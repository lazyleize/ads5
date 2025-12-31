#ifndef __XMLREL_H__
#define __XMLREL_H__

#include <sys/types.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "xml.h"
#include "xmle.h"

/************************************************************************
函数声明:
int rxml_GetElement(HXMLTREE hXML,
                    const char *szElementName,
                    char *pucElementBuff,
                    const size_t uiElementBuffSize ,char * sRelPath)
函数功能:
对XML数据访问封装,根据路径访问节点或属性，支持GAPS应用相对路径
输入参数: 
    hXML
                指定XML设备句柄
        szElementName
              
              节点路径表示:
              
                指定在XML结构要获取的元素的名称，形如"/PRIVATE|2/电费单价|0"
                "/NAME1|IDX1/NAME2|IDX2/.../NAMEn|IDXn"
                NMAE    指定每一层元素名,
                IDX             指定每一层元素在同名兄弟元素中的排序位置。
                        如果iIndex为0，表示取最后一个元素，
                        如果为1，2，3……，表示取相应编号的元素。
                        缺省为1
              属性路径表示:
                先由节点指定规则指定在XML结构中的节点。
                在通过@符号指定节点的属性。
                形如"/PRIVATE|2/电费单价@单位
                "/PRIVATE|2/电费单价"指定节点路径，"@单位"指定节点属性。
        pucElementBuff
                接收获取元素值的缓冲区指针
        iElementBuffSize
                缓冲区大小
  sRelPath 相对路径
返    回: 
        成功    返回SUCC
        失败    返回FAIL    
限    制:
项 目 组:中间业务产品研发组
程 序 员:中间业务产品研发组
发布日期:2000年01月01日
修改日期:2002年04月01日
例:
************************************************************************/
int rxml_GetElement(HXMLTREE hXML,
                   const char *szElementName,
                   char *pucElementBuff,
                   const size_t uiElementBuffSize ,char * sRelPath);


/************************************************************************
函数声明:
int rxml_SetElement( HXMLTREE hXML,
                     const char *szElementName,
                     const char *szElementValue ,char * sRelPath)
函数功能:
对XML数据访问封装,根据路径设置节点或属性值,支持GAPS应用相对路径
 在XML树中设置一个叶子节点或某一节点上的属性
                叶子节点(数据节点)可以重复存在
                如果该节点不存在, 添加该节点;
                        如果路径节点不存在, 则连同这些节点一起添加
                如果该节点已存在, 修改该节点数据;
输入参数: 
        hXML
                指定XML设备句柄
        szElementName
              节点路径表示:
              
                指定在XML结构要获取的元素的名称，形如"/PRIVATE|2/电费单价|0"
                "/NAME1|IDX1/NAME2|IDX2/.../NAMEn|IDXn"
                NMAE    指定每一层元素名,
                IDX             指定每一层元素在同名兄弟元素中的排序位置。
                        如果iIndex为0，表示取最后一个元素，
                        如果为1，2，3……，表示取相应编号的元素。
                        缺省为1
              属性路径表示:
                先由节点指定规则指定在XML结构中的节点。
                在通过@符号指定节点的属性。
                形如"/PRIVATE|2/电费单价@单位
                "/PRIVATE|2/电费单价"指定节点路径，"@单位"指定节点属性。
        szElementValue
                待设置的元素值指针
                节点分为数据节点和属性节点
  sRelPath 相对路径
返    回: 
        成功    返回SUCC
        失败    返回FAIL   
限    制:
项 目 组:中间业务产品研发组
程 序 员:中间业务产品研发组
发布日期:2000年01月01日
修改日期:2002年04月01日
例:
************************************************************************/
int rxml_SetElement( HXMLTREE hXML,
                   const char *szElementName,
                   const char *szElementValue ,char * sRelPath);



/************************************************************************
函数声明:
int radsxml_SetBinElement(HXMLTREE hXML,const char *szElementName,    
                         char *szElementValue,int szElementLen,char * sRelPath)
函数功能:
设置xml中项目值，转换实际ASCII内容数据以字符hex存储。
支持GAPS应用相对路径
输入参数: 
    HXMLTREE hXML   xml的句柄值
    const char *szElementName 节点路径表示
    const *szElementValue,  原值缓冲
    int szElementLen    原值长度

  sRelPath 相对路径
返    回: 
        成功    返回SUCC
        失败    返回FAIL   
限    制:
项 目 组:中间业务产品研发组
程 序 员:中间业务产品研发组
发布日期:2000年01月01日
修改日期:2002年04月01日
例:
************************************************************************/
int radsxml_SetBinElement(HXMLTREE hXML,const char *szElementName,    
                         char *szElementValue,int szElementLen,char * sRelPath);


/************************************************************************
函数声明:
int radsxml_GetBinElement(HXMLTREE hXML,const char *szElementName,
                         char *pucElementBuff,const size_t uiElementBuffSize ,
                         char * sRelPath)
函数功能:
把xml中以字符hex存储的内容转换为实际的ASCII内容数据,支持GAPS应用相对路径
输入参数: 
    HXMLTREE hXML   XML句柄
    const *szElementName  节点路径表示
    char *pucElementBuff, 取值缓冲
    const size_t uiElementBuffSize  缓冲长度
  sRelPath 相对路径
返    回: 
    >=0 取到值,并放入缓冲的长度
    FAIL 失败
限    制:
项 目 组:中间业务产品研发组
程 序 员:中间业务产品研发组
发布日期:2000年01月01日
修改日期:2002年04月01日
例:
************************************************************************/
int radsxml_GetBinElement(HXMLTREE hXML,const char *szElementName,
                         char *pucElementBuff,const size_t uiElementBuffSize,
                         char * sRelPath);




/************************************************************************
函数声明:
int radsxml_ParseXMLString(HXMLTREE hXML,char * sexp,int isize,char * sRelPath)
函数功能:
处理输入的串中的XML项目，用确定值进行替换，支持GAPS应用相对路径
输入参数: 
      HXMLTREE hXML   XML句柄
      const char *pstrbuf, 原输入串缓冲
      int isize;缓冲大小。      
    如果'[' 间所指节点不存在则返回‘’.符号'\'为'[',']'的转意符。
  sRelPath 相对路径
返    回: 
        成功    返回SUCC
        失败    返回FAIL    
限    制:
项 目 组:中间业务产品研发组
程 序 员:中间业务产品研发组
发布日期:2000年01月01日
修改日期:2002年04月01日
例:
************************************************************************/
int radsxml_ParseXMLString(HXMLTREE hXML,char * sexp,int isize,char * sRelPath);


int radsxml_ItemToString(HXMLTREE hXML,char * sexp,int isize,char * sRelPath);


/************************************************************************
函数声明:
int rxml_ElementExist( HXMLTREE hXML, const char *szElementName,char * sRelPath)
函数功能:
判断XML树中指定节点是否存在，支持GAPS应用相对路径
输入参数: 
  hXML
    指定XML设备句柄
  szElementName
    指定在XML结构要删除的元素的名称，形如"/PRIVATE|2/电费单价|0"
    "/NAME1|IDX1/NAME2|IDX2/.../NAMEn|IDXn"
    NMAE  指定每一层元素名,
    IDX   指定每一层元素在同名兄弟元素中的排序位置。
      如果iIndex为0，表示取最后一个元素，
      如果为1，2，3……，表示取相应编号的元素。
      缺省为1
  sRelPath 相对路径
返    回: 
  成功  存在,返回1; 不存在,返回0
  失败  返回FAIL
限    制:
项 目 组:中间业务产品研发组
程 序 员:中间业务产品研发组
发布日期:2000年01月01日
修改日期:2002年04月01日
例:
************************************************************************/
int rxml_ElementExist( HXMLTREE hXML, const char *szElementName,char * sRelPath);


/************************************************************************
函数声明:
int rxml_DelElement(HXMLTREE hXML, const char *szElementName,char * sRelPath)
函数功能:
删除XML树中指定节点数据，支持GAPS应用相对路径
输入参数: 
  hXML
    指定XML设备句柄
  szElementName
    指定在XML结构要删除的元素的名称，形如"/PRIVATE|2/电费单价|0"
    "/NAME1|IDX1/NAME2|IDX2/.../NAMEn|IDXn"
    NMAE  指定每一层元素名,
    IDX   指定每一层元素在同名兄弟元素中的排序位置。
      如果iIndex为0，表示取最后一个元素，
      如果为1，2，3……，表示取相应编号的元素。
      缺省为1
  sRelPath 相对路径
返    回: 
  成功  返回SUCC
  失败  返回FAIL
限    制:
项 目 组:中间业务产品研发组
程 序 员:中间业务产品研发组
发布日期:2000年01月01日
修改日期:2002年04月01日
例:
************************************************************************/
int rxml_DelElement(HXMLTREE hXML, const char *szElementName,char * sRelPath);



/************************************************************************
函数声明:
int rxml_ElementCount( HXMLTREE hXML, const char *szElementName,char * sRelPath)
函数功能:
统计XML树中指定节点元素同一层上的个数，支持GAPS应用相对路径
输入参数: 
  hXML
    指定XML设备句柄
  szElementName
    指定在XML结构要统计的元素的名称，形如"/PRIVATE|2/电费单价"
    "/NAME1|IDX1/NAME2|IDX2/.../NAMEn|IDXn/FINDNAME"
    NMAE  指定每一层元素名,
    IDX   指定每一层元素在同名兄弟元素中的排序位置。
      如果iIndex为0，表示取最后一个元素，
      如果为1，2，3……，表示取相应编号的元素。
      缺省为1
  sRelPath 相对路径
返    回: 
  成功  返回个数
  失败  返回FAIL
限    制:
项 目 组:中间业务产品研发组
程 序 员:中间业务产品研发组
发布日期:2000年01月01日
修改日期:2002年04月01日
例:
************************************************************************/
int rxml_ElementCount( HXMLTREE hXML, const char *szElementName,char * sRelPath);


/************************************************************************
函数声明:
int rxml_ImportXMLString( HXMLTREE hXML, const char *szImportXML,
                            const char *szImportName,char * sRelPath)
函数功能:
倒入子xml树内容数据到指定节点
输入参数: 
  hXML
    指定接收导入XML设备句柄
  szImportXMLString
    XML格式字串指针
  szImportName
    指定在XML结构接收导入的位置的元素的名称，形如"/PRIVATE|2/电费单价|0"
    "/NAME1|IDX1/NAME2|IDX2/.../NAMEn|IDXn"
    NMAE  指定每一层元素名,
    IDX   指定每一层元素在同名兄弟元素中的排序位置。
      如果iIndex为0，表示取最后一个元素，
      如果为1，2，3……，表示取相应编号的元素。
      缺省为1
    如果为NULL或""，则导入在根节点下
  sRelPath 相对路径
返    回: 
        成功    返回SUCC
        失败    返回FAIL    
限    制:
项 目 组:中间业务产品研发组
程 序 员:中间业务产品研发组
发布日期:2000年01月01日
修改日期:2002年04月01日
例:
************************************************************************/
int rxml_ImportXMLString( HXMLTREE hXML, const char *szImportXML,
                          const char *szImportName,char * sRelPath);

/************************************************************************
组件函数名称: ADSPKG_XmlImport
组件名称: 外部XML报文直接导入组件
组件功能:
  从存放外部XML报文的节点直接导入XML文本，挂接到指定的内部XML节点下

组件参数:
  序号 参数名称     资源类别     缺省值   是否可空  参数说明
  1    目标父节点   XML元素资源                     外部的XML串导入到该节点下
  2    导入方式     字符串            0             导入方式,0覆盖,1增加,缺省为覆盖
  3    外部报文存放路径 XML元素资源 /commbuf        缺省的系统报文存放节点为/commbuf
************************************************************************/
int ADSPKG_XmlImport(HXMLTREE lXmlhandle, char *sDestnode, char *sMode, char *sCommbuf);

#endif

