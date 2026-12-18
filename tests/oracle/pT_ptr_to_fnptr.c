#include <stdio.h>

/* Pointers to function pointers: through a typedef, spelled out, from an
   address-of a member, and into an array; `*(&m) = f` stores through one. */
typedef void (*LF)(void *, int, const char *);
struct Cfg { int a; LF xLog; void *pLogArg; } cfg;
static void lg(void *a, int c, const char *m) { printf("%d %s %d\n", c, m, a == 0); }
static void lg2(void *a, int c, const char *m) { printf("two %d %s %d\n", c, m, a == 0); }

int main(void) {
    LF xLog = lg;
    void *p = 0;
    int n = 5;
    (*(&cfg.xLog) = (xLog));
    (*(&cfg.pLogArg) = (p));
    (*(&cfg.a) = (n));
    cfg.xLog(cfg.pLogArg, cfg.a, "a");
    void (**pp)(void *, int, const char *) = &cfg.xLog;
    *pp = lg2;
    (*pp)(0, 9, "b");
    LF *q = &cfg.xLog;
    cfg.xLog = lg;
    (**q)(0, 8, "c");
    LF tab[2] = {lg, lg2};
    LF *r = tab + 1;
    (*r)(0, 4, "d");
    r[-1](0, 3, "e");
    return 0;
}
