#include <stdio.h>

/* A store through the address of an object, *&x = v, writes the object in its own type and nothing beside it. */

struct S { float f; unsigned u; _Bool b; unsigned char c, d; short s, t; double e; int i, j; };

static void show(const char *n, struct S *s) {
    printf("%s f=%g u=%u b=%d c=%d d=%d s=%d t=%d e=%g i=%d j=%d\n", n, s->f, s->u, s->b, s->c, s->d, s->s, s->t, s->e, s->i, s->j);
}

#define INIT {1, 2, 1, 3, 4, 5, 6, 7, 8, 9}

int main(void) {
    struct S x, z = INIT; int v = 1; float r = 9; double d = 9; float *p = &r;
    x = z; *&x.f = 1; show("f=1", &x);
    x = z; *&x.f = v; show("f=v", &x);
    x = z; *(&x.f) = 2.5; show("f=2.5", &x);
    x = z; *&x.f += 1; show("f+=1", &x);
    x = z; *&x.f += r; show("f+=r", &x);
    x = z; *&x.b -= 1; show("b-=1", &x);
    x = z; *&x.b = 5; show("b=5", &x);
    x = z; *&x.c = 300; show("c=300", &x);
    x = z; *&x.c += 300; show("c+=300", &x);
    x = z; *&x.s = v; show("s=v", &x);
    x = z; *&x.s += 70000; show("s+=70000", &x);
    x = z; *&x.e = 1; show("e=1", &x);
    x = z; *&x.e += v; show("e+=v", &x);
    x = z; *&x.i = 1; show("i=1", &x);
    x = z; *&x.i -= 20; show("i-=20", &x);
    x = z; *&x.u |= 1; show("u|=1", &x);
    *&r = 1; printf("%g", r); *&r = v; printf(" %g", r); *&r += 1; printf(" %g", r); *&d = 1; printf(" %g", d); *&d += v; printf(" %g", d); *p = 1; printf(" %g", r); *p += 1; printf(" %g\n", r);
    return 0;
}
