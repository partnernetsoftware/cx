// covers: C99-6.4.5
#include <stdio.h>

static const char *left(void) { return "ab" "cde"; }
static const char *right(void) { return "abc" "de"; }

int main(void) {
    const char *p = left();
    const char *q = right();
    char copy[] = "abcde";
    copy[2] = 'X';
    /* Pooling is optional. Compare bytes, not literal object addresses. */
    printf("%d %d %d %d\n", p[2], q[2], copy[2], p[5] == q[5]);
    return 0;
}
