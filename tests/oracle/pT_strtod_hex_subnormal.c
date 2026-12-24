/* Hex inputs that round up to the least normal (or sit just below it), printed as bit
 * patterns with the end offset. ERANGE is not printed: it is implementation-defined here.
 * On Windows the UCRT reference is wrong here (0x0.fffffffffffff8p-1022 -> 2^-1020,
 * 0x1.fffffffffffff8p-1023 -> 2^-1019, 0x1.fffffffffffffp-1023 -> 0), so
 * tests/oracle-win-expected/ pins the Linux output. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *inputs[] = {
    "0x0.fffffffffffff8p-1022", "0x0.fffffffffffff7p-1022", "0x0.fffffffffffff9p-1022",
    "0x1.fffffffffffffp-1023", "0x1.fffffffffffff8p-1023", "0x1.fffffffffffff7p-1023",
    "0x0.ffffffp-126", "0x0.fffffe8p-126", 0
};

int main(void) {
    for (int i = 0; inputs[i]; i++) {
        const char *s = inputs[i];
        char *end;
        unsigned long long b;
        unsigned int fb;
        double d = strtod(s, &end);
        int dn = (int)(end - s);
        memcpy(&b, &d, sizeof b);
        float f = strtof(s, &end);
        int fn = (int)(end - s);
        memcpy(&fb, &f, sizeof fb);
        printf("[%s] d=%016llx end=%d f=%08x end=%d\n", s, b, dn, fb, fn);
    }
    return 0;
}
