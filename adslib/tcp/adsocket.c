/*
 * adsocket.c - ADS Socket网络通信模块
 */

#include "adstcp.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/select.h>
#include <sys/ioctl.h>
#include <sys/un.h>

typedef unsigned short u_short;
typedef unsigned int u_int;

int ads_analysis_port(char *_portstr, u_short *_port)
{
    if (!_portstr || !_port) return -1;
    
    *_port = (u_short)atoi(_portstr);
    return 0;
}

int ads_analysis_addr(char *_addrstr, u_int *_addr)
{
    if (!_addrstr || !_addr) return -1;
    
    struct in_addr addr;
    if (inet_aton(_addrstr, &addr) == 0) {
        return -1;
    }
    
    *_addr = addr.s_addr;
    return 0;
}

int ads_select(int _nfd, fd_set *_rfd, fd_set *_wfd, fd_set *_efd, struct timeval *_tv)
{
    return select(_nfd, _rfd, _wfd, _efd, _tv);
}

int ads_setnbio(int fd, int flg)
{
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) return -1;
    
    if (flg) {
        flags |= O_NONBLOCK;
    } else {
        flags &= ~O_NONBLOCK;
    }
    
    return fcntl(fd, F_SETFL, flags);
}

int ads_getsockerr(int sock)
{
    int error = 0;
    socklen_t len = sizeof(error);
    getsockopt(sock, SOL_SOCKET, SO_ERROR, &error, &len);
    return error;
}

int ads_bytesreadable(int sock)
{
    int bytes = 0;
    ioctl(sock, FIONREAD, &bytes);
    return bytes;
}

int ads_sockisreadable(int sock, int tmval)
{
    fd_set rfd;
    struct timeval tv;
    
    FD_ZERO(&rfd);
    FD_SET(sock, &rfd);
    
    tv.tv_sec = tmval;
    tv.tv_usec = 0;
    
    int ret = select(sock + 1, &rfd, NULL, NULL, &tv);
    return (ret > 0 && FD_ISSET(sock, &rfd)) ? 1 : 0;
}

int ads_closesock(int sock)
{
    return close(sock);
}

int ads_tcp_connector(u_int _addr, u_short _port)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return -1;
    
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = _addr;
    addr.sin_port = htons(_port);
    
    if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sock);
        return -1;
    }
    
    return sock;
}

int ads_tcp_aconnector(u_int _addr, u_short _port)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return -1;
    
    // 设置为非阻塞
    ads_setnbio(sock, 1);
    
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = _addr;
    addr.sin_port = htons(_port);
    
    int ret = connect(sock, (struct sockaddr*)&addr, sizeof(addr));
    if (ret < 0 && errno != EINPROGRESS) {
        close(sock);
        return -1;
    }
    
    return sock;
}

int ads_tcp_aconn(u_int _addr, u_short _port, int _tmout)
{
    int sock = ads_tcp_aconnector(_addr, _port);
    if (sock < 0) return -1;
    
    fd_set wfd;
    struct timeval tv;
    
    FD_ZERO(&wfd);
    FD_SET(sock, &wfd);
    
    tv.tv_sec = _tmout;
    tv.tv_usec = 0;
    
    int ret = select(sock + 1, NULL, &wfd, NULL, &tv);
    if (ret <= 0) {
        close(sock);
        return -1;
    }
    
    int error = ads_getsockerr(sock);
    if (error != 0) {
        close(sock);
        return -1;
    }
    
    return sock;
}

int ads_tcp_accept(int sock, u_int *_peeraddr, u_short *_peerport)
{
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);
    
    int newsock = accept(sock, (struct sockaddr*)&addr, &len);
    if (newsock < 0) return -1;
    
    if (_peeraddr) *_peeraddr = addr.sin_addr.s_addr;
    if (_peerport) *_peerport = ntohs(addr.sin_port);
    
    return newsock;
}

void ads_closeread(int sock)
{
    shutdown(sock, SHUT_RD);
}

void ads_closewrite(int sock)
{
    shutdown(sock, SHUT_WR);
}

int ads_getsndbuflen(int sock)
{
    int len = 0;
    socklen_t size = sizeof(len);
    getsockopt(sock, SOL_SOCKET, SO_SNDBUF, &len, &size);
    return len;
}

int ads_getrcvbuflen(int sock)
{
    int len = 0;
    socklen_t size = sizeof(len);
    getsockopt(sock, SOL_SOCKET, SO_RCVBUF, &len, &size);
    return len;
}

int ads_send_nbytes(int sock, void *buf, int len)
{
    int sent = 0;
    char *data = (char*)buf;
    
    while (sent < len) {
        int ret = send(sock, data + sent, len - sent, 0);
        if (ret <= 0) return -1;
        sent += ret;
    }
    
    return sent;
}

int ads_recv_nbytes(int sock, void *buf, int len, int tmot)
{
    fd_set rfd;
    struct timeval tv;
    
    FD_ZERO(&rfd);
    FD_SET(sock, &rfd);
    
    tv.tv_sec = tmot;
    tv.tv_usec = 0;
    
    int ret = select(sock + 1, &rfd, NULL, NULL, &tv);
    if (ret <= 0) return -1;
    
    return recv(sock, buf, len, 0);
}

int ads_peek_nbytes(int sock, void *buf, int len, int tmot)
{
    fd_set rfd;
    struct timeval tv;
    
    FD_ZERO(&rfd);
    FD_SET(sock, &rfd);
    
    tv.tv_sec = tmot;
    tv.tv_usec = 0;
    
    int ret = select(sock + 1, &rfd, NULL, NULL, &tv);
    if (ret <= 0) return -1;
    
    return recv(sock, buf, len, MSG_PEEK);
}

int ads_tcp_listener(int *sockid, u_int _addr, u_short _port)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return -1;
    
    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = _addr;
    addr.sin_port = htons(_port);
    
    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sock);
        return -1;
    }
    
    if (listen(sock, 5) < 0) {
        close(sock);
        return -1;
    }
    
    *sockid = sock;
    return 0;
}

int ads_recv_fileds(int sockfd, int *fd, void *info, int infolen)
{
    // Unix域socket文件描述符传递
    struct msghdr msg;
    struct iovec iov;
    char ctrl_buf[CMSG_SPACE(sizeof(int))];
    
    iov.iov_base = info;
    iov.iov_len = infolen;
    
    msg.msg_name = NULL;
    msg.msg_namelen = 0;
    msg.msg_iov = &iov;
    msg.msg_iovlen = 1;
    msg.msg_control = ctrl_buf;
    msg.msg_controllen = sizeof(ctrl_buf);
    
    int ret = recvmsg(sockfd, &msg, 0);
    if (ret < 0) return -1;
    
    struct cmsghdr *cmsg = CMSG_FIRSTHDR(&msg);
    if (cmsg && cmsg->cmsg_type == SCM_RIGHTS) {
        *fd = *(int*)CMSG_DATA(cmsg);
    }
    
    return ret;
}

int ads_send_fileds(int sockfd, int fd, void *info, int infolen)
{
    // Unix域socket文件描述符传递
    struct msghdr msg;
    struct iovec iov;
    char ctrl_buf[CMSG_SPACE(sizeof(int))];
    
    iov.iov_base = info;
    iov.iov_len = infolen;
    
    msg.msg_name = NULL;
    msg.msg_namelen = 0;
    msg.msg_iov = &iov;
    msg.msg_iovlen = 1;
    msg.msg_control = ctrl_buf;
    msg.msg_controllen = sizeof(ctrl_buf);
    
    struct cmsghdr *cmsg = CMSG_FIRSTHDR(&msg);
    cmsg->cmsg_level = SOL_SOCKET;
    cmsg->cmsg_type = SCM_RIGHTS;
    cmsg->cmsg_len = CMSG_LEN(sizeof(int));
    *(int*)CMSG_DATA(cmsg) = fd;
    
    return sendmsg(sockfd, &msg, 0);
}

int ads_sp_listener(int *sockid, char *path)
{
    int sock = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock < 0) return -1;
    
    struct sockaddr_un addr;
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, path, sizeof(addr.sun_path) - 1);
    
    unlink(path); // 删除已存在的socket文件
    
    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sock);
        return -1;
    }
    
    if (listen(sock, 5) < 0) {
        close(sock);
        return -1;
    }
    
    *sockid = sock;
    return 0;
}

int ads_sp_connector(char *path)
{
    int sock = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sock < 0) return -1;
    
    struct sockaddr_un addr;
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, path, sizeof(addr.sun_path) - 1);
    
    if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sock);
        return -1;
    }
    
    return sock;
}

int ads_sp_accept(int sock)
{
    return accept(sock, NULL, NULL);
}

int ads_get_interfaces(IFINFO *_ifaces, int _max_ifaces)
{
    // 简化的网络接口获取
    if (!_ifaces || _max_ifaces <= 0) return 0;
    
    strcpy(_ifaces[0].if_name, "lo");
    _ifaces[0].if_iaddr.s_addr = inet_addr("127.0.0.1");
    _ifaces[0].if_nmask.s_addr = inet_addr("255.0.0.0");
    
    return 1;
}

int ads_is_local_addr(u_int _addr)
{
    struct in_addr addr;
    addr.s_addr = _addr;
    
    // 检查是否为本地地址
    u_int local_addrs[] = {
        inet_addr("127.0.0.1"),
        inet_addr("127.0.0.0"),
        inet_addr("10.0.0.0"),
        inet_addr("192.168.0.0"),
        inet_addr("172.16.0.0")
    };
    
    for (int i = 0; i < 5; i++) {
        if ((_addr & local_addrs[i]) == local_addrs[i]) {
            return 1;
        }
    }
    
    return 0;
}

int ads_tcp_setopt(int _sfd, int _opt_name, int _opt_val)
{
    return setsockopt(_sfd, SOL_SOCKET, _opt_name, &_opt_val, sizeof(_opt_val));
}
