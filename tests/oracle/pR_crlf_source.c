/* CRLF-source compile regression test (Windows line endings: \r\n). */
#include <stdio.h>

// Single-line comment ending with CRLF
#define ADD3(a, b, c) \
    ((a) + \
     (b) + \
     (c))

static int sum_pair(int x, int y) {
    return ADD3(x, y, 10);
}

int main(void) {
    const char *s = "crlf-ok";
    int v = sum_pair(12, 20);
    printf("%s %d\n", s, v);
    return 0;
}
