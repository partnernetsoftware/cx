/* cxbun Finding F1: tight calls of small static helpers. */
#include <stdio.h>
static int is_digit(int c) { return c >= '0' && c <= '9'; }
static int is_ws(int c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == 0x0B || c == 0x0C; }
int main(void) {
    long i, s = 0;
    for (i = 0; i < 15000000; i = i + 1)
        s = s + is_digit((int)(i & 63)) + is_ws((int)(i & 31));
    printf("%ld\n", s);
    return 0;
}
