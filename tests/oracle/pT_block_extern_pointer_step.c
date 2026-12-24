/* C99 6.5.2.4, 6.5.6: a pointer declared extern in a block steps by the size of what it points to. */
#include <stdio.h>
struct S { char c; int v[40]; } ss[5] = {{1, {2}}, {3, {4}}, {5, {6}}, {7, {8}}, {9, {10}}}; long long la[6] = {10, 11, 12, 13, 14, 15}; int ia[6] = {20, 21, 22, 23, 24, 25}; double da[6] = {.5, 1.5, 2.5, 3.5, 4.5, 5.5}; char *na[6] = {"a", "b", "c", "d", "e", "f"}; short ha[6] = {1, 2, 3, 4, 5, 6}; signed char ca[6] = {-1, -2, -3, -4, -5, -6}; float fa[6] = {1, 2, 3, 4, 5, 6}; _Bool ba[6] = {0, 1, 0, 1, 1, 0};
struct S *sp; long long *lp; int *ip; double *dp; char **np; short *hp; signed char *cp; float *fp; _Bool *bp;
#define T1(p, a, F) do { p = a; p++; ++p; printf(F " ", *p); p += 2; printf(F " ", *p); p -= 1; p--; printf(F " ", *p); --p; printf(F " ", *p++); printf(F " ", *++p); printf(F " %d\n", *(p - 1), (int)(p - a)); p = p + 1; printf("%d ", (int)(p - a)); int k = 2; p -= k; p += k - 1; printf("%d\n", (int)(p - a)); } while (0)
static void b(void) { extern struct S *sp; extern long long *lp; extern int *ip; extern double *dp; extern char **np; extern short *hp; extern signed char *cp; extern float *fp; extern _Bool *bp;
 T1(lp, la, "%lld"); T1(ip, ia, "%d"); T1(dp, da, "%g"); T1(np, na, "%s"); T1(hp, ha, "%d"); T1(cp, ca, "%d"); T1(fp, fa, "%g"); T1(bp, ba, "%d");
 sp = ss; sp++; ++sp; printf("%d ", sp->c); sp += 2; printf("%d ", sp->v[0]); sp--; printf("%d ", sp->c); sp -= 1; printf("%d %d\n", sp->c, (int)(sp - ss)); }
int main(void) { b(); return 0; }
