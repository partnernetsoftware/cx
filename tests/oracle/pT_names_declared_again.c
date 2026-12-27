/* Declarations that repeat a name and are correct: tentative definitions, linkage, inner scopes, tags and members. */
#include <stdio.h>
int tentative; int tentative; int tentative = 3; extern int tentative;
static int inside = 4; extern int inside;
typedef int T;
int f(int); int f(int a); int f(int x) { return x + 1; }
struct x { int x; struct { int y; } z; int y; };
struct Flex { int n; int rows[]; };
struct Void { void *p, *q; void (*call)(void); };
enum { A = 1, B };
static int callback(int (*a)(int a), int b) { return a(b); }
static int array(int n, int row[n]) { return row[n - 1]; }
static int nothing(void) { return 7; }
static int label(int x) { x: if (x > 3) return x; x++; goto x; }
static int shadow(int n) {
  int sum = 0;
  { int n = 5; sum += n; { int n = 6; sum += n; } }
  for (int n = 0; n < 2; n++) { int n = 7; sum += n; }
  for (int i = 0; i < 2; i++) for (int i = 0; i < 2; i++) sum += i;
  if (n) { int t = 1; sum += t; } else { int t = 2; sum += t; }
  switch (n) { case 1: { int t = 3; sum += t; } break; default: { int t = 4; sum += t; } }
  return sum;
}
static int inner(void) {
  int t = 0;
  { enum { B = 8 }; int T = B; t += T; }
  { typedef char U; U c = 'a'; t += (int)sizeof c; }
  return t;
}
int main(void) {
  extern int tentative; int f(int);
  struct x x = {1, {2}, 3}; int A = 9; T t = 2; struct Void v = {0, 0, 0};
  t += inner();
  int a = 1, b = 2; int c = a ? b : a, d = (T)a * b; int row[2] = {5, 6};
  b: a++; if (a < 4) goto b;
  printf("%d %d %d %d\n", tentative, inside, t, f(1));
  printf("%d %d %d %d %d\n", x.x, x.z.y, x.y, A, B);
  printf("%d %d %d %d\n", a, b, c, d);
  printf("%d %d %d %d %d\n", callback(f, 2), array(2, row), nothing(), label(1), shadow(1));
  printf("%d %d\n", (int)sizeof(struct Flex), v.p == v.q);
  return 0;
}
