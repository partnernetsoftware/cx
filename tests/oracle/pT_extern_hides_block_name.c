/* C99 6.2.1p4, 6.2.2p4: an extern declaration in a block hides the enumeration constant, typedef or variable of the enclosing block. */
#include <stdio.h>
int Z = 9;
double Y = 2.5;
short X = 11;
int A[3] = {1, 2, 3};
struct R { char c[6]; } W = {{1, 2, 3, 4, 5, 6}};
int *P = &Z;
int fn(int x) { return x + 42; }
static int constant(void) { enum { Z = 3 }; int r = Z; { extern int Z; r = r * 100 + Z; Z = 7; r = r * 100 + Z; } return r * 10 + Z; }
static int type(void) { typedef char Y; int r = (int)sizeof(Y); { extern double Y; r = r * 10 + (int)sizeof(Y); r = r * 10 + (Y > 2); } return r * 10 + (int)sizeof(Y); }
static int extent(void) { enum { X = 5 }; int r; { extern short X; char a[sizeof(X)]; r = (int)sizeof a; } { char a[X]; return r * 10 + (int)sizeof a; } }
static int variable(void) { char X = 1; { extern short X; int r = X * 10 + (int)sizeof(X); X = 12; return r; } }
static int array(void) { enum { A = 8 }; { extern int A[3]; A[1] += 5; return (int)sizeof A + A[1] * 100; } }
static int record(void) { typedef long W; { extern struct R W; return (int)sizeof(W) * 100 + W.c[4]; } }
static int pointer(void) { enum { P = 1 }; { extern int *P; return *P + (int)sizeof(P); } }
static int call(void) { enum { fn = 6 }; int r = fn; { extern int fn(int); r = r * 100 + fn(1); } return r * 10 + fn; }
static int again(void) { enum { Z = 3 }; { extern int Z; int r = Z; { enum { Z = 4 }; r = r * 10 + Z; { typedef short Z; r = r * 10 + (int)sizeof(Z); { extern int Z; r = r * 10 + Z; } } } return r * 10 + Z; } }
static int bound(void) { enum { Z = 3 }; { extern int Z; int r = (int)sizeof(char[Z == 7 ? 1 : 2]); { int a[Z]; return r * 100 + (int)sizeof a; } } }
static int loop(void) { int s = 0; for (int Z = 0; Z < 2; Z++) { extern int Z; s = s * 10 + Z; } return s; }
int main(void) {
  printf("%d %d %d\n", constant(), type(), extent());
  printf("%d %d %d\n", variable(), array(), record());
  printf("%d %d %d %d\n", pointer(), call(), again(), loop());
  printf("%d %d %d %d\n", bound(), Z, X, A[1]);
  return 0;
}
