/* C11 6.7.5: _Alignas applies to function pointers as to any other object. */
#include <stdio.h>
#define LOW(p) (int)((unsigned long long)&(p) & 31)
typedef int (*F)(int);
static int f(int x) { return x; }
static int h(double x, char *y) { return (int)x + *y; }
static char a = 1;
_Alignas(32) int (*g1)(int) = f;
static char b = 2;
static _Alignas(32) int (*g2)(int) = f;
char c = 3;
_Alignas(32) int (*g3)(double, char *) = h;
static char d = 4;
static _Alignas(32) int (*g5)(void);
static char e = 5;
int main(void) {
  _Alignas(32) F r = f;
  printf("%d %d %d %d %d\n", LOW(g1), LOW(g2), LOW(g3), LOW(g5), LOW(r));
  printf("%d %d %d\n", g1(1) + g2(2) + r(4) + (g5 == 0), g3(1.5, &c), a + b + c + d + e);
  return 0;
}
