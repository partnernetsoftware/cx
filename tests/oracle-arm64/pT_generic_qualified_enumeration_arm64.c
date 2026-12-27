/* A pointer to a qualified enumeration fits no pointer to the qualified integer type. */
#include <stdio.h>
enum A { A1 }; enum N { N1 = -1 }; typedef const enum A CA;
const enum A *pc; const unsigned *pu; volatile enum N *pn; enum A **pp; const enum A **ppc; enum A *const pk = 0; const enum A v = A1;
int (*f)(const enum A *); int (*h)(CA); int (*k)(enum A *const); int (*m)(const unsigned *);
int main(void) {
  printf("%d %d %d\n", _Generic(pc, const unsigned *: 1, default: 0), _Generic(pu, const enum A *: 1, default: 0), _Generic(pn, volatile int *: 1, default: 0));
  printf("%d %d %d\n", _Generic(pp, unsigned **: 1, default: 0), _Generic(ppc, const unsigned **: 1, default: 0), _Generic(pk, unsigned *: 1, default: 0));
  printf("%d %d %d\n", _Generic(v, unsigned: 1, default: 0), _Generic(f, int (*)(const unsigned *): 1, default: 0), _Generic(h, int (*)(unsigned): 1, default: 0));
  printf("%d %d %d\n", _Generic(k, int (*)(unsigned *): 1, default: 0), _Generic(m, int (*)(CA *): 1, default: 0), _Generic(f, int (*)(CA *): 1, default: 0));
  printf("%d\n", _Generic(pc, const unsigned *: 1, const enum A *: 2, default: 0));
  return 0; }
