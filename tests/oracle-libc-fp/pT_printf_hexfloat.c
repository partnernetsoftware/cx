/* printf %a/%A for double: precision, flags, width, subnormals, inf/nan,
 * snprintf return values and truncation. Glibc forms: C leaves the lead digit, subnormal
 * spelling and carry of %a unspecified, so other C libraries print one fixed line. */
#include <stdio.h>
#include <string.h>

#if defined(__linux__)
static const char *formats[] = {
    "%a", "%A", "%.0a", "%.1a", "%.3a", "%.13a", "%.20a", "%#a", "%#.0a", "%+a", "% a",
    "%20a", "%-20a|", "%020a", "%+020.2A", "%-+20.1a|", "%#020.0a", "% 012a", "%*.*a", 0
};

int main(void) {
    double values[] = {
        0.0, -0.0, 1.0, -1.0, 0.125, 1.5, 3.0, 0.1, -2.5e-300, 1e300,
        1.7976931348623157e308, 2.2250738585072014e-308, 4.9406564584124654e-324,
        2.2250738585072009e-308, 1.0000000000000002, 1.9999999999999998, 0.99999,
        1.03125, 1.09375, 1.0 / 0.0, -1.0 / 0.0, 0.0 / 0.0, 1.5 / 3.0,
    };
    int nv = (int)(sizeof values / sizeof values[0]);
    char buf[128];
    for (int f = 0; formats[f]; f++) {
        for (int i = 0; i < nv; i++) {
            double v = values[i];
            int n;
            if (!strcmp(formats[f], "%*.*a")) n = snprintf(buf, sizeof buf, formats[f], 25, 4, v);
            else n = snprintf(buf, sizeof buf, formats[f], v);
            if (i == 21) { /* nan sign is unspecified: compare magnitude form only */
                char *p = buf;
                while (*p == ' ' || *p == '-' || *p == '+') p++;
                printf("%s #%d n=%d [%s]\n", formats[f], i, n > 0, p);
                continue;
            }
            printf("%s #%d n=%d [%s]\n", formats[f], i, n, buf);
        }
    }
    char small[8];
    int n = snprintf(small, sizeof small, "%a|%d", 0.1, 42);
    printf("trunc n=%d [%s]\n", n, small);
    n = snprintf(0, 0, "x%Ay", 1.5);
    printf("count n=%d\n", n);
    printf("direct %a %A %.2a %d\n", 0.5, -10.0, 1.0 / 3.0, 7);
    return 0;
}
#else
int main(void) {
    puts("%a: glibc forms only");
    return 0;
}
#endif
