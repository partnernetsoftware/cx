/* A parameter, a variable or a block-scope enumeration constant hides the typedef of the same name: (M) - x is
 * a subtraction and sizeof(M) the size of the variable, and M is a type again after the block. */
#include <stdio.h>

typedef short M;
typedef struct { int q[9]; } S;
static int g1 = 3;
static int a(int M, int x) { return (M) + x; }
static int b(int M, int x) { return (M) - x; }
static int c(int M, int x) { return -(M) - x; }
static int d(int M, int *x) { return (M) * *x; }
static int e(int M, int x) { return (M) & x; }
static int f(unsigned char M) { return (int)sizeof(M) + (int)sizeof M * 10; }
static int g(int x) { double S = 2; return (int)sizeof(S) + (int)(S) * x + (int)sizeof S; }
static int h(int x) { M y = (M)70000; int M = x; return y * 0 + M + (M) - 1; }
static int i(int x) { { int M = x; x = (M) - 1; } return (M)(x + 65536) + (int)sizeof(M); }
static int j(int M) { int s = (int)sizeof(int[(M) + 1]); return s + M++; }
static int k(int M) { M = M + 1; M += 2; M--; return ~(M) + (M); }
static int l(int M, int x) { return x ? (M) + 1 : (M) - 1; }
static int m(int (*M)(int, int), int x) { return (M)(x, 2) + M(x, 1); }
static int n(int M) { enum { S = 5 }; return (S) + M + (S) - 1; }
typedef struct { int a, b; } Pair;
static int block(int x) { int s = 0; for (int M = 0; M < 2; M++) s += (M) + 1; { M z = (M)65537; s = s * 10 + z; } return s * 10 + (int)sizeof(M) + x; }
static int scoped(int M) { int s = (M) + 1; { typedef unsigned char M; M c = (M)258; s = s * 10 + c + (int)sizeof(M); } return s * 10 + (M) - 1; }
static int used(int Pair, int x) { Pair = Pair * x; { int Pair = 9; x = (Pair) - x; } return (Pair) * 10 + x; }

int main(void) {
  printf("%d %d %d %d %d ", a(6, 2), b(6, 2), c(6, 2), d(6, &g1), e(6, 3));
  printf("%d %d %d %d %d ", f(1), g(4), h(5), i(9), j(3));
  printf("%d %d %d %d ", k(3), l(4, 1), m(a, 5), n(2));
  printf("%d %d %d\n", block(4), scoped(7), used(3, 2)); return 0; }
