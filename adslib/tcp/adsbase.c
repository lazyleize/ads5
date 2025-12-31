/*
 * adsbase.c - ADS基础功能模块
 */

#include "adstcp.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/time.h>

/* ADSLOG */
int adserreg(int level, char *msg, int len, ...)
{
    // 简化的日志注册
    return E_OK;
}

int adserregs(int level, char *msg, int len, ...)
{
    // 简化的日志注册
    return E_OK;
}

int adserrlog(char *file, char *func, int line, char *msg, ...)
{
    // 简化的错误日志
    printf("[%s:%s:%d] %s\n", file, func, line, msg);
    return E_OK;
}

/* ADSBASE */
int ads_isnum(char *_str)
{
    if (!_str) return 0;
    while (*_str) {
        if (!isdigit(*_str)) return 0;
        _str++;
    }
    return 1;
}

int ads_ischar(char *_str)
{
    if (!_str) return 0;
    while (*_str) {
        if (!isalpha(*_str)) return 0;
        _str++;
    }
    return 1;
}

int ads_isnumchar(char *_str)
{
    if (!_str) return 0;
    while (*_str) {
        if (!isalnum(*_str)) return 0;
        _str++;
    }
    return 1;
}

size_t ads_align_8(size_t num)
{
    return ((num + 7) & ~7);
}

char *ads_ltrim(char *str)
{
    if (!str) return str;
    while (isspace(*str)) str++;
    return str;
}

char *ads_rtrim(char *str)
{
    if (!str) return str;
    char *end = str + strlen(str) - 1;
    while (end > str && isspace(*end)) end--;
    *(end + 1) = '\0';
    return str;
}

char *ads_trimall(char *str)
{
    if (!str) return str;
    char *src = str;
    char *dst = str;
    
    while (*src) {
        if (!isspace(*src)) {
            *dst++ = *src;
        }
        src++;
    }
    *dst = '\0';
    return str;
}

char *ads_ldelzero(char *str)
{
    if (!str) return str;
    while (*str == '0' && *(str + 1)) str++;
    return str;
}

char *ads_rdelcomment(char *str)
{
    if (!str) return str;
    char *p = strchr(str, '#');
    if (p) *p = '\0';
    return str;
}

int ads_hextoasc(char *strx, unsigned char *xstr)
{
    if (!strx || !xstr) return -1;
    
    int len = strlen(strx);
    if (len % 2 != 0) return -1;
    
    for (int i = 0; i < len; i += 2) {
        char hex[3] = {strx[i], strx[i+1], 0};
        xstr[i/2] = (unsigned char)strtol(hex, NULL, 16);
    }
    return len / 2;
}

int ads_asctohex(char *szAsc, int num, char *szHexBuf, int size)
{
    if (!szAsc || !szHexBuf || size < num * 2) return 0;
    
    for (int i = 0; i < num; i++) {
        sprintf(szHexBuf + i * 2, "%02X", (unsigned char)szAsc[i]);
    }
    return num * 2;
}

char *ads_strchr(char *_str, char _ch)
{
    if (!_str) return NULL;
    
    char *p = _str;
    while (*p) {
        if (*p == '\\' && *(p+1) == _ch) {
            p += 2;
            continue;
        }
        if (*p == _ch) return p;
        p++;
    }
    return NULL;
}

int ads_char_num(char *str, char ch)
{
    if (!str) return 0;
    int count = 0;
    while (*str) {
        if (*str == ch) count++;
        str++;
    }
    return count;
}

char **ads_strsplit(char *str, char deli, int *spnum)
{
    if (!str || !spnum) return NULL;
    
    *spnum = ads_char_num(str, deli) + 1;
    char **result = malloc(*spnum * sizeof(char*));
    if (!result) return NULL;
    
    int i = 0;
    char *start = str;
    char *p = str;
    
    while (*p) {
        if (*p == deli) {
            int len = p - start;
            result[i] = malloc(len + 1);
            if (result[i]) {
                strncpy(result[i], start, len);
                result[i][len] = '\0';
            }
            i++;
            start = p + 1;
        }
        p++;
    }
    
    // 最后一个
    int len = p - start;
    result[i] = malloc(len + 1);
    if (result[i]) {
        strncpy(result[i], start, len);
        result[i][len] = '\0';
    }
    
    return result;
}

char *ads_getdivstr(char *str, char *delimit, int *pos)
{
    if (!str || !delimit || !pos) return NULL;
    
    char *p = str;
    int current_pos = 0;
    
    while (*p && current_pos < *pos) {
        if (strstr(p, delimit) == p) {
            current_pos++;
            p += strlen(delimit);
        } else {
            p++;
        }
    }
    
    if (current_pos == *pos) {
        char *end = strstr(p, delimit);
        if (end) {
            int len = end - p;
            char *result = malloc(len + 1);
            if (result) {
                strncpy(result, p, len);
                result[len] = '\0';
                return result;
            }
        } else {
            return strdup(p);
        }
    }
    
    return NULL;
}

char *ads_basename(char *path)
{
    if (!path) return NULL;
    char *p = strrchr(path, '/');
    return p ? p + 1 : path;
}

char *ads_dirname(char *path)
{
    if (!path) return NULL;
    char *p = strrchr(path, '/');
    if (p) {
        *p = '\0';
        return path;
    }
    return ".";
}

int ads_isdir(char *_pathname)
{
    if (!_pathname) return 0;
    struct stat st;
    return (stat(_pathname, &st) == 0 && S_ISDIR(st.st_mode));
}

int ads_mkdir(char *path)
{
    if (!path) return -1;
    
    char *p = path;
    char temp[1024];
    int len = 0;
    
    while (*p) {
        if (*p == '/') {
            if (len > 0) {
                temp[len] = '\0';
                mkdir(temp, 0755);
            }
        } else {
            temp[len++] = *p;
        }
        p++;
    }
    
    if (len > 0) {
        temp[len] = '\0';
        return mkdir(temp, 0755);
    }
    
    return 0;
}

void ads_toupper(char *s)
{
    if (!s) return;
    while (*s) {
        *s = toupper(*s);
        s++;
    }
}

void ads_tolower(char *s)
{
    if (!s) return;
    while (*s) {
        *s = tolower(*s);
        s++;
    }
}

int ads_hasspace(char *_str)
{
    if (!_str) return 0;
    while (*_str) {
        if (isspace(*_str)) return 1;
        _str++;
    }
    return 0;
}

long ads_getfilesize(char *filename)
{
    if (!filename) return -1;
    struct stat st;
    if (stat(filename, &st) == 0) {
        return st.st_size;
    }
    return -1;
}

double ads_get_ctime()
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1000000.0;
}

void ads_get_date_time(char *fmt, char *dt_buf)
{
    if (!fmt || !dt_buf) return;
    
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    
    char *p = fmt;
    char *q = dt_buf;
    
    while (*p) {
        switch (*p) {
            case 'y': sprintf(q, "%04d", tm_info->tm_year + 1900); q += 4; break;
            case 'm': sprintf(q, "%02d", tm_info->tm_mon + 1); q += 2; break;
            case 'd': sprintf(q, "%02d", tm_info->tm_mday); q += 2; break;
            case 'h': sprintf(q, "%02d", tm_info->tm_hour); q += 2; break;
            case 'n': sprintf(q, "%02d", tm_info->tm_min); q += 2; break;
            case 's': sprintf(q, "%02d", tm_info->tm_sec); q += 2; break;
            case 'u': sprintf(q, "%03d", 0); q += 3; break; // 毫秒
            default: *q++ = *p; break;
        }
        p++;
    }
    *q = '\0';
}

int ads_get_year(char *date_str)
{
    if (!date_str || strlen(date_str) < 4) return 0;
    return atoi(date_str);
}

int ads_get_month(char *date_str)
{
    if (!date_str || strlen(date_str) < 6) return 0;
    return atoi(date_str + 4);
}

int ads_get_day(char *date_str)
{
    if (!date_str || strlen(date_str) < 8) return 0;
    return atoi(date_str + 6);
}

int ads_get_mon_end(int year, int mon)
{
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if (mon < 1 || mon > 12) return 0;
    
    if (mon == 2 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)) {
        return 29;
    }
    
    return days[mon - 1];
}

void ads_div_mon(char *start_date, int nmon, char *date_buf)
{
    if (!start_date || !date_buf) return;
    
    int year = ads_get_year(start_date);
    int month = ads_get_month(start_date);
    int day = ads_get_day(start_date);
    
    month += nmon;
    while (month > 12) {
        month -= 12;
        year++;
    }
    while (month < 1) {
        month += 12;
        year--;
    }
    
    int max_day = ads_get_mon_end(year, month);
    if (day > max_day) day = max_day;
    
    sprintf(date_buf, "%04d%02d%02d", year, month, day);
}

void ads_div_day(char *start_date, int nday, char *date_buf)
{
    if (!start_date || !date_buf) return;
    
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    
    // 简化的日期计算
    sprintf(date_buf, "%04d%02d%02d", 
            tm_info->tm_year + 1900, 
            tm_info->tm_mon + 1, 
            tm_info->tm_mday);
}

void ads_div_year(char *start_date, int nyear, char *date_buf)
{
    if (!start_date || !date_buf) return;
    
    int year = ads_get_year(start_date);
    int month = ads_get_month(start_date);
    int day = ads_get_day(start_date);
    
    year += nyear;
    
    int max_day = ads_get_mon_end(year, month);
    if (day > max_day) day = max_day;
    
    sprintf(date_buf, "%04d%02d%02d", year, month, day);
}

void ads_get_time(tTimeStru *tstru)
{
    if (!tstru) return;
    
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    
    sprintf(tstru->year, "%04d", tm_info->tm_year + 1900);
    sprintf(tstru->month, "%02d", tm_info->tm_mon + 1);
    sprintf(tstru->day, "%02d", tm_info->tm_mday);
    sprintf(tstru->hour, "%02d", tm_info->tm_hour);
    sprintf(tstru->minute, "%02d", tm_info->tm_min);
    sprintf(tstru->second, "%02d", tm_info->tm_sec);
}

char *ads_getdate(char *_time_str)
{
    if (!_time_str) return NULL;
    
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    sprintf(_time_str, "%04d%02d%02d", 
            tm_info->tm_year + 1900, 
            tm_info->tm_mon + 1, 
            tm_info->tm_mday);
    return _time_str;
}

char *ads_gettime(char *_time_str)
{
    if (!_time_str) return NULL;
    
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    sprintf(_time_str, "%02d%02d%02d", 
            tm_info->tm_hour, 
            tm_info->tm_min, 
            tm_info->tm_sec);
    return _time_str;
}

int ads_isleap(int _year)
{
    return ((_year % 4 == 0 && _year % 100 != 0) || _year % 400 == 0);
}

int ads_diff_day(char *_start_date, char *_end_date)
{
    if (!_start_date || !_end_date) return 0;
    
    // 简化的日期差计算
    return 0;
}

char *ads_translate_date(char *strdate, char *destdate)
{
    if (!strdate || !destdate) return NULL;
    
    char *p = strdate;
    char *q = destdate;
    
    while (*p) {
        if (isdigit(*p)) {
            *q++ = *p;
        }
        p++;
    }
    *q = '\0';
    return destdate;
}

int ads_diff_sec(char *_start_datetime, char *_end_datetime)
{
    if (!_start_datetime || !_end_datetime) return 0;
    
    // 简化的时间差计算
    return 0;
}

void ads_hex_to_file(char *file, char *prompt, char *data, int len, char flag)
{
    if (!file || !data) return;
    
    FILE *fp = fopen(file, flag ? "a" : "w");
    if (fp) {
        if (prompt) fprintf(fp, "%s\n", prompt);
        for (int i = 0; i < len; i++) {
            fprintf(fp, "%02X", (unsigned char)data[i]);
        }
        fprintf(fp, "\n");
        fclose(fp);
    }
}

void ads_conv_str(unsigned char *sstr, unsigned char *dstr, int *dlen)
{
    if (!sstr || !dstr || !dlen) return;
    
    unsigned char *src = sstr;
    unsigned char *dst = dstr;
    int len = 0;
    
    while (*src) {
        if (*src == '\\') {
            src++;
            switch (*src) {
                case 'n': *dst++ = '\n'; break;
                case 'r': *dst++ = '\r'; break;
                case 't': *dst++ = '\t'; break;
                case '\\': *dst++ = '\\'; break;
                case 'x':
                case 'X':
                    if (isxdigit(*(src+1)) && isxdigit(*(src+2))) {
                        char hex[3] = {*(src+1), *(src+2), 0};
                        *dst++ = (unsigned char)strtol(hex, NULL, 16);
                        src += 2;
                    }
                    break;
                default:
                    if (isdigit(*src) && isdigit(*(src+1)) && isdigit(*(src+2))) {
                        char oct[4] = {*src, *(src+1), *(src+2), 0};
                        *dst++ = (unsigned char)strtol(oct, NULL, 8);
                        src += 2;
                    }
                    break;
            }
        } else {
            *dst++ = *src;
        }
        src++;
        len++;
    }
    *dst = '\0';
    *dlen = len;
}

void ads_conv_bstr(unsigned char *sstr, unsigned char *dstr, int *dlen)
{
    ads_conv_str(sstr, dstr, dlen);
}

void ads_usleep(long usec)
{
    usleep(usec);
}

void ads_numtomoney(char *in, char *out)
{
    if (!in || !out) return;
    
    // 简化的数字转中文金额
    strcpy(out, "人民币");
    strcat(out, in);
    strcat(out, "元");
}

int ads_substring(char *insrc, int istart, int ilen, char *outstr, int olen)
{
    if (!insrc || !outstr) return -1;
    
    int srclen = strlen(insrc);
    if (istart >= srclen) return -2;
    
    int copylen = (ilen > olen - 1) ? olen - 1 : ilen;
    if (istart + copylen > srclen) copylen = srclen - istart;
    
    strncpy(outstr, insrc + istart, copylen);
    outstr[copylen] = '\0';
    
    return copylen;
}

int ads_getlistbydiv(char *sFrom, int iListno, char *sTo, int sTosize, char cDiv, char cEscape)
{
    if (!sFrom || !sTo) return -2;
    
    char *p = sFrom;
    int current = 0;
    int len = 0;
    
    while (*p && current < iListno) {
        if (*p == cEscape && *(p+1) == cDiv) {
            p += 2;
            continue;
        }
        if (*p == cDiv) {
            current++;
            p++;
        } else {
            p++;
        }
    }
    
    if (current == iListno) {
        char *start = p;
        while (*p && *p != cDiv) {
            if (*p == cEscape && *(p+1) == cDiv) {
                p += 2;
            } else {
                p++;
            }
        }
        
        len = p - start;
        if (len >= sTosize) len = sTosize - 1;
        
        strncpy(sTo, start, len);
        sTo[len] = '\0';
        
        return len;
    }
    
    return -1;
}

int ads_hextoasc2(char *insrc, int num, char *outsrc, int size)
{
    if (!insrc || !outsrc || size < num) return 0;
    
    for (int i = 0; i < num; i++) {
        char hex[3] = {insrc[i*2], insrc[i*2+1], 0};
        outsrc[i] = (char)strtol(hex, NULL, 16);
    }
    return num;
}
