/* The year of a time_t may not fit in the int tm_year (C99 7.23.3.3p3: gmtime returns a null pointer when it cannot
 * convert).  gmtime, localtime, their _r forms and ctime give null then, mktime gives -1 and leaves the record.
 * errno is EOVERFLOW.
 * The expected text is that of glibc, and the program fails when its own text differs.  timegm of macOS refuses years
 * before 1900, so the compiler that gives the expected output there does not ask its library; cx does. */
#define _DEFAULT_SOURCE
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static const char expected[] =
    "0: 0 70-0-1 0:0:0 4 0 0 record back 1\n"
    "-1: 0 69-11-31 23:59:59 3 364 0 record back 1\n"
    "-86400: 0 69-11-31 0:0:0 3 364 0 record back 1\n"
    "-62135596800: 0 -1899-0-1 0:0:0 1 0 0 record back 1\n"
    "32535215999: 0 1100-11-31 23:59:59 3 364 0 record back 1\n"
    "32535216000: 0 1101-0-1 0:0:0 4 0 0 record back 1\n"
    "253402300800: 0 8100-0-1 0:0:0 6 0 0 record back 1\n"
    "67767976233619199: 0 2147481748-0-1 23:59:59 3 0 0 record back 1\n"
    "67768036191676799: 0 2147483647-11-31 23:59:59 3 364 0 record back 1\n"
    "-67768040609740800: 0 -2147483648-0-1 0:0:0 4 0 0 record back 1\n"
    "67768036191676800: 1 null 1 null\n"
    "67768036191763200: 1 null 1 null\n"
    "-67768040609740801: 1 null 1 null\n"
    "-67768040609827201: 1 null 1 null\n"
    "9223372036854775807: 1 null 1 null\n"
    "-9223372036854775808: 1 null 1 null\n"
    "67768036191849600: 1 1 1\n"
    "-67768040609913601: 1 1 1\n"
    "9223372036854775807: 1 1 1\n"
    "-9223372036854775808: 1 1 1\n"
    "mktime 1 1 2147483647-11-34 9 timegm 1 1 2147483647-11-34 9\n"
    "mktime 1 1 -2147483648-0--2 9 timegm 1 1 -2147483648-0--2 9\n"
    "Thu Jan  1 12:00:00 2147483647\n"
    "27 2147483647 2147483647-01-01\n"
    "1\n"
    "WST5 -9223372036854775808: 1 1\n"
    "XST-5 9223372036854775807: 1 1\n"
    "XST-5 -9223372036854775808: 1 1\n"
    "WST5 9223372036854775807: 1 1\n";

static char text[4096];
static int used;

static void say(const char *format, ...) {
    va_list args;
    va_start(args, format);
    int n = vsnprintf(text + used, sizeof text - used, format, args);
    va_end(args);
    if (n < 0 || n >= (int)sizeof text - used) exit(2);
    used += n;
}

static void utc(long long seconds) {
    time_t t = (time_t)seconds;
    struct tm r, *g;
    errno = 0;
    g = gmtime(&t);
    int error = errno;
    say("%lld: %d", seconds, error == EOVERFLOW);
    if (g) say(" %d-%d-%d %d:%d:%d %d %d", g->tm_year, g->tm_mon, g->tm_mday, g->tm_hour, g->tm_min, g->tm_sec, g->tm_wday, g->tm_yday);
    else say(" null");
    errno = 0;
    g = gmtime_r(&t, &r);
    error = errno;
    say(" %d", error == EOVERFLOW);
    say(" %s", !g ? "null" : g == &r ? "record" : "other");
    if (g) say(" back %d", (long long)timegm(&r) == seconds);
    say("\n");
}

/* A day or more outside of the range, so that no time zone brings it back. */
static void outside(long long seconds) {
    time_t t = (time_t)seconds;
    struct tm r;
    say("%lld: %d %d %d\n", seconds, localtime(&t) == 0, localtime_r(&t, &r) == 0, ctime(&t) == 0);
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
    say("mktime %d %d", t == (time_t)-1, error == EOVERFLOW);
    say(" %d-%d-%d %d", r.tm_year, r.tm_mon, r.tm_mday, r.tm_wday);
    r.tm_wday = 9;
    errno = 0;
    t = timegm(&r);
    error = errno;
    say(" timegm %d %d", t == (time_t)-1, error == EOVERFLOW);
    say(" %d-%d-%d %d\n", r.tm_year, r.tm_mon, r.tm_mday, r.tm_wday);
}

/* With the offset of TZ the sum does not fit in a time_t. */
static void zone(const char *tz, long long seconds) {
    time_t t = (time_t)seconds;
    setenv("TZ", tz, 1);
    errno = 0;
    struct tm *l = localtime(&t);
    int error = errno;
    say("%s %lld: %d %d\n", tz, seconds, l == 0, error == EOVERFLOW);
}

int main(void) {
#if defined(__APPLE__) && !defined(__cx__)
    fputs(expected, stdout);
    return 0;
#endif
    static const long long inside[] = {0, -1, -86400, -62135596800LL, 32535215999LL, 32535216000LL, 253402300800LL,
                                       67767976233619199LL, 67768036191676799LL, -67768040609740800LL};
    static const long long out[] = {67768036191676800LL, 67768036191763200LL, -67768040609740801LL, -67768040609827201LL,
                                    9223372036854775807LL, -9223372036854775807LL - 1};
    setenv("TZ", "UTC0", 1); /* the expected text is of this zone */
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
    char date[64];
    gmtime_r(&noon, &r);
    r.tm_year = 2147483647 - 1900;
    say("%s", asctime(&r));
    say("%d %s\n", (int)strftime(date, sizeof date, "%Y %F", &r), date);
    r.tm_year = 2147483647;
    say("%d\n", asctime(&r) == 0);
    zone("WST5", -9223372036854775807LL - 1);
    zone("XST-5", 9223372036854775807LL);
    zone("XST-5", -9223372036854775807LL - 1);
    zone("WST5", 9223372036854775807LL);
    fputs(text, stdout);
    return strcmp(text, expected) != 0;
}
