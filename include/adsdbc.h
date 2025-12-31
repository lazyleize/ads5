#ifndef    _dbc_h_
#define    _dbc_h_

int add_rec(char * table_name,char *table_stru);
int del_rec(char * table_name,char *table_stru);
int update_rec(char * table_name,char *table_stru);
int sel_uni_rec(char * table_name,char *table_stru);
int sel_param(char * table_name,char *table_stru);
int sel_uni_sign(char * table_name,char *table_stru);

#endif
