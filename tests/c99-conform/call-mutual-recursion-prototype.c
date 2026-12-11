// covers: C99-6.5.2.2
#include <stdio.h>

static int odd(int n);
static int even(int n) { return n == 0 ? 1 : odd(n - 1); }
static int odd(int n) { return n == 0 ? 0 : even(n - 1); }
int main(void) {
    printf("%d %d %d %d\n", even(6), odd(6), even(7), odd(7));
    return 0;
}
