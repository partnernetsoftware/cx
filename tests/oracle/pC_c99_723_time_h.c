// covers: C99-7.23
#include <stdio.h>
#include <time.h>

int main(void) {
    time_t t0 = 0;
    time_t t1 = 1700000000;
    double dt = difftime(t1, t0);
    struct tm *g0 = gmtime(&t0);
    char s0[64];
    strftime(s0, sizeof(s0), "%Y-%m-%d %H:%M:%S", g0);
    char *a0 = asctime(g0);
    struct tm *g1 = gmtime(&t1);
    char s1[64];
    strftime(s1, sizeof(s1), "%Y-%m-%d %H:%M:%S", g1);
    printf("%.0f | %s | %s | %s", dt, s0, s1, a0);
    return 0;
}
