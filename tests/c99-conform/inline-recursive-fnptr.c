// covers: C99-6.7.4
#include <stdio.h>

typedef int (*Visit)(int);
static inline int triangular(int n);
static Visit visitor = triangular;
static inline int triangular(int n) { return n > 0 ? n + visitor(n - 1) : 0; }

int main(void) {
    printf("%d %d %d\n", visitor(0), visitor(5), triangular(7));
    return 0;
}
