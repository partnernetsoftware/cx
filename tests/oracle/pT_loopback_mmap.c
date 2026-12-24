/* INADDR_LOOPBACK in a socket address, and MAP_FIXED and MAP_SHARED in real mappings. */
#include <errno.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    struct sockaddr_in at, got;
    const unsigned char *raw = (const unsigned char *)&at.sin_addr;
    int s = socket(AF_INET, SOCK_STREAM, 0), c, i;
    socklen_t len = sizeof got;
    char b[8] = {0};
    char *p, *q;
    if (s < 0) return 1;
    memset(&at, 0, sizeof at);
    at.sin_family = AF_INET;
    at.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    printf("%d.%d.%d.%d\n", raw[0], raw[1], raw[2], raw[3]);
    if (bind(s, (struct sockaddr *)&at, sizeof at) || listen(s, 1) ||
        getsockname(s, (struct sockaddr *)&got, &len)) return 2;
    printf("bound %d %d\n", ntohl(got.sin_addr.s_addr) == INADDR_LOOPBACK, got.sin_port != 0);
    i = fork();
    if (i == 0) {
        c = socket(AF_INET, SOCK_STREAM, 0);
        if (c < 0 || connect(c, (struct sockaddr *)&got, sizeof got) || write(c, "hello", 5) != 5) _exit(1);
        _exit(0);
    }
    c = accept(s, 0, 0);
    for (len = 0; len < 5; len++) if (read(c, b + len, 1) != 1) break;
    printf("%s\n", b);
    waitpid(i, &i, 0);
    printf("child %d\n", i);
    close(c);
    close(s);
    at.sin_addr.s_addr = INADDR_ANY;
    printf("any %d %d\n", raw[0], raw[3]);

    p = mmap(0, 65536, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == MAP_FAILED) return 3;
    memset(p, 7, 65536);
    q = mmap(p + 16384, 16384, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_FIXED | MAP_ANON, -1, 0);
    printf("fixed %d %d %d %d\n", q == p + 16384, p[16383], p[16384], p[32768]);
    fflush(stdout);
    i = fork();
    if (i == 0) { p[0] = 1; q[0] = 2; _exit(0); }
    waitpid(i, &i, 0);
    printf("private %d shared %d\n", p[0], q[0]);
    return munmap(p, 65536);
}
