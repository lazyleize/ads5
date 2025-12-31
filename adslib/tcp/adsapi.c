/*
 * adsapi.c - ADS API模块
 */

#include "adstcp.h"
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/stat.h>
#include <dirent.h>
#include <stdlib.h>

void ads_daemon_start()
{
    pid_t pid = fork();
    if (pid < 0) {
        exit(1);
    } else if (pid > 0) {
        exit(0); // 父进程退出
    }
    
    // 子进程继续
    setsid();
    
    // 再次fork确保不是session leader
    pid = fork();
    if (pid < 0) {
        exit(1);
    } else if (pid > 0) {
        exit(0);
    }
    
    // 改变工作目录
    chdir("/");
    
    // 关闭文件描述符
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
    
    // 重定向到/dev/null
    open("/dev/null", O_RDONLY);
    open("/dev/null", O_WRONLY);
    open("/dev/null", O_WRONLY);
}

int ads_rtvjob(char *jobname)
{
    if (!jobname) return -1;
    
    char cmd[256];
    sprintf(cmd, "pgrep -f %s | wc -l", jobname);
    
    FILE *fp = popen(cmd, "r");
    if (!fp) return -1;
    
    int count = 0;
    fscanf(fp, "%d", &count);
    pclose(fp);
    
    return count;
}

void ads_get_dttm(char *chp, char type)
{
    if (!chp) return;
    
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    
    switch (type) {
        case 'D': // 日期
            sprintf(chp, "%04d%02d%02d", 
                    tm_info->tm_year + 1900, 
                    tm_info->tm_mon + 1, 
                    tm_info->tm_mday);
            break;
        case 'T': // 时间
            sprintf(chp, "%02d%02d%02d", 
                    tm_info->tm_hour, 
                    tm_info->tm_min, 
                    tm_info->tm_sec);
            break;
        case 'S': // 时间戳
            sprintf(chp, "%ld", now);
            break;
        default:
            sprintf(chp, "%04d%02d%02d%02d%02d%02d", 
                    tm_info->tm_year + 1900, 
                    tm_info->tm_mon + 1, 
                    tm_info->tm_mday,
                    tm_info->tm_hour, 
                    tm_info->tm_min, 
                    tm_info->tm_sec);
            break;
    }
}

void *ads_signal(int signum, void (*handler)(int))
{
    struct sigaction act, oldact;
    act.sa_handler = handler;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;
    
    if (sigaction(signum, &act, &oldact) < 0) {
        return SIG_ERR;
    }
    
    return (void*)oldact.sa_handler;
}

int ads_chkfile_exist(char *filepath, char *filename, int flag)
{
    if (!filename) return -1;
    
    char fullpath[1024];
    if (flag == 0) {
        strcpy(fullpath, filename);
    } else {
        if (filepath) {
            sprintf(fullpath, "%s/%s", filepath, filename);
        } else {
            strcpy(fullpath, filename);
        }
    }
    
    struct stat st;
    return (stat(fullpath, &st) == 0) ? 0 : -1;
}

char *ads_itoa(int i, char *outstr)
{
    if (!outstr) return NULL;
    sprintf(outstr, "%d", i);
    return outstr;
}

char *ads_ltoa(long l, char *outstr)
{
    if (!outstr) return NULL;
    sprintf(outstr, "%ld", l);
    return outstr;
}
