/* Records by value among the variable arguments of a call on Windows x86_64: between CX functions, to win64rec.dll
 * (tests/win64-record-abi-host.c) and from it.  Every line must read "V<size> 1111111": a direct call, a pointer
 * call, a pointer without a prototype, a member pointer, a DLL function, the same through a pointer without a
 * prototype, and a variadic CX callback of the DLL.  A negative count means int instead of double partners: a
 * double passed without a prototype is undefined.  The copy behind any record that is not 1, 2, 4 or 8 bytes must be
 * 16-aligned: at##N reads its address from the slot.  MSVC, the default backend and --via-tape. */
#include <stdarg.h>
#include <stdio.h>
#include "win64-record-abi.h"

extern void *LoadLibraryA(const char *);
extern void *GetProcAddress(void *, const char *);

typedef int (*VF)(int, ...);
struct Ops { int id; VF f; };
static int bad;

#define SLOT(N) (N == 1 || N == 2 || N == 4 || N == 8)
#define TEST(N) \
static int own##N(int k, ...) { \
    va_list ap; int n = k < 0 ? -k : k, s = n; va_start(ap, k); \
    while (n--) { \
        R##N p = va_arg(ap, R##N); s = s * 3 + sum(p.b, N); p.b[0] ^= 1; \
        if (k < 0) s += va_arg(ap, int); else s += (int)va_arg(ap, double); } \
    va_end(ap); return s; } \
static int at##N(int k, ...) { \
    va_list ap; long long bits = 0; va_start(ap, k); \
    while (k--) { bits |= (long long)va_arg(ap, char *); (void)va_arg(ap, int); } \
    va_end(ap); return SLOT(N) || !(bits & 15); } \
static R##N make##N(int k) { R##N r; fill(r.b, N, k); return r; } \
static void test##N(void *l) { \
    VF p = own##N, pat = at##N, dll = GetProcAddress(l, "va" #N); \
    int (*old)() = own##N; int (*olddll)() = GetProcAddress(l, "va" #N); \
    int (*cb)(VF, int) = GetProcAddress(l, "cbva" #N); \
    struct Ops ops = {1, own##N}, *q = &ops; \
    R##N a, b; int ok[7], x, y, w; \
    fill(a.b, N, 4); fill(b.b, N, 11); x = sum(a.b, N); y = sum(b.b, N); \
    w = (((3 * 3 + x + 1) * 3 + y + 2) * 3) + x + 3; \
    ok[0] = own##N(3, a, 1.0, b, 2.0, make##N(4), 3.0) == w && at##N(3, a, 1, b, 2, make##N(4), 3); \
    ok[1] = p(3, a, 1.0, b, 2.0, make##N(4), 3.0) == w && pat(3, a, 1, b, 2, make##N(4), 3); \
    ok[2] = old(-3, a, 1, b, 2, a, 3) == w; \
    ok[3] = q->f(3, a, 1.0, b, 2.0, make##N(4), 3.0) == w; \
    ok[4] = dll(3, a, 1.0, b, 2.0, make##N(4), 3.0) == w; \
    ok[5] = olddll(-3, a, 1, b, 2, a, 3) == w; \
    ok[6] = cb(own##N, 4) == w + 1 && sum(a.b, N) == x && sum(b.b, N) == y; \
    printf("V%d ", N); \
    for (int i = 0; i < 7; i++) { printf("%d", ok[i]); if (!ok[i]) bad = 1; } \
    printf("\n"); \
}
SIZES(TEST)

int main(void) {
    void *l = LoadLibraryA("win64rec.dll");
    if (!l) { printf("win64rec.dll not found\n"); return 2; }
#define RUN(N) test##N(l);
    SIZES(RUN)
    return bad;
}
