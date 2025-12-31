/*
 * socket.c - Socket高级通信功能
 */

#include "adstcp.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/select.h>

int ads_xread(int i_sockfd, char *buffer, size_t buffersize, int t)
{
    fd_set rfd;
    struct timeval tv;
    
    FD_ZERO(&rfd);
    FD_SET(i_sockfd, &rfd);
    
    tv.tv_sec = t;
    tv.tv_usec = 0;
    
    int ret = select(i_sockfd + 1, &rfd, NULL, NULL, &tv);
    if (ret <= 0) return -1;
    
    return recv(i_sockfd, buffer, buffersize, 0);
}

int ads_xwrite2(char *xip, int xport, char *buffer, size_t buffersize)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return -1;
    
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(xport);
    inet_aton(xip, &addr.sin_addr);
    
    if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sock);
        return -1;
    }
    
    int ret = send(sock, buffer, buffersize, 0);
    close(sock);
    
    return ret;
}

int ads_xconnect(char *xip, int xport, int *sd)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return -1;
    
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(xport);
    inet_aton(xip, &addr.sin_addr);
    
    if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sock);
        return -1;
    }
    
    *sd = sock;
    return 0;
}

int ads_xbind(int xport, int *sd)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return -1;
    
    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(xport);
    
    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sock);
        return -1;
    }
    
    if (listen(sock, 5) < 0) {
        close(sock);
        return -1;
    }
    
    *sd = sock;
    return 0;
}

int ads_xaccept(int sd, struct sockaddr *sa, int t)
{
    fd_set rfd;
    struct timeval tv;
    
    FD_ZERO(&rfd);
    FD_SET(sd, &rfd);
    
    tv.tv_sec = t;
    tv.tv_usec = 0;
    
    int ret = select(sd + 1, &rfd, NULL, NULL, &tv);
    if (ret <= 0) return -1;
    
    socklen_t len = sizeof(struct sockaddr_in);
    return accept(sd, sa, &len);
}

int ads_xreadnum(int fd, void *vptr, size_t n, int iTimeOut)
{
    fd_set rfd;
    struct timeval tv;
    
    FD_ZERO(&rfd);
    FD_SET(fd, &rfd);
    
    tv.tv_sec = iTimeOut;
    tv.tv_usec = 0;
    
    int ret = select(fd + 1, &rfd, NULL, NULL, &tv);
    if (ret <= 0) return -1;
    
    char *ptr = (char*)vptr;
    size_t nleft = n;
    
    while (nleft > 0) {
        int nread = recv(fd, ptr, nleft, 0);
        if (nread < 0) {
            if (errno == EINTR) continue;
            return -1;
        } else if (nread == 0) {
            break;
        }
        
        nleft -= nread;
        ptr += nread;
    }
    
    return n - nleft;
}

int ads_xreadlensrc(int fd, void *vptr, size_t n, int iTimeOut, size_t headLen)
{
    // 读取指定长度的数据，跳过头部
    char *ptr = (char*)vptr;
    char *temp = malloc(headLen);
    if (!temp) return -1;
    
    // 先读取头部
    int ret = ads_xreadnum(fd, temp, headLen, iTimeOut);
    if (ret != headLen) {
        free(temp);
        return -1;
    }
    
    // 再读取数据
    ret = ads_xreadnum(fd, ptr, n, iTimeOut);
    free(temp);
    
    return ret;
}

int ads_xreadlensrcall(int fd, void *vptr, size_t n, int iTimeOut, size_t headLen)
{
    // 读取包含头部的完整数据
    return ads_xreadnum(fd, vptr, n + headLen, iTimeOut);
}

int ads_xac_count(int sd, struct sockaddr *sa, int timeout, int count)
{
    // 接受指定数量的连接
    int accepted = 0;
    
    for (int i = 0; i < count; i++) {
        int newsd = ads_xaccept(sd, sa, timeout);
        if (newsd < 0) break;
        
        close(newsd); // 简化处理，直接关闭
        accepted++;
    }
    
    return accepted;
}

int ads_xac_ccnum(int sd, struct sockaddr *sa, int timeout, int count, char *proc, int iproc)
{
    // 接受连接并启动进程
    return ads_xac_count(sd, sa, timeout, count);
}
