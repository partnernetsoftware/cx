// covers: C99-6.5.2.2
/* An extension that POSIX asks for (dlsym): a void * holds a pointer to function. Each call through the dereferenced cast
 * has its result checked here, because C gives no meaning to the conversion. */
#include <stdio.h>

struct holder { void *p; void *t[2]; };
static int next(int a) { return a + 1; }
static short less(short a) { return a - 1; }
static long long wide(long long a) { return a - (1LL << 40); }
static double half(int a) { return a / 2.0; }
static float twice(float a) { return a * 2; }
static int mixed(float a, double b) { return a * b; }
static void *get(int i) { return i ? (void *)next : 0; }
static int bad;
#define IS(e, want) do { if ((e) != (want)) { bad++; printf("line %d\n", __LINE__); } } while (0)

int main(void)
{
    void *q = (void *)next, **z = &q;
    struct holder h = {(void *)next, {(void *)next, (void *)next}}, *r = &h;
    IS((*(int (*)(int))q)(5), 6);
    IS((**(int (*)(int))q)(7), 8);
    IS((*(int (*)(int))*z)(8), 9);
    IS((*(int (*)(int))h.p)(1), 2);
    IS((*(int (*)(int))r->t[1])(2), 3);
    IS((**(int (*)(int))r->p)(3), 4);
    IS((*(int (*)(int))get(1))(4), 5);
    IS((*(int (*)(int))q)((*(int (*)(int))z[0])(1)), 3);
    q = (void *)less;
    IS((*(short (*)(short))q)(-5), -6);
    q = (void *)wide;
    IS((*(long long (*)(long long))q)(1), 1 - (1LL << 40));
    q = (void *)half;
    IS((*(double (*)(int))q)(3) * 2, 3.0);
    q = (void *)twice;
    IS((*(float (*)(float))q)(1.25f) + 1, 3.5f);
    q = (void *)mixed;
    IS((*(int (*)(float, double))q)(2.5f, 4), 10);
    printf("wrong %d\n", bad);
    return bad != 0;
}
