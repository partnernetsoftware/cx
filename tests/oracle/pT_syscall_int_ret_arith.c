/* Portable 6-target regression test: stat() return value must clear
 * last-argument pointer type so +/- arithmetic is never scaled by sizeof(struct stat). */
#include <stdio.h>
#include <sys/stat.h>

int main(void) {
    struct stat s;
    int bad = 0;
    bad += stat(".", &s) + 7;
    int neg_cmp = (stat("/nonexistent_cx_path_xyz", &s) < 0) ? 1 : 0;
    double d_ok = (double)stat(".", &s) + 1.5;
    double d_err = (double)stat("/nonexistent_cx_path_xyz", &s);
    printf("%d %d %d %d %d %.1f %.1f\n",
           bad,
           stat("/nonexistent_cx_path_xyz", &s) + 1,
           1 + stat(".", &s),
           stat(".", &s) - 1,
           neg_cmp,
           d_ok,
           d_err);
    return 0;
}
