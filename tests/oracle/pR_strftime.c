#include <stdlib.h>
#include <stdio.h>
#include <time.h>

static void show_gm(long sec, const char *fmt, size_t cap) {
    struct tm tm;
    time_t t = (time_t)sec;
    time_t back;
    char buf[64];
    size_t n;
    buf[0] = 0;
    if (!gmtime_r(&t, &tm)) { printf("gm:null\n"); return; }
    n = strftime(buf, cap, fmt, &tm);
    back = timegm(&tm);
    if (n == 0) printf("gm:0|overflow|rt=%ld\n", (long)back);
    else printf("gm:%zu|%s|rt=%ld\n", n, buf, (long)back);
}

static void show_loc(long sec, const char *fmt) {
    struct tm tm;
    time_t t = (time_t)sec;
    time_t back;
    char buf[64];
    size_t n;
    buf[0] = 0;
    if (!localtime_r(&t, &tm)) { printf("loc:null\n"); return; }
    n = strftime(buf, sizeof(buf), fmt, &tm);
    back = mktime(&tm);
    printf("loc:%zu|%s|rt=%ld\n", n, buf, (long)back);
}

int main(void) {
    if (setenv("TZ", "UTC0", 1) != 0) return 1;
    show_gm(0, "%Y-%m-%d %H:%M:%S %j %w %u %%", 64);
    show_gm(1700000000L, "%Y-%m-%d %H:%M:%S", 64);
    show_gm(1700086400L, "%F %T", 64);
    show_gm(1709208000L, "%Y-%m-%d %j %w", 64);
    show_gm(-86400L, "%Y-%m-%d %H:%M:%S %w", 64);
    show_gm(1700000000L, "%Y-%m-%d", 5);
    show_loc(1700000000L, "%Y-%m-%d %H:%M:%S");
    show_loc(1700086400L, "%Y-%m-%d %H:%M:%S");
    show_loc(1709208000L, "%Y-%m-%d %H:%M:%S");
    return 0;
}
