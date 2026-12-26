/* Two enumerations are two types, also where both have the type of an integer. */
#include <stdio.h>
enum A { A1 }; enum B { B1 }; typedef enum { C1 } C; typedef enum { D1 = -1 } D;
enum A a; enum B b; C c; enum A *pa; enum B *pb; int fa(enum A); int fc(C);
int (*qa)(enum A); int (*qb)(enum B); int (*qc)(C); int (*qd)(D); int (*qu)(unsigned); int (*qi)(int);
int par(enum B x, C y) { return _Generic(x, enum A: 1, enum B: 2) * 10 + _Generic((y), enum A: 1, C: 3); }
int main(void) {
  printf("%d %d %d\n", _Generic(a, enum A: 1, enum B: 2), _Generic(b, enum A: 1, enum B: 2), _Generic(c, enum A: 1, C: 2));
  printf("%d %d\n", _Generic(pa, enum A *: 1, enum B *: 2), _Generic(pb, enum A *: 1, enum B *: 2));
  printf("%d %d %d\n", _Generic(qa, int (*)(enum B): 1, default: 2), _Generic(qb, int (*)(enum B): 1, default: 2), _Generic(qc, int (*)(enum B): 1, default: 2));
  printf("%d %d %d\n", _Generic(qa, int (*)(unsigned): 1, default: 2), _Generic(qd, int (*)(int): 1, default: 2), _Generic(qu, int (*)(C): 1, default: 2));
  printf("%d %d\n", _Generic(qi, int (*)(D): 1, default: 2), _Generic(qa, int (*)(enum A): 1, int (*)(enum B): 2, default: 3));
  printf("%d\n", par(B1, C1));
  enum A { X1 }; enum A l; enum B m; extern enum B b;
  printf("%d %d %d\n", _Generic(a, enum A: 1, default: 2), _Generic(l, enum A: 1, default: 2), _Generic(m, enum B: 1, default: 2));
  printf("%d %d\n", _Generic(qa, int (*)(enum A): 1, default: 2), _Generic(b, enum A: 1, enum B: 2));
  { enum B { Y1 }; printf("%d %d\n", _Generic(qb, int (*)(enum B): 1, default: 2), _Generic(b, enum B: 1, default: 2)); }
  printf("%d %d\n", _Generic(qb, int (*)(enum B): 1, default: 2), _Generic(fa, int (*)(enum A): 1, default: 2));
  return 0; }
