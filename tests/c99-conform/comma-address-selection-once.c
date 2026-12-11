// covers: C99-6.5.17 C99-6.5.16
#include <stdio.h>

static int seq;
static int advance(int digit) { seq = 10 * seq + digit; return seq; }

int main(void) {
    int a[3] = {3, 5, 7};
    *(advance(2), advance(4), a + 1) += 9;
    int n = (advance(8), a[1]);
    printf("%d %d %d %d\n", seq, n, a[0], a[2]);
    return 0;
}
