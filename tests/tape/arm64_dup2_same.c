/* Regression test for dup2(fd, fd) on lnx/arm64 (must not pass oldfd == newfd to dup3). */
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

int main(void) {
    int fd = open("/dev/null", O_RDWR);
    if (fd < 0) { fprintf(stderr, "FAIL open\n"); return 2; }
    errno = 0;
    int a = dup2(fd, fd);
    int ea = errno;
    int b = dup2(fd, fd + 5);
    errno = 0;
    int c = dup2(99, 99);
    int ec = errno;
    if (b >= 0) close(b);
    close(fd);
    if (a != fd || ea != 0 || b != fd + 5 || c != -1 || ec != EBADF) {
        fprintf(stderr, "FAIL a=%d(want %d) ea=%d b=%d(want %d) c=%d ec=%d(want %d)\n",
                a, fd, ea, b, fd + 5, c, ec, EBADF);
        return 1;
    }
    printf("DUP2_SAME PASS cases=3\n");
    return 0;
}
