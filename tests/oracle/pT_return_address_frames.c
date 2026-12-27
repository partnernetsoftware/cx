/* __builtin_return_address(0) and __builtin_frame_address(0) in functions whose frame holds a variable-length
 * array or a large object, also when they recurse, take many arguments or are called through a
 * pointer.  A return address must lie between those of a plain call before and after it in the same caller. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long long U;

static volatile int sink;
static void touch(void *p, int n) { memset(p, n & 127, (size_t)n); sink += ((unsigned char *)p)[n - 1]; }

static void *plain(int n) { sink += n; return __builtin_return_address(0); }
static void *vla(int n) { char b[n]; touch(b, n); return __builtin_return_address(0); }
static void *vla_early(int n) { void *r = __builtin_return_address(0); char b[n]; touch(b, n); return r; }
static void *vla_two(int n) {
    int a[n]; long long b[n][2];
    touch(a, (int)sizeof a);
    { char c[n + 1]; touch(c, n + 1); }
    touch(b, (int)sizeof b);
    return __builtin_return_address(0);
}
static void *vla_loop(int n) {
    void *r = 0;
    for (int i = 1; i <= n; i++) { char b[i]; touch(b, i); r = __builtin_return_address(0); }
    return r;
}
static void *large(int n) { char b[6000]; touch(b, 6000); sink += n; return __builtin_return_address(0); }
static void *huge(int n) { char b[70000]; touch(b, 70000); sink += n; return __builtin_return_address(0); }
static void *mixed(int n) {
    char big[5000], b[n];
    touch(big, 5000); touch(b, n);
    return __builtin_return_address(0);
}
static void *recurse(int n) {
    char b[n];
    touch(b, n);
    if (n > 1 && !recurse(n - 1)) return 0;
    return __builtin_return_address(0);
}
static void *many(int a, int b, int c, int d, int e, int f, int g, int h) {
    char v[h];
    touch(v, h);
    sink += a + b + c + d + e + f + g;
    return __builtin_return_address(0);
}
static double real(int n, void **out) { char b[n]; touch(b, n); *out = __builtin_return_address(0); return n * 0.5; }

static int inside(void *low, void *mid, void *high) { return (U)low < (U)mid && (U)mid < (U)high; }

static void direct(void) {
    void *r[24];
    r[0] = plain(1); r[1] = vla(9); r[2] = plain(1); r[3] = vla_early(9); r[4] = plain(1); r[5] = vla_two(5);
    r[6] = plain(1); r[7] = vla_loop(6); r[8] = plain(1); r[9] = vla(300); r[10] = plain(1); r[11] = large(2);
    r[12] = plain(1); r[13] = huge(2); r[14] = plain(1); r[15] = mixed(30); r[16] = plain(1); r[17] = recurse(7);
    r[18] = plain(1); r[19] = many(1, 2, 3, 4, 5, 6, 7, 8); r[20] = plain(1);
    double d = real(6, &r[21]); r[22] = plain(1);
    for (int i = 1; i < 22; i += 2) printf("%d", inside(r[i - 1], r[i], r[i + 1]));
    printf(" %.1f\n", d);
}

static void *(*table[9])(int) = {plain, vla, vla_early, vla_two, vla_loop, large, huge, mixed, recurse};

static void pointers(void) {
    void *first[9];
    for (int k = 0; k < 2; k++)
        for (int i = 0; i < 9; i++) {
            void *r = table[i](12);
            if (!k) first[i] = r;
            else printf("%d", r && r == first[i] && r == first[0]);
        }
    printf("\n");
}

/* one call site: the same address each time, and a value that expressions can use */
static int values(int n) {
    char b[n];
    touch(b, n);
    U x = (U)__builtin_return_address(0);
    return (__builtin_return_address(0) != 0) + 2 * (x == (U)__builtin_return_address(0)) +
           4 * ((char *)__builtin_return_address(0) - (char *)x == 0) + n;
}

/* the frame address stays the same during a call and falls with the depth */
static int frames(int depth, U outer) {
    U before = (U)__builtin_frame_address(0);
    char b[depth + 3];
    touch(b, depth + 3);
    int ok = before && before == (U)__builtin_frame_address(0) && before < outer;
    if (depth) ok &= frames(depth - 1, before);
    return ok && before == (U)__builtin_frame_address(0);
}
static int large_frame(int depth, U outer) {
    char b[9000]; U me = (U)__builtin_frame_address(0);
    touch(b, 9000);
    return me && me < outer && (!depth || large_frame(depth - 1, me)) && me == (U)__builtin_frame_address(0);
}

static int by_ra(const void *a, const void *b) {
    int n = *(const int *)a - *(const int *)b;
    char v[4 + (n & 3)];
    touch(v, (int)sizeof v);
    return __builtin_return_address(0) && __builtin_frame_address(0) ? n : 0;
}

int main(void) {
    int (*f)(int, U) = frames, (*g)(int, U) = large_frame;
    int a[] = {5, 3, 9, 1, 7};
    direct();
    pointers();
    printf("%d %d\n", values(3), values(300));
    U top = (U)__builtin_frame_address(0);
    printf("%d %d %d %d\n", frames(6, top), large_frame(4, top), f(6, top), g(4, top));
    qsort(a, 5, sizeof a[0], by_ra);
    printf("%d %d %d %d %d\n", a[0], a[1], a[2], a[3], a[4]);
    return sink == 0;
}
