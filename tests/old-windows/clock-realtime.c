#include <stdio.h>
#include <time.h>
int main(void) {
    struct timespec a, b, m;
    long long t;
    if (clock_gettime(CLOCK_REALTIME, &a)) return 1;
    if (clock_gettime(CLOCK_MONOTONIC, &m)) return 2;
    t = (long long)time(0);
    if (clock_gettime(CLOCK_REALTIME, &b)) return 3;
    printf("realtime %lld.%09ld then %lld.%09ld time %lld\n", (long long)a.tv_sec, a.tv_nsec, (long long)b.tv_sec, b.tv_nsec, t);
    if (a.tv_sec < 1700000000 || t - a.tv_sec > 2 || a.tv_sec - t > 2) return 4;
    if (b.tv_sec < a.tv_sec || (b.tv_sec == a.tv_sec && b.tv_nsec < a.tv_nsec)) return 5;
    puts("ok");
    return 0;
}
