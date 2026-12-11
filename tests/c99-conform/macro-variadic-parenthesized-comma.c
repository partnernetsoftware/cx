// covers: C99-6.10.3
#include <stdio.h>

#define INVOKE(fn, ...) fn(__VA_ARGS__)
#define REPEAT(...) do { __VA_ARGS__; __VA_ARGS__; } while (0)
static int ticks;
static int step(int n) { ticks += n; return ticks; }
static int combine(int a, int b) { return 10 * a + b; }

int main(void) {
    int x = INVOKE(combine, (step(1), 6), 7);
    REPEAT(step(2));
    printf("%d %d\n", x, ticks);
    return 0;
}
