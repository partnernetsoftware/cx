/* Median elapsed time per copy on the reference x86_64 host, including loop overhead. */
#include <stdio.h>
#include <string.h>
#include <time.h>

enum { copies = 2000000, samples = 7 };
static long long ns(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (long long)t.tv_sec * 1000000000 + t.tv_nsec;
}

static int measure(unsigned char *dst, unsigned char *src) {
    long long times[samples];
    for (int j = 0; j < samples; j++) {
        memset(src, 17 + j, 8);
        long long start = ns();
        for (int i = 0; i < copies; i++) memcpy(dst, src, 8);
        long long elapsed = ns() - start;
        if (elapsed <= 0 || memcmp(dst, src, 8)) return 1;
        int k = j;
        while (k && times[k-1] > elapsed) { times[k] = times[k-1]; k--; }
        times[k] = elapsed;
    }
    printf("dst-src=%d median_ps=%lld samples_ns=", (int)(dst-src), times[samples/2] * 1000 / copies);
    for (int i = 0; i < samples; i++) printf(" %lld", times[i]);
    puts("");
    return times[samples/2] > 2 * copies;
}

int main(void) {
    unsigned char buf[128];
    int bad = measure(buf+64, buf);
    bad |= measure(buf, buf+8);
    bad |= measure(buf, buf+16);
    return bad;
}
