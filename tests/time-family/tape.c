/* Native Linux Tape only. Keep this denominator separate from the 6 x 8. */
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
int main(void) {
    struct timespec a,b,w,req = {0,50000000};
    time_t s = -1;
    time_t r = time(&s);
    if (r == -1 || r != s || time(0) < r) return 1;
    clock_t c = clock();
    if (c == (clock_t)-1 || clock() < c) return 2;
    if (clock_gettime(CLOCK_REALTIME,&w) || w.tv_sec < r || w.tv_nsec < 0 || w.tv_nsec >= 1000000000) return 3;
    if (clock_gettime(CLOCK_MONOTONIC,&a) || nanosleep(&req,0) || clock_gettime(CLOCK_MONOTONIC,&b)) return 4;
    long long ns = (b.tv_sec-a.tv_sec)*1000000000LL + b.tv_nsec-a.tv_nsec;
    if (ns < 50000000 || ns > 500000000) return 5;
    if (clock_gettime(9999,&a) != -1 || errno != EINVAL) return 6;
    if (!system(0) || system("exit 7") != 1792) return 7;
    printf("time:1;clock:1;realtime:1;monotonic:1;sleep:1;system:1792;");
    return 0;
}
