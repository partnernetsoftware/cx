/* C99 6.2.1p4: an enumeration constant of a block hides the file-scope object of the same name in every constant context. */
#include <stdio.h>
static char U = 7; char V[9]; static struct { char c[3]; } W; static short X; static double Y;
static int f(int k) { switch (k) { case 1: return 1; } return 0; }
#define USES(k, N) do { char a[sizeof(N)]; static int st = sizeof(N); enum { Q = sizeof(N) }; struct B { int b : sizeof(N); char z[sizeof N]; } b; char m[N + 1][2]; \
  printf("%d: %d %d %d %d %d %d %d %d %d\n", k, (int)sizeof(char[sizeof(N)]), (int)sizeof(char[sizeof N]), (int)sizeof a, st, Q, (int)sizeof b.z, (int)sizeof m, (int)sizeof(char[N]), (int)sizeof(char[sizeof(N + 1)])); \
  } while (0)
static void g(void) { enum { U = 4, V = 5, W = 6 }; { enum { X = 3, Y = 2 }; USES(1, U); USES(2, V); USES(3, W); USES(4, X); USES(5, Y); } printf("%d %d\n", (int)sizeof(char[sizeof(X)]), (int)sizeof(char[sizeof(Y)])); }
int main(void) { g(); printf("%d %d %d %d %d\n", (int)sizeof(char[sizeof(U)]), (int)sizeof(char[sizeof(V)]), (int)sizeof(char[sizeof(W)]), (int)sizeof(char[sizeof(X)]), (int)sizeof(char[sizeof(Y)]));
  { char U = 1; short V = 2; printf("%d %d\n", (int)sizeof(char[sizeof(U)]), (int)sizeof(char[sizeof(V)])); }
  { long X = 1; char Y = 1; static double U = 1; printf("%d %d %d\n", (int)sizeof(char[sizeof(X)]), (int)sizeof(char[sizeof(Y)]), (int)sizeof(char[sizeof(U)])); }
  return f(0); }
