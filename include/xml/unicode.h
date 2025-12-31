#ifndef __UNICODE_H__
#define __UNICODE_H__

int ads_utf8togb2312(const char* utf8, int len, char *temp);
int ads_gb2312toutf8(const char* gb2312, int len, char *temp);

#endif
