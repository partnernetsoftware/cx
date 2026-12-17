/* %La/%LA on long double: x87 lead digit, subnormals, rounding carry, flags. */
/* SysV x86_64 Linux only (x87 long double); elsewhere it prints one fixed line. */
#include <stdio.h>
#include <string.h>

#if defined(__linux__) && defined(__x86_64__)
static long double from_bits(unsigned long m, unsigned e) {
    long double v = 0;
    unsigned char b[16] = {0};
    memcpy(b, &m, 8);
    b[8] = (unsigned char)e; b[9] = (unsigned char)(e >> 8);
    memcpy(&v, b, 10);
    return v;
}

int main(void) {
    unsigned long ms[] = {0, 0, 0x8000000000000000UL, 0xc000000000000000UL, 0xcccccccccccccccdUL,
                          0xf000000000000000UL, 1, 0x7fffffffffffffffUL, 0xffffffffffffffffUL,
                          0xf800000000000000UL, 0x8000000000000000UL, 0xc000000000000000UL,
                          0x8000000000000000UL};
    unsigned es[] = {0, 32768, 16383, 16383, 16379, 32769, 0, 0, 16383, 16383, 32767, 65535, 1};
    const char *fmt[] = {"%La", "%LA", "%.0La", "%.1La", "%.3La", "%#.0La", "%+La", "% La",
                         "%30La", "%-30La|", "%030La", "%.20La", 0};
    for (int i = 0; i < (int)(sizeof es / sizeof es[0]); i++)
        for (int k = 0; fmt[k]; k++) {
            char buf[128];
            long double x = from_bits(ms[i], es[i]);
            int n = snprintf(buf, sizeof buf, fmt[k], x);
            printf("%d %s %d [%s]\n", i, fmt[k], n, buf);
        }
    char small[8];
    int n = snprintf(small, sizeof small, "%La", 1.0L);
    printf("trunc %d [%s]\n", n, small);
    return 0;
}
#else
int main(void) {
    puts("x87 long double: not this target");
    return 0;
}
#endif
