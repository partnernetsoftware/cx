#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
/* 20000 malloc/free cycles of mixed sizes must not grow peak RSS past 4 MB. */
static long hwm_kb(void) {
    static char b[4096];
    int fd = open("/proc/self/status", O_RDONLY);
    if (fd < 0) return -1;
    long n = (long)read(fd, b, sizeof(b) - 1);
    close(fd);
    if (n <= 0) return -1;
    b[n] = 0;
    long i;
    for (i = 0; i + 6 < n; i++) {
        if (b[i] == 'V' && b[i + 1] == 'm' && b[i + 2] == 'H' && b[i + 3] == 'W' && b[i + 4] == 'M') {
            long j = i + 6, v = 0;
            while (b[j] == ' ' || b[j] == '\t') j++;
            while (b[j] >= '0' && b[j] <= '9') { v = v * 10 + (b[j] - '0'); j++; }
            return v;
        }
    }
    return -1;
}
int main(void) {
    static const long sz[6] = { 8, 40, 200, 1000, 3000, 20000 };
    long r, k;
    for (r = 0; r < 20000; r++) {
        char *p[6];
        for (k = 0; k < 6; k++) { p[k] = (char *)malloc((unsigned long)sz[k]); p[k][0] = 1; p[k][sz[k] - 1] = 2; }
        char *q = (char *)calloc(16, 8); q[0] = 1;
        q = (char *)realloc(q, 500); q[499] = 3;
        for (k = 0; k < 6; k++) free(p[k]);
        free(q);
    }
    long h = hwm_kb();
    printf("%s\n", (h > 0 && h < 4096) ? "yes" : "no");
    return 0;
}
