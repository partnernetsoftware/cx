// covers: C99-6.10.1 6.10.3
#include <stdio.h>

#define VALUE 7
#define VALUE 7
#ifdef VALUE
static int first(void) { return VALUE; }
#endif
#undef VALUE
#ifndef VALUE
#define VALUE(x) ((x) + 13)
#else
#error expected VALUE to be undefined
#endif
static int second(void) { return VALUE(5); }
#undef VALUE
#define VALUE 23

int main(void) {
    printf("%d %d %d\n", first(), second(), VALUE);
    return 0;
}
