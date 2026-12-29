/* __builtin_return_address(0) of a function called through a pointer, in a program whose function pointers are
 * platform entries on every target: Windows, macOS and, because of the object in .text, Linux.  The address is
 * in the caller, between those of the plain calls before and after, not in the code that adapts the call. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long long U;

#if defined(__APPLE__) && !defined(__cx__)
#define TEXT "__TEXT,__const"
#else
#define TEXT ".text"
#endif
__attribute__((section(TEXT))) static const unsigned char blob[] = {0xc3, 0x90, 0x90, 0x90};

static volatile int sink;
static void *here;

static void *plain(int n) { sink += n; return __builtin_return_address(0); }
static void *vla(int n) { char b[n]; memset(b, 1, (size_t)n); sink += b[n - 1]; return __builtin_return_address(0); }
static int many(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j) {
    here = __builtin_return_address(0);
    return a + b + c + d + e + f + g + h + i + j;
}
/* a pointer call inside a function that was called through a pointer itself */
static void *(*inner)(int) = vla;
static void *nested(int n) {
    void *a = plain(n), *b = inner(n), *c = plain(n), *mine = __builtin_return_address(0);
    printf("%d ", (U)a < (U)b && (U)b < (U)c);
    return mine;
}
/* a direct call below a function that was called through a pointer */
static void *below(int n) {
    void *a = plain(n), *b = vla(n), *c = plain(n);
    printf("%d ", (U)a < (U)b && (U)b < (U)c);
    return __builtin_return_address(0);
}

static int order(const void *a, const void *b) {
    int n = *(const int *)a - *(const int *)b;
    char v[5 + (n & 3)];
    memset(v, 1, sizeof v);
    return vla(4) && __builtin_return_address(0) ? n * v[0] : 0;
}

#define BETWEEN(call) do { void *a = plain(1), *b = (call), *c = plain(1); \
    printf("%d ", (U)a < (U)b && (U)b < (U)c); } while (0)

int main(void) {
    void *(*p)(int) = plain; void *(*q)(int) = vla; void *(*r)(int) = nested; void *(*s)(int) = below;
    int (*m)(int, int, int, int, int, int, int, int, int, int) = many;
    int a[] = {4, 2, 5, 1, 3};
    BETWEEN(p(1)); BETWEEN(q(20)); BETWEEN(r(5)); BETWEEN(s(5));
    printf("\n");
    int t;
    BETWEEN((t = m(1, 2, 3, 4, 5, 6, 7, 8, 9, 10), here));
    printf("%d\n", t);
    qsort(a, 5, sizeof a[0], order);
    printf("%d %d %d %d %d %d\n", a[0], a[1], a[2], a[3], a[4], blob[0]);
    return 0;
}
