/* A program without <setjmp.h> can have a function of that name: it is called as any other, by its name or by the name in
 * parentheses, and writes its own small object only. */
#include <stdio.h>
#ifdef __aarch64__ /* the static C library of the reference has a global one that its start code needs */
#define OWN static
#else
#define OWN
#endif
OWN int setjmp(long *p);
static struct { long before[8], x, after[40]; } o;
static int plain(int k) { return 3 + setjmp(&o.x) * k; }
static int parens(int k) { return 3 + (setjmp)(&o.x) * k; }
static int twice(int k) { return 100 - (k - (setjmp(&o.x) + ((setjmp))(&o.x))); }
static int pointer(int k) { int (*f)(long *) = setjmp; return k - f(&o.x); }
static int check(void) {
    int bad = 0;
    for (int i = 0; i < 8; i++) bad += o.before[i] != 77;
    for (int i = 0; i < 40; i++) bad += o.after[i] != 77;
    return bad;
}
int main(void) {
    int r;
    for (int i = 0; i < 8; i++) o.before[i] = 77;
    for (int i = 0; i < 40; i++) o.after[i] = 77;
    r = plain(4);
    printf("%d %d %ld\n", r, check(), o.x);
    r = parens(4);
    printf("%d %d %ld\n", r, check(), o.x);
    r = twice(4);
    printf("%d %d %ld\n", r, check(), o.x);
    r = pointer(4);
    printf("%d %d %ld\n", r, check(), o.x);
    return 0;
}
OWN int setjmp(long *p) { *p += 5; return (int)*p + 5; }
