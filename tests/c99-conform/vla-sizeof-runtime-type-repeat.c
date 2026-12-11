// covers: C99-6.7.5.2 C99-6.5.3
#include <stddef.h>
#include <stdio.h>

static int count;
static int next(int n) { ++count; return n; }

int main(void) {
    int n = 3;
    size_t a = sizeof(int[next(n)]) / sizeof(int);
    n += 2;
    size_t b = sizeof(int[next(n)]) / sizeof(int);
    printf("%zu %zu %d\n", a, b, count);
    return 0;
}
