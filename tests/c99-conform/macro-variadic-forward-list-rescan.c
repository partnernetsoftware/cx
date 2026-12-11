// covers: C99-6.10.3
#include <stdio.h>

#define DATA 4, 7, 9
#define INVOKE(fn, ...) fn(__VA_ARGS__)
#define EXPAND(...) INVOKE(WEIGHT, __VA_ARGS__)
#define WEIGHT(x, y, z) ((x) + 10 * (y) + 100 * (z))

int main(void) {
    int a = EXPAND(DATA);
    int b = EXPAND(2, 3, 5);
    printf("%d %d\n", a, b);
    return 0;
}
