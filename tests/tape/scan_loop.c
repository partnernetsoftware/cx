/* cxawk field scanner shape. The host times allocation, fill and four scans. */
#include <stdio.h>
#include <stdlib.h>
static unsigned char ws[256];
static long count_fields(const unsigned char *s, long n) {
    long at = 0, k = 0;
    while (at < n) {
        while (at < n && ws[s[at]]) at++;
        if (at >= n) break;
        while (at < n && !ws[s[at]]) at++;
        k++;
    }
    return k;
}
int main(void) {
    long n = 4L << 20, i, k = 0, r;
    unsigned char *b = malloc(n);
    if (!b) return 1;
    ws[' '] = ws['\t'] = ws['\n'] = 1;
    for (i = 0; i < n; i++) b[i] = (i % 7 == 0) ? ' ' : (unsigned char)('a' + i % 26);
    for (r = 0; r < 4; r++) k += count_fields(b, n);
    printf("fields=%ld\n", k);
    free(b);
    return 0;
}
