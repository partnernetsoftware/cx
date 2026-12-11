/* Whole-family C99 regression test for Batch 2 3 silent wrong values:
 * 1. Simple escape sequences (\a \b \f \n \r \t \v \\ \' \" \?) in char & string literals
 * 2. Signed enum width & signedness (NEG = -32769, POS = 32768)
 * 3. C99 for-init declaration shadowing outer local variable
 */
#include <stdio.h>

enum SignedE { NEG = -32769, POS = 32768 };

static const char g_esc[] = "\a\b\f\n\r\t\v\\\'\"\?";

int main(void) {
    /* 1. Simple escapes in char literals, string literals, and global string init */
    const char *s = "\a\b\f\n\r\t\v\\\'\"\?";
    int chs[11] = { '\a', '\b', '\f', '\n', '\r', '\t', '\v', '\\', '\'', '\"', '\?' };
    int sum_ch = 0, sum_s = 0, sum_g = 0;
    for (int i = 0; i < 11; i++) {
        sum_ch += chs[i];
        sum_s += (unsigned char)s[i];
        sum_g += (unsigned char)g_esc[i];
    }
    printf("esc %d %d %d %d %d\n", (int)'\a', (unsigned char)s[0], sum_ch, sum_s, sum_g);

    /* 2. Signed enum width & signedness */
    enum SignedE e = NEG;
    enum SignedE p = POS;
    printf("enum %d %lld %d %lld\n", (e < 0) ? 1 : 0, (long long)e, (p > 0) ? 1 : 0, (long long)p);

    /* 3. C99 for-init shadowing */
    int x = 25;
    int acc = 0;
    for (int x = 3; x < 6; x++) {
        acc += x;
    }
    printf("for %d %d\n", x, acc);
    return 0;
}
