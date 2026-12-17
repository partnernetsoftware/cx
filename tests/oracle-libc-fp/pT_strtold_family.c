/* strtold: decimal and hex subjects, INF/NAN, endptr and ERANGE, printed as the bytes of
 * the long double value (sign/exponent word and significand). */
/* SysV x86_64 Linux only (x87 long double); elsewhere it prints one fixed line. */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *inputs[] = {
    "0x1p-3", "-0x1.8", "0x1.fffffffffffffffep0", "0x1.ffffffffffffffff8p0",
    "0x1.ffffffffffffffff7p0", "0x1.0000000000000001p0", "0x1.00000000000000018p0",
    "0x1p-16445", "0x1p-16446", "0x1.8p-16446", "0x1p-16382", "0x0.ffffffffffffffff8p-16382",
    "0x1p16383", "0x1p16384", "0x1.ffffffffffffffff8p-16383", "0x1.fffffffffffffffep-16383",
    "3.3621031431120935062e-4932", "3.3621031431120935063e-4932", "0x", "0x.p1", "0x1p", "inf", "-INFINITY", "nan", "nan(7)",
    "0.1", "1e4932", "1e4933", "1e-4951", "3.6451995318824746025e-4951", "1e-4952",
    "1.18973149535723176502e4932", "3.14159265358979323846264338327950288", "-0", "", "x", 0
};

#if defined(__linux__) && defined(__x86_64__)
int main(void) {
    for (int i = 0; inputs[i]; i++) {
        const char *s = inputs[i];
        char *end;
        unsigned char b[16] = {0};
        errno = 0;
        long double v = strtold(s, &end);
        int e = errno == ERANGE;
        memcpy(b, &v, 10);
        if (v != v) { b[7] &= 0xc0; for (int k = 0; k < 7; k++) b[k] = 0; b[9] &= 0x7f; }
        printf("[%s] ", s);
        for (int k = 9; k >= 0; k--) printf("%02x", b[k]);
        printf(" end=%d erange=%d\n", (int)(end - s), e);
    }
    return 0;
}
#else
int main(void) {
    puts("x87 long double: not this target");
    return 0;
}
#endif
