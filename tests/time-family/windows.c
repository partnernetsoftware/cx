/* Link the production conversions against controlled Win32/UCRT imports.
 * The expected integers below are independent of the implementation. */
#include <time.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>

int __cx_win_qpc(long long, long long, struct timespec *);
void __cx_win_filetime(unsigned int, unsigned int, struct timespec *);
unsigned int __cx_win_sleep_ms(long long,int);
int *_ux_errno(void);
static int shorten, flooring, fail_frequency, fail_counter, failed_time;
static int calls, queries, infinite, early;
static unsigned int first, second;
static long long now;

long long _time64(long long *out) {
    long long t = 4294967297LL;
    if (failed_time) return -1;
    if (out) *out = t;
    if (shorten) return (int)t;
    return t;
}
int __cx_win_clock(void) { return -1; }
int QueryPerformanceFrequency(long long *f) {
    *f = 10000000;
    return !fail_frequency;
}
int QueryPerformanceCounter(long long *n) {
    queries++;
    *n = now;
    return !fail_counter;
}
void Sleep(unsigned int ms) {
    calls++;
    if (ms == 0xffffffffu) infinite++;
    if (calls == 1) first = ms;
    if (calls == 2) second = ms;
    /* First wake is one millisecond early. */
    now += (long long)ms * 10000;
    if (early && calls == 1 && ms) now -= 10000;
    if (calls > 2) fail_counter = 1;
}

static int q(long long ticks, long long freq, long long sec, int ns) {
    struct timespec t;
    memset(&t,0xa5,sizeof t);
    return !__cx_win_qpc(ticks,freq,&t) && t.tv_sec == sec && t.tv_nsec == ns;
}
static int file(unsigned int lo, long long sec, int ns) {
    struct timespec t;
    memset(&t,0xa5,sizeof t);
    __cx_win_filetime(lo,0x019db1deu,&t);
    return t.tv_sec == sec && t.tv_nsec == ns;
}
static unsigned int segment(long long sec, int ns) {
    if (flooring) ns = (ns / 1000000) * 1000000;
    return __cx_win_sleep_ms(sec,ns);
}
int main(int argc, char **argv) {
    if (argc != 2) return 2;
    shorten = !strcmp(argv[1],"truncate");
    flooring = !strcmp(argv[1],"floor");
    time_t t = -1;
    time_t (*get)(time_t *) = time;
    time_t r = time(&t);
    if (r != 4294967297LL || r != t || get(NULL) != r) return 61;
    if (segment(0,1) != 1 || segment(0,1000001) != 2 || segment(0,50000001) != 51) return 62;
    failed_time = 1;
    if (time(&t) != -1 || t != r) return 63;
    printf("time64:4294967297;time-failure:1;");
#ifndef CLOCK_AT_RUN_TIME /* the C runtime is asked, not __cx_win_clock */
    if (clock() != (clock_t)-1) return 63;
    printf("clock-failure:1;");
#endif
    if (!file(0xd53e7fffu,-1,999999900) || !file(0xd53e8000u,0,0) || !file(0xd53e8001u,0,100)) return 64;
    if (!q(1,3,0,333333333) || !q(2,3,0,666666666) || !q(3,3,1,0) || !q(10000001,10000000,1,100) ||
        !q(9223372036854775806LL,9223372036854775807LL,0,999999999) ||
        !q(9223372036854775807LL,10000000,922337203685LL,477580700)) return 65;
    printf("filetime:3;qpc:6;");
    unsigned int cap = segment(4294967,294000000);
    unsigned int part = segment(4294967,295000000);
    if (cap != 0xfffffffeu || part != cap ||
        segment(9223372036854775807LL,999999999) != cap) return 66;
    struct timespec large = {4294967,295000000};
    if (nanosleep(&large,NULL) || calls != 2 || first != cap || second != 1 || infinite) return 66;
    calls = 0; now = 0; early = 1;
    printf("round:1,2,51;split:4294967294,1;");
    struct timespec req = {0,50000000}, out = {7,8};
    if (nanosleep(&req,&req) || calls != 2 || first != 50 || second != 1 || now != 500000 || infinite) return 67;
    printf("refill:50,1;");
    if (_ux_errno() != &errno) return 68;
    errno = 0;
    if (__cx_win_qpc(5,0,&out) != -1 || errno != EIO || out.tv_sec != 7 || out.tv_nsec != 8) return 69;
    fail_frequency = 1;
    queries = 0;
    errno = 0;
    if (clock_gettime(CLOCK_MONOTONIC,&out) != -1 || errno != EIO || queries || out.tv_sec != 7 || out.tv_nsec != 8) return 70;
    fail_frequency = 0;
    fail_counter = 1;
    errno = 0;
    if (clock_gettime(CLOCK_MONOTONIC,&out) != -1 || errno != EIO || !queries || out.tv_sec != 7 || out.tv_nsec != 8) return 71;
    errno = 0;
    if (nanosleep(&req,NULL) != -1 || errno != EIO || calls != 2) return 72;
    errno = 0;
    if (clock_gettime(CLOCK_REALTIME,NULL) != -1 || errno != EFAULT) return 73;
    errno = 0;
    if (nanosleep(NULL,NULL) != -1 || errno != EFAULT) return 74;
    printf("qpf-error:EIO;qpc-error:EIO;null:EFAULT;errno:ucrt-tls;");
    return 0;
}
