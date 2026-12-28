/* One arm of ?: has no value (GNU C): the result has none, and only the arm that is chosen runs. */
#include <stdio.h>
struct S { int a, b; };
static struct S mk(int k) { struct S s = {k, k}; printf("mk %d\n", k); return s; }
static void f(int k) { printf("f %d\n", k); }
int main(void) {
    for (int c = 0; c < 2; c++) {
        c ? 0L : f(1);
        c ? f(2) : (void)1;
        c ? mk(3) : f(4);
        c ? f(5) : mk(6);
        c ? 1.5 : f(7);
        c ? f(8) : 1.5L;
        c ? "x" : f(9);
        c ? f(10) : (void)c;
        c ? (c ? 1 : f(11)) : f(12);
        c ? printf("yes\n") : ({ int i = 1; if (i) printf("no\n"); });
    }
    long t = 2;
    do {
        (1 ? printf("t=%ld\n", t) : ({ while (1) printf("error\n"); }));
        t--;
    } while (t);
    int *p = 0;
    return _Generic((__typeof(p ? 0L : (void)0) *){0}, void *: 0, default: 1);
}
