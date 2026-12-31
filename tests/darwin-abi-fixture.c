/* Hand initialized Darwin descriptors to the reader. */
#pragma cx import "libSystem" posix_openpt
#pragma cx import "libSystem" grantpt
#pragma cx import "libSystem" unlockpt
#pragma cx import "libSystem" ptsname
#pragma cx import "libSystem" socketpair
int socketpair(int, int, int, int *);
int posix_openpt(int);
int grantpt(int);
int unlockpt(int);
char *ptsname(int);
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    char path[] = "./abi-lock-XXXXXX";
    int file = mkstemp(path);
    if (file < 0 || unlink(path)) return 3;
    int v4 = socket(AF_INET, SOCK_DGRAM, 0);
    int v6 = socket(AF_INET6, SOCK_DGRAM, 0);
    int pair[2];
    if (v4 < 0 || v6 < 0 || socketpair(AF_UNIX, SOCK_DGRAM, 0, pair)) return 4;
    struct timeval tv = {2, 500000};
    if (setsockopt(v4, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv)) return 5;
    int master = posix_openpt(O_RDWR | O_NOCTTY);
    if (master < 0 || grantpt(master) || unlockpt(master)) return 6;
    char *slave = ptsname(master);
    int tty = slave ? open(slave, O_RDWR | O_NOCTTY) : -1;
    if (tty < 0) return 7;
    /* Darwin ancillary data uses four-byte alignment. One descriptor follows the header. */
    struct { struct cmsghdr header; int fd; } buf = {0};
    struct iovec iov = {(void *)"K", 1};
    struct msghdr msg = {0};
    msg.msg_iov = &iov;
    msg.msg_iovlen = 1;
    msg.msg_control = &buf;
    msg.msg_controllen = sizeof buf;
    struct cmsghdr *c = &buf.header;
    c->cmsg_level = SOL_SOCKET;
    c->cmsg_type = SCM_RIGHTS;
    c->cmsg_len = sizeof buf;
    buf.fd = file;
    if (sendmsg(pair[0], &msg, 0) != 1) return 8;
    int fds[] = {file, v4, v6, pair[1], tty};
    char nums[5][16];
    for (int i = 0; i < 5; ++i) {
        if (fcntl(fds[i], F_SETFD, 0)) return 9;
        snprintf(nums[i], sizeof nums[i], "%d", fds[i]);
    }
    execl(argv[1], argv[1], nums[0], nums[1], nums[2], nums[3], nums[4], (char *)0);
    perror("exec reader");
    return 10;
}
