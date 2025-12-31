
#ifndef _fn_mbase_h
#define _fn_mbase_h

//给gypay_session_set函数调用，将t_gypay_uid_account数据刷入内存
int gypay_session_set_t1();

//给gypay_session_set函数调用，将t_gypay_app_info数据刷入内存
int gypay_session_set_t2();

//给gypay_session_set函数调用，将t_gypay_cmer_channel数据刷入内存
int gypay_session_set_t3();

//给gypay_session_set函数调用，将t_gypay_pay_mode数据刷入内存
int gypay_session_set_t4();

//给gypay_session_set函数调用，将t_gypay_cmer_info数据刷入内存
int gypay_session_set_t5();


//给gypay_session_get函数调用，将t_gypay_uid_account数据从内存取出
int gypay_session_get_t1();

//给gypay_session_get函数调用，将t_gypay_app_info数据从内存取出
int gypay_session_get_t2();

//给gypay_session_get函数调用，将t_gypay_cmer_channel数据从内存取出
int gypay_session_get_t3();

//给gypay_session_get函数调用，将t_gypay_pay_mode数据从内存取出
int gypay_session_get_t4();

//给gypay_session_get函数调用，将t_gypay_cmer_info数据从内存取出
int gypay_session_get_t5();

#endif
