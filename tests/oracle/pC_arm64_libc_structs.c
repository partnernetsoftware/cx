#include <stdio.h>
#include <time.h>

static long sum_ts(const struct timespec *p, int n) {
    long total = 0;
    for (int i = 0; i < n; i++) total += p[i].tv_sec * 1000L + p[i].tv_nsec;
    return total;
}

int main(void) {
    struct timespec ts;
    ts.tv_sec = 42;
    ts.tv_nsec = 123456;
    struct timespec *pt = &ts;
    pt->tv_sec += 8;

    struct timespec arr[2];
    arr[0].tv_sec = 1; arr[0].tv_nsec = 200;
    arr[1].tv_sec = 2; arr[1].tv_nsec = 300;

    struct tm tm_val;
    tm_val.tm_year = 126;
    tm_val.tm_mon = 11;
    tm_val.tm_mday = 11;
    tm_val.tm_hour = 19;
    tm_val.tm_min = 0;
    tm_val.tm_sec = 5;
    tm_val.tm_wday = 5;
    tm_val.tm_yday = 344;
    tm_val.tm_isdst = -1;
    struct tm *pm = &tm_val;
    pm->tm_sec += 10;

    printf("ts-size:%zu ts:%ld:%ld sum:%ld tm:%d-%02d-%02d %02d:%02d:%02d:%d:%d:%d\n",
           sizeof(struct timespec), ts.tv_sec, ts.tv_nsec, sum_ts(arr, 2),
           tm_val.tm_year + 1900, tm_val.tm_mon + 1, tm_val.tm_mday,
           tm_val.tm_hour, tm_val.tm_min, tm_val.tm_sec,
           tm_val.tm_wday, tm_val.tm_yday, tm_val.tm_isdst);
    return 0;
}
