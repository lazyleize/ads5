#ifndef _divapi_h
#define _divapi_h

/*DIV->FIX*/
int tran_div_1(TransTab * pTran,char ** pBuffer,char * pInput,int iInput,char * pOutput);

/*FIX->DIV*/
int tran_div_2(TransTab * pTran,char ** pBuffer,char * pInput,int iInput,char * pOutput);

#endif
