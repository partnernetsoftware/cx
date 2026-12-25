/* localtime, mktime, timegm and strftime follow a POSIX TZ set at run time, also when it changes. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static int bad;

static void show(const char *tz, long stamp, const char *want) {
    time_t t = stamp, back;
    struct tm local, *now;
    char line[64];
    if (setenv("TZ", tz, 1) || !(now = localtime(&t))) { bad = 1; return; }
    local = *now;
    strftime(line, sizeof line, "%Y-%m-%d %H:%M:%S", &local);
    back = mktime(&local);
    printf("%s %s %d %d\n", tz, line, local.tm_isdst, back == t);
    if (strcmp(line, want) || back != t) bad = 1;
}

int main(void) {
    if (setenv("TZ", "UTC0", 1) != 0) return 1;
    show("UTC0", 1700000000L, "2023-11-14 22:13:20");
    show("XST-5", 1700000000L, "2023-11-15 03:13:20");
    show("EST5EDT,M3.2.0,M11.1.0", 1700000000L, "2023-11-14 17:13:20");
    show("EST5EDT,M3.2.0,M11.1.0", 1690000000L, "2023-07-22 00:26:40");
    show("<+1030>-10:30<+11>-11,M10.1.0,M4.1.0", 1700000000L, "2023-11-15 09:13:20");
    show("UTC0", 1690000000L, "2023-07-22 04:26:40");
    struct tm utc = { 0 };
    utc.tm_year = 124; utc.tm_mon = 1; utc.tm_mday = 29; utc.tm_hour = 12;
    long stamp = (long)timegm(&utc);
    printf("%ld %d %d\n", stamp, utc.tm_yday, utc.tm_wday);
    return bad || stamp != 1709208000L;
}
