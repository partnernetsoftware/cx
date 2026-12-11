// covers: C99-6.7.4
#include <stdio.h>
static inline int increment(int x) { return x + 1; }
inline int twice(int x) { return x * 2; }
extern int twice(int);
static int call(int (*fn)(int), int x) { return fn(x); }
int main(void) {
    printf("%d %d %d\n", increment(5), call(increment, 10), call(twice, 9));
    return 0;
}
