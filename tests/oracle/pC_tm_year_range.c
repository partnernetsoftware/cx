/* The year of a time_t may not fit in the int tm_year (C99 7.23.3.3p3: gmtime returns a null pointer when it cannot
 * convert).  gmtime, localtime, their _r forms and ctime give null then, mktime gives -1 and leaves the record.
 * errno is EOVERFLOW. */
#define _DEFAULT_SOURCE
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void utc(long long seconds) {
    time_t t = (time_t)seconds;
    struct tm r, *g;
    errno = 0;
    g = gmtime(&t);
    int error = errno;
    printf("%lld: %d", seconds, error == EOVERFLOW);
    if (g) printf(" %d-%d-%d %d:%d:%d %d %d", g->tm_year, g->tm_mon, g->tm_mday, g->tm_hour, g->tm_min, g->tm_sec, g->tm_wday, g->tm_yday);
    else printf(" null");
    errno = 0;
    g = gmtime_r(&t, &r);
    error = errno;
    printf(" %d", error == EOVERFLOW);
    printf(" %s", !g ? "null" : g == &r ? "record" : "other");
    if (g) printf(" back %d", (long long)timegm(&r) == seconds);
    printf("\n");
}

/* A day or more outside of the range, so that no time zone brings it back. */
static void outside(long long seconds) {
    time_t t = (time_t)seconds;
    struct tm r;
    printf("%lld: %d %d %d\n", seconds, localtime(&t) == 0, localtime_r(&t, &r) == 0, ctime(&t) == 0);
}

static void make(int year, int month, int day) {
    struct tm r;
    memset(&r, 0, sizeof r);
    r.tm_year = year;
    r.tm_mon = month;
    r.tm_mday = day;
    r.tm_wday = 9;
    errno = 0;
    time_t t = mktime(&r);
    int error = errno;
    printf("mktime %d %d", t == (time_t)-1, error == EOVERFLOW);
    printf(" %d-%d-%d %d", r.tm_year, r.tm_mon, r.tm_mday, r.tm_wday);
    r.tm_wday = 9;
    errno = 0;
    t = timegm(&r);
    error = errno;
    printf(" timegm %d %d", t == (time_t)-1, error == EOVERFLOW);
    printf(" %d-%d-%d %d\n", r.tm_year, r.tm_mon, r.tm_mday, r.tm_wday);
}

/* With the offset of TZ the sum does not fit in a time_t. */
static void zone(const char *tz, long long seconds) {
    time_t t = (time_t)seconds;
    setenv("TZ", tz, 1);
    errno = 0;
    struct tm *l = localtime(&t);
    int error = errno;
    printf("%s %lld: %d %d\n", tz, seconds, l == 0, error == EOVERFLOW);
}

int main(void) {
    static const long long inside[] = {0, -1, -86400, -62135596800LL, 32535215999LL, 32535216000LL, 253402300800LL,
                                       67767976233619199LL, 67768036191676799LL, -67768040609740800LL};
    static const long long out[] = {67768036191676800LL, 67768036191763200LL, -67768040609740801LL, -67768040609827201LL,
                                    9223372036854775807LL, -9223372036854775807LL - 1};
    for (int i = 0; i < (int)(sizeof inside / sizeof *inside); i++) utc(inside[i]);
    for (int i = 0; i < (int)(sizeof out / sizeof *out); i++) utc(out[i]);
    outside(67768036191676800LL + 172800);
    outside(-67768040609740801LL - 172800);
    outside(9223372036854775807LL);
    outside(-9223372036854775807LL - 1);
    make(2147483647, 11, 34);
    make(-2147483647 - 1, 0, -2);

    struct tm r;
    time_t noon = 43200;
    char text[64];
    gmtime_r(&noon, &r);
    r.tm_year = 2147483647 - 1900;
    printf("%s", asctime(&r));
    printf("%d %s\n", (int)strftime(text, sizeof text, "%Y %F", &r), text);
    r.tm_year = 2147483647;
    printf("%d\n", asctime(&r) == 0);
    zone("WST5", -9223372036854775807LL - 1);
    zone("XST-5", 9223372036854775807LL);
    zone("XST-5", -9223372036854775807LL - 1);
    zone("WST5", 9223372036854775807LL);
    return 0;
}
