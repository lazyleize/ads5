#ifndef __COMM_AUTH_H
#define __COMM_AUTH_H
#define BOOL  int
#define TRUE  1
#define FALSE 0

char sql[20480];

/*-----------------------------------------------------------------------
 * Function Name: CommAuthGetUidByName
 *          Desc: 根据用户名查询UID
 *          Auth: JiaYeHui
 *          Date: 2014-01-22
 *-----------------------------------------------------------------------*/
short CommAuthGetUidByName(char *uin,char *uid);

/*-----------------------------------------------------------------------
 * Function Name: CommAuthGetUidByMobile
 *          Desc: 根据手机号查询UID
 *          Auth: JiaYeHui
 *          Date: 2014-01-20
 *-----------------------------------------------------------------------*/
short CommAuthGetUidByMobile(char *uin,char *uid);

/*-----------------------------------------------------------------------
 * Function Name: CommAuthGetUidByEmail
 *          Desc: 根据邮箱查询UID
 *          Auth: JiaYeHui
 *          Date: 2014-01-22
 *-----------------------------------------------------------------------*/
short CommAuthGetUidByEmail(char *uin,char *uid);

/*-----------------------------------------------------------------------
 * Function Name: CommAuthGetUidByUin
 *          Desc: 根据UIN查询UID
 *          Auth: JiaYeHui
 *          Date: 2014-01-22
 *-----------------------------------------------------------------------*/
short CommAuthGetUidByUin(char *uin,char *uid);

/*-----------------------------------------------------------------------
 * Function Name: CommCheckVericode
 *          Desc: 检查手机验证码
 *          Auth: Jerry
 *          Date: 2014-04-22
 *-----------------------------------------------------------------------*/
short CommCheckVericode(char *mobile,char *vericode);

/*-----------------------------------------------------------------------
 * Function Name: CommAppAuthGetUidByName
 *          Desc: 根据用户名查询UID
 *          Auth: LeiZe
 *          Date: 2022-06-22
 *-----------------------------------------------------------------------*/
short CommAppAuthGetUidByName(char *name);


/*-----------------------------------------------------------------------
 * Function Name: CommAuthFactory
 *          Desc: 查询工厂ID是否存在
 *          Auth: leize
 *          Date: 2022-01-22
 *-----------------------------------------------------------------------*/
short CommAuthFactory(char *factory_id);

/*-----------------------------------------------------------------------
 * Function Name: CommGetFactoryById
 *          Desc: 获取工厂名称
 *          Auth: LeiZe
 *          Date: 2022-06-22
 *-----------------------------------------------------------------------*/
short CommGetFactoryById(char *factory_id,char* factory);

/*-----------------------------------------------------------------------
 * Function Name: CommGetFactoryCentorId
 *          Desc: 获取工厂中心的ID
 *          Auth: LeiZe
 *          Date: 2022-06-22
 *-----------------------------------------------------------------------*/
short CommGetFactoryCentorId(char *factory_id);

#endif 
