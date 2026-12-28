/* With -DRAW_SYSCALL the program also makes system calls of its own, which only --legacy-codegen has on macOS. */
#ifndef RAW_SYSCALL
#pragma cx import "libSystem" socketpair
int socketpair(int, int, int, int *);
#endif
#include <errno.h>
#include <stdio.h>

int main(void) {
    char ch;
    errno = -1;
    if (read(-1, &ch, 1) != -1 || errno != EBADF) return 1;
    errno = 0;
    if (write(-1, &ch, 1) != -1 || errno != EBADF) return 2;
    errno = 0;
    if (close(-1) != -1 || errno != EBADF) return 3;
    errno = 0;
    if (fcntl(-1, 3, 0) != -1 || errno != EBADF) return 4;
    errno = 0;
    if (open("/dev/null/cx-errno", 0) != -1 || errno != ENOTDIR) return 5;
    int status = -1;
    if (waitpid(-1, &status, 1) != -1 || errno != ECHILD || status != -1) return 6;
    unsigned long addr[2];
    addr[0] = 0; addr[1] = 0;
    if (connect(-1, addr, sizeof addr) != -1 || errno != EBADF) return 7;
    int ends[2];
    /* Darwin socketpair(AF_UNIX, SOCK_STREAM, 0, ends); no remote peer. */
#ifdef RAW_SYSCALL
    if (__syscall6(135, 1, 1, 0, (long)ends, 0)) return 8;
#else
    if (socketpair(1, 1, 0, ends)) return 8;
#endif
    if (EAGAIN != 35 || EWOULDBLOCK != EAGAIN || EINPROGRESS != 36) return 9;
    if (recv(ends[0], &ch, 1, 0x80) != -1 || errno != EAGAIN) return 10;
    ch = 'x';
    if (send(ends[1], &ch, 1, 0x80) != 1 || errno != EAGAIN) return 11;
    ch = 0;
    if (recv(ends[0], &ch, 1, 0x80) != 1 || ch != 'x' || errno != EAGAIN) return 12;
    errno = 123;
    if (close(ends[0]) || close(ends[1]) || getpid() <= 0 || errno != 123) return 13;
#ifdef RAW_SYSCALL
    if (__syscall6(3, -1, (long)&ch, 1, 0, 0) != -EBADF || errno != 123) return 14;
#endif
    if (isatty(-1) != 0 || errno != EBADF) return 15;
    long huge = 1L << 62;
    errno = 123;
    if (malloc(huge) || errno == 123) return 16;
    errno = 123;
    if (calloc(1, huge) || errno == 123) return 17;
    char *p = malloc(1);
    if (!p) return 18;
    p[0] = 'z';
    errno = 123;
    if (realloc(p, huge) || errno == 123 || p[0] != 'z') return 19;
    free(p);
    if (close(1)) return 20;
    errno = 0;
    if (putchar('x') != 'x' || fflush(stdout) != -1 || errno != EBADF) return 21;
    errno = 0;
    if (puts("x") < 0 || fflush(stdout) != -1 || errno != EBADF) return 22;
    return 0;
}
