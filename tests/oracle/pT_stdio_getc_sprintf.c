#include <stdio.h>
#include <unistd.h>

static int (*read_next)(FILE *) = getc;

int main(void) {
    int fds[2];
    if (pipe(fds) != 0) return 1;
    unsigned char data[2];
    data[0] = 'A';
    data[1] = 255;
    if (write(fds[1], data, 2) != 2) return 2;
    close(fds[1]);
    FILE *f = fdopen(fds[0], "r");
    if (!f) return 3;
    int first = getc(f);
    int second = read_next(f);
    int end = getc(f);
    int eof = feof(f) != 0;
    fclose(f);
    char buf[128];
    int n = sprintf(buf, "%02d %d %d %d %.*f %.2Lf %s %d %d %d %d %d %d %s %s",
                    first, second, end, eof, 2, 3.125, 9.5L, "ok", 1, 2, 3, 4, 5, 6, "last", "slot");
    printf("%d %s\n", n, buf);
    n = sprintf(buf, "%%");
    printf("%d %s\n", n, buf);
    return 0;
}
