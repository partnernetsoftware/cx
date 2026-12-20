#include <stdio.h>

/* A function-pointer typedef whose parameter list declares another function pointer inline,
   T (*name)(...).  The legacy x86_64 backend refused every call through such a signature
   ("fnptr-call parameter type or count") once the signature reached the call (pkgs/vm/pc.cx:
   ((vmp_clone_fn)code)(flags, stack, fn, arg, &ctid)).  The shapes: a cast of void *, a typed
   local, a global, a global array element, a struct field, a dereferenced pointer, an unnamed
   inline parameter, a nested pointer returning a pointer, and an inline parameter last. */
typedef long (*clone_fn)(long, void *, void (*fn)(void *), void *, volatile int *);
typedef int (*apply_fn)(int (*)(int, int), int, int);
typedef long (*last_fn)(long, char *(*pick)(char *(*)(int), int));

struct ops { clone_fn clone; apply_fn apply; };

static int seen;
static void work(void *a) { seen += *(int *)a; }
static int add(int a, int b) { return a + b; }
static int mul(int a, int b) { return a * b; }
static char *name(int i) { return i ? "one" : "zero"; }
static char *pick(char *(*f)(int), int i) { return f(i); }

static long do_clone(long f, void *s, void (*fn)(void *), void *arg, volatile int *t) {
    fn(arg);
    *t = (int)f + *(int *)s;
    return f * 2;
}
static int do_apply(int (*op)(int, int), int a, int b) { return op(a, b) + 1; }
static long do_last(long n, char *(*p)(char *(*)(int), int)) { return n + (long)p(name, 1)[0]; }

static volatile int tid[3];
clone_fn gclone;
apply_fn gapply[2];

int main(void) {
    void *code = (void *)do_clone, *acode = (void *)do_apply;
    int slot = 2, one = 1, ten = 10;
    long r0 = ((clone_fn)code)(5, (void *)&one, work, &ten, &tid[slot]);
    clone_fn lc = do_clone;
    long r1 = lc(7, &one, work, &one, &tid[0]);
    gclone = do_clone;
    long r2 = gclone(9, &ten, work, &one, &tid[1]);
    gapply[0] = do_apply; gapply[1] = (apply_fn)acode;
    int a0 = gapply[0](add, 3, 4), a1 = gapply[slot - 1](mul, 3, 4);
    struct ops o = {do_clone, do_apply};
    long r3 = o.clone(1, &one, work, &one, &tid[0]);
    int a2 = o.apply(mul, 5, 6);
    apply_fn *pa = &gapply[0];
    int a3 = (*pa)(add, 20, 22);
    long l0 = ((last_fn)(void *)do_last)(100, pick);
    printf("%ld %ld %ld %ld %d %d %d %d %ld seen=%d tid=%d,%d,%d\n", r0, r1, r2, r3, a0, a1, a2, a3, l0, seen,
           tid[0], tid[1], tid[2]);
    return 0;
}
