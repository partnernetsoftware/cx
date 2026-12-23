/* A block-scope enumeration constant hides the parameter or variable of the same name from its declaration to
 * the end of the block, in values, extents and constant expressions; a later declaration hides it again. */
#include <stdio.h>

enum { G = 4 };
static int global = 8;

static int value(unsigned char N) {
    int s = N;
    { enum { N = 1 }; int a = N * 2, b = N; int c[N + 2]; s = s * 1000 + a * 100 + b * 10 + (int)(sizeof c / sizeof c[0]); }
    return s * 10 + N;
}
static int nest(int N) {
    int s = N;
    { enum { N = 1 }; s = s * 10 + N;
      { int N = 7; s = s * 10 + N; { enum { N = 3 }; s = s * 10 + N; } N++; s = s * 10 + N; }
      s = s * 10 + N; }
    return s * 10 + N;
}
static int from_self(int N) { { enum { M = 6, N = M + 1, K = N * 2 }; return N * 100 + K; } }
static int loop(void) {
    int s = 0;
    for (int N = 0; N < 3; N++) { s += N; enum { N = 10 }; s += N; }
    return s;
}
static int picks(int k, int N) {
    { enum { N = 2 }; switch (k) { case N: return 20 + N; case N + 1: return 30 + N; } }
    return N;
}
static int hides_global(void) { int s = global; { enum { global = 3 }; s = s * 10 + global; } return s * 10 + global; }
static int hides_file_enum(int G) { int s = G; { enum { G = 9 }; s = s * 10 + G; } return s * 10 + G; }
static double real(double N) { double s = N; { enum { N = 2 }; s = s * 10 + N / 4; } return s + N; }
static int static_local(void) { static int N = 6; int s = N; { enum { N = 1 }; s = s * 10 + N; } return s * 10 + N; }

int main(void) {
    printf("%d %d %d %d\n", value(6), nest(2), from_self(1), loop());
    printf("%d %d %d\n", picks(2, 7), picks(3, 7), picks(4, 7));
    printf("%d %d\n", hides_global(), hides_file_enum(2));
    printf("%g %d\n", real(1.5), static_local());
    return 0;
}
