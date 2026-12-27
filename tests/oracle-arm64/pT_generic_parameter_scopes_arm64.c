/* A parameter list means what its names meant where it was written: a later typedef, tag, enumeration or object of
 * the same name in a block does not change the type of an older function pointer. */
#include <stdio.h>
typedef int I; typedef enum { X = -1 } V; struct S { int a; }; enum N { NA = -1 };
typedef int (*En)(enum N); En en;
int (*fn)(int(I)); int (*cb)(int (*)(struct S *, V)); int (*dbl)(int (*)(int (*)(V)));
typedef int Fn(struct S *); Fn *fp; struct H { int (*m)(V); Fn *n; } h; int (*arr[2])(V);
struct S *(*ret)(struct S *); int (*va)(I, ...); int (*ar)(I[3]); int proto(struct S *s, V v) { (void)s; return v; }
static int g(int (*q)(V), struct S *s) {
  typedef double V; struct S { char c; }; struct S t = {1}; (void)t; (void)s;
  return _Generic(q, int (*)(int): 1, default: 0) + 2 * _Generic(q, int (*)(V): 1, default: 0) + 4 * _Generic(s, struct S *: 1, default: 0);
}
int main(void) {
  printf("%d\n", g(0, 0));
  { typedef float I; typedef short V; struct S { long b; };
    printf("%d %d\n", _Generic(fn, int (*)(int (*)(int)): 1, default: 0), _Generic(fn, int (*)(int (*)(I)): 1, default: 0));
    printf("%d\n", _Generic(cb, int (*)(int (*)(struct S *, V)): 1, default: 0));
    printf("%d %d\n", _Generic(dbl, int (*)(int (*)(int (*)(int))): 1, default: 0), _Generic(dbl, int (*)(int (*)(int (*)(V))): 1, default: 0));
    printf("%d %d %d\n", _Generic(fp, int (*)(struct S *): 1, default: 0), _Generic(h.m, int (*)(int): 1, default: 0), _Generic(h.n, int (*)(struct S *): 1, default: 0));
    printf("%d %d\n", _Generic(arr[1], int (*)(int): 1, default: 0), _Generic(*arr, int (*)(V): 1, default: 0));
    printf("%d %d\n", _Generic(va, int (*)(int, ...): 1, default: 0), _Generic(va, int (*)(I, ...): 1, default: 0));
    printf("%d %d\n", _Generic(ar, int (*)(int *): 1, default: 0), _Generic(ar, int (*)(I *): 1, default: 0));
    printf("%d %d\n", _Generic(proto, int (*)(struct S *, V): 1, default: 0), _Generic(&proto, int (*)(struct S *, int): 1, default: 0));
    { int V = 3, I2 = V; (void)I2;
    printf("%d\n", _Generic(h.m, int (*)(int): 1, default: 0)); }
  }
  { enum { I = 4 }; int S = 1; printf("%d %d\n", _Generic(fn, int (*)(int (*)(int)): 1, default: 0) + S - 1, _Generic(proto, int (*)(struct S *, V): I, default: 0)); }
  for (int I = 0; I < 1; I++) printf("%d\n", _Generic(fn, int (*)(int (*)(int)): 1, default: 0));
  printf("%d\n", _Generic(proto, int (*)(struct S *, V): 1, default: 0));
  { enum N { NB = -1 }; printf("%d %d\n", _Generic(en, int (*)(enum N): 1, default: 0), _Generic(en, int (*)(int): 1, default: 0)); }
  printf("%d\n", _Generic(en, int (*)(enum N): 1, default: 0));
  return 0; }
