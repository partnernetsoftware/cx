/* "struct T;" in a block declares a new type, before its members are known. */
#include <stdio.h>
struct T { int a; }; struct T *gp; union U { int a; }; int (*p)(struct T *); int (*u)(const union U *);
int main(void) {
  struct T outer = { 3 };
  { struct T; struct T *q = 0; printf("%d %d\n", _Generic(q, struct T *: 1, default: 0), _Generic(gp, struct T *: 1, default: 0));
    printf("%d %d\n", _Generic(p, int (*)(struct T *): 1, default: 0), _Generic(u, int (*)(const union U *): 1, default: 0));
    struct T { char c[7]; }; struct T n = { "ab" }; q = &n; printf("%d %c\n", (int)sizeof *q, q->c[1]); }
  { union U; printf("%d\n", _Generic(u, int (*)(const union U *): 1, default: 0)); union U { char c[3]; }; printf("%d\n", (int)sizeof(union U)); }
  struct T *r = &outer; printf("%d %d\n", r->a, _Generic(p, int (*)(struct T *): 1, default: 0));
  return 0; }
