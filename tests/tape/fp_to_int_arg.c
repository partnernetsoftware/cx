#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int f_sc(signed char x) { return (int)x; }
static int f_uc(unsigned char x) { return (int)x; }
static int f_sh(short x) { return (int)x; }
static int f_us(unsigned short x) { return (int)x; }
static int f_i(int x) { return x; }
static unsigned int f_ui(unsigned int x) { return x; }
static long f_l(long x) { return x; }
static unsigned long f_ul(unsigned long x) { return x; }

typedef int (*p_i_t)(int);
typedef unsigned long (*p_ul_t)(unsigned long);

static int v_fixed_and_tail(int n, ...) {
    va_list ap;
    va_start(ap, n);
    double v = va_arg(ap, double);
    va_end(ap);
    return n * 10 + (int)(v * 2.0);
}

static double np_dbl();
static double np_dbl(double x) { return x * 2.0; }

int main(void) {
    double d1 = 100.25, d2 = -3.75, d3 = 3000000000.5;
    float fl1 = 42.9f, fl2 = -7.8f, fl3 = 3.5f;
    p_i_t pi = f_i;
    p_ul_t pul = f_ul;
    int (*raw_i)(int) = f_i;
    printf("direct: %d %d %d %d %d %u %ld %lu\n",
           f_sc(d2), f_uc(d1), f_sh(d2), f_us(d1), f_i(d1), f_ui(d3), f_l(d2), f_ul(d3));
    printf("direct_f: %d %d %d %ld\n",
           f_sc(fl2), f_uc(fl1), f_i(fl1), f_l(fl2));
    printf("fnptr: %d %d %lu %d\n",
           pi(d1), raw_i(fl2), pul(d3), abs(-3.7));
    printf("variadic: %d %d\n",
           v_fixed_and_tail(d1, fl3), v_fixed_and_tail(fl1, d2));
    printf("noproto: %.1f %.1f ", np_dbl(2.5), np_dbl(fl3));
    putchar(66.7);
    putchar('\n');
    {
        char mb[16], sb[16];
        memset(mb, 65.9, 4.7);
        mb[4] = 0;
        char *mp = (char *)malloc(16.5);
        memcpy(mp, mb, 5.9);
        int *cp = (int *)calloc(4.9, 4.9);
        const char *hs = "hello";
        const char *hl = strchr(hs, 108.9);
        snprintf(sb, 5.9, "abcdef");
        long tv = strtol("1f", 0, 16.7);
        printf("builtins: %d %d %d %s %s %d %d %d %s %ld\n",
               isdigit(53.7) ? 1 : 0, toupper(97.9), isalpha(65.9) ? 1 : 0,
               mb, mp, strncmp(mb, "AAB", 2.9), cp[3], hl ? (int)(hl - hs) : -1, sb, tv);
        free(mp);
        free(cp);
    }
    return 0;
}
