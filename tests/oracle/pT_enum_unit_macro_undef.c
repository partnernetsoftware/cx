/* Regression test: #undef + same-named global,
 * local enum lexical scope restoration, and value/case/array/sizeof consistency. */
#include <stdio.h>

#define K 1
static int before_undef(void) { int a[K]; return K * 10 + (int)(sizeof a / sizeof a[0]); }
#undef K

int K = 33;
static int G = 77;

static int test_reuse_and_scope(int q) {
    int r = 0;
    {
        enum { G = 5 };
        int a[G];
        switch (q) {
        case G: r = G * 100 + (int)(sizeof a / sizeof a[0]) * 10; break;
        default: r = 0; break;
        }
    }
    return r + G;
}

int main(void) {
    int b = before_undef();
    int k0 = K;
    K++;
    printf("%d %d %d %d\n", b, k0, K, test_reuse_and_scope(5));
    return 0;
}
