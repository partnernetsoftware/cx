/* C99 7.21.4.3, 7.21.4.5: strcoll and strxfrm in the C locale. */
#include <stdio.h>
#include <string.h>

static int sgn(int x) { return x < 0 ? -1 : x > 0 ? 1 : 0; }

int main(void) {
    printf("sc %d %d %d\n", sgn(strcoll("abc", "abd")), sgn(strcoll("abc", "abc")), sgn(strcoll("abd", "abc")));
    char buf[16];
    memset(buf, 'X', sizeof buf);
    size_t n0 = strxfrm(0, "hello", 0);
    size_t n1 = strxfrm(buf, "hello", 4);
    printf("sx0 %lu %lu\n", (unsigned long)n0, (unsigned long)n1);
    size_t n2 = strxfrm(buf, "hello", sizeof buf);
    printf("sx1 %lu %s\n", (unsigned long)n2, buf);
    return 0;
}
