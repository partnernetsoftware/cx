// covers: C99-6.5.15 C99-6.5.17
#include <stdio.h>

static int finish(int x) { return x += 2, x * 3; }
static int pair(int a, int b) { return 10 * a + b; }
int main(void) {
    int n = 0, seen = 0;
    while (++n, n < 3) seen += n;
    do { seen += 2; } while (--n, n > 1);
    if (++seen, n == 1) seen += 4;
    int result = n ? (seen += 2), seen + n : 0;
    printf("%d %d %d\n", seen, finish(result), pair((n += 2, n), 7));
    return 0;
}
