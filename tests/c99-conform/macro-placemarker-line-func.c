// covers: C99-6.4.2.2 C99-6.10.1 C99-6.10.3.3 C99-6.10.8
#include <stdio.h>
#define JOIN_RAW(a, b) a ## b
#define JOIN(a, b) JOIN_RAW(a, b)
#define EMPTY
#define STEM val
#if defined(STEM) && !defined MISSING_STEM
static int JOIN(STEM, EMPTY) = 9;
#else
#error bad defined expression
#endif
static int show(void) {
    int line = __LINE__;
    printf("%s %d %d %d\n", __func__, __LINE__ - line, JOIN(EMPTY, val), JOIN(val, ));
    return 0;
}
int main(void) { return show(); }
