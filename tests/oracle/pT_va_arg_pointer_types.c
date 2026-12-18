#include <stdio.h>
#include <stdarg.h>

/* va_arg with pointer types: typedef'd record pointers, struct pointers,
   function pointers spelled out and through a block-scope typedef. */
typedef struct PA { int n; int i; } PA;
struct S { int a; double d; char c; };
typedef void (*LF)(void *, int, const char *);
struct Cfg { LF xLog; void *pLogArg; } cfg;

static int g_seen;
static void g(void) { g_seen++; }
static void lg(void *a, int c, const char *m) { printf("log %d %s %d\n", c, m, a == 0); }

static int sum(int k, ...) {
    va_list ap;
    va_start(ap, k);
    PA *p = va_arg(ap, PA *);
    char *s = va_arg(ap, char *);
    struct S *q = va_arg(ap, struct S *);
    void (*fp)(void) = va_arg(ap, void (*)(void));
    const struct S *cq = va_arg(ap, const struct S *);
    unsigned long long u = va_arg(ap, unsigned long long);
    va_end(ap);
    fp();
    return k + p->n + p->i + (int)s[0] + q->a + g_seen + cq->c + (int)u;
}

static void conf(int op, ...) {
    va_list ap;
    va_start(ap, op);
    {
        typedef void (*LOGFUNC_t)(void *, int, const char *);
        LOGFUNC_t xLog = va_arg(ap, LOGFUNC_t);
        cfg.xLog = xLog;
        cfg.pLogArg = va_arg(ap, void *);
    }
    va_end(ap);
}

int main(void) {
    PA a = {1, 2};
    struct S s = {3, 1.5, 'x'};
    printf("%d\n", sum(10, &a, "A", &s, g, &s, 7ULL));
    conf(1, lg, (void *)0);
    cfg.xLog(cfg.pLogArg, 7, "x");
    return 0;
}
