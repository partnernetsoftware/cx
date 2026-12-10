#include <fcntl.h>
#include <poll.h>
#include <stdio.h>
#include <unistd.h>

int main(void) {
    int fd = open("/dev/null", 0);
    if (fd < 0) return 2;
    struct pollfd p[2];
    p[0].fd = -1; p[0].events = 1; p[0].revents = 0;
    p[1].fd = fd; p[1].events = 1; p[1].revents = 0;
    int rc = poll(p, 2, 0);
    close(fd);
    printf("array=%d one=%d ready=%d got=%d,%d\n", (int)sizeof p, (int)sizeof p[0],
           rc, (int)p[0].revents, (int)p[1].revents);
    return rc != 1 || p[0].revents != 0 || p[1].revents != 1;
}
