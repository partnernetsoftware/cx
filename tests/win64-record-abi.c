/* Records by value through function pointers from GetProcAddress on Windows x86_64, both directions, against
 * win64rec.dll (tests/win64-record-abi-host.c, built by the reference toolchain).  Every line must read
 * "R<size> 1111111": first and stack argument, result, callback, callback result, caller's copy intact after
 * a callee overwrote its parameter, and the same call through an explicit cast; then "F8 1111". */
#include <stdio.h>
#include "win64-record-abi.h"

extern void *LoadLibraryA(const char *);
extern void *GetProcAddress(void *, const char *);

static int bad;
static void show(const char *name, int *ok, int n) {
    printf("%s ", name);
    for (int i = 0; i < n; i++) { printf("%d", ok[i]); if (!ok[i]) bad = 1; }
    printf("\n");
}

#define TEST(N) \
static int take##N(R##N p, int a, double b, float c, int d, R##N q) { \
    int s = sum(p.b, N) + 2 * sum(q.b, N) + a + (int)b + (int)c + d; p.b[0] = q.b[0] = 0; return s; } \
static R##N give##N(int k, R##N r) { for (int i = 0; i < N; i++) r.b[i] = (unsigned char)(r.b[i] ^ k); return r; } \
static void test##N(void *l) { \
    int (*first)(R##N, int) = GetProcAddress(l, "first" #N); \
    int (*stack)(int, double, int, float, R##N, int) = GetProcAddress(l, "stack" #N); \
    R##N (*make)(int, R##N) = GetProcAddress(l, "make" #N); \
    int (*cb)(int (*)(R##N, int, double, float, int, R##N), int) = GetProcAddress(l, "cb" #N); \
    int (*cbret)(R##N (*)(int, R##N), int) = GetProcAddress(l, "cbret" #N); \
    int (*dirty)(R##N) = GetProcAddress(l, "dirty" #N); \
    int (*own)(R##N, int, double, float, int, R##N) = take##N; \
    R##N r, m, w, q; int ok[7], s; \
    fill(r.b, N, 9); s = sum(r.b, N); fill(q.b, N, 5); \
    ok[0] = first(r, 6) == s * 3 + 6; \
    ok[1] = stack(1, 2.0, 3, 4.0f, r, 5) == s * 3 + 15; \
    m = make(4, r); for (int i = 0; i < N; i++) w.b[i] = (unsigned char)(r.b[i] + 4 + i); \
    ok[2] = sum(m.b, N) == sum(w.b, N); \
    fill(m.b, N, 3); fill(w.b, N, 10); \
    ok[3] = cb(take##N, 3) == sum(m.b, N) + 2 * sum(w.b, N) + 11 && own(r, 1, 2.0, 3.0f, 4, q) == s + 2 * sum(q.b, N) + 10; \
    fill(m.b, N, 6); for (int i = 0; i < N; i++) m.b[i] ^= 6; \
    ok[4] = cbret(give##N, 6) == sum(m.b, N); \
    ok[5] = dirty(r) == s && sum(r.b, N) == s; \
    ok[6] = ((int (*)(R##N, int))GetProcAddress(l, "first" #N))(r, 6) == s * 3 + 6 && \
            sum(((R##N (*)(int, R##N))GetProcAddress(l, "make" #N))(4, r).b, N) == sum(make(4, r).b, N); \
    show("R" #N, ok, 7); \
}
SIZES(TEST)

static double mine(F8 f, D8 d) { return f.v[0] + 10 * f.v[1] + 100 * d.d; }

int main(void) {
    void *l = LoadLibraryA("win64rec.dll");
    if (!l) { printf("win64rec.dll not found\n"); return 2; }
#define RUN(N) test##N(l);
    SIZES(RUN)
    F8 f = {{1, 2}};
    D8 d = {2.5};
    int ok[4];
    ok[0] = ((double (*)(F8, float))GetProcAddress(l, "f8"))(f, 3.0f) == 321;
    double (*pd)(double, D8) = (double (*)(double, D8))GetProcAddress(l, "d8");
    ok[1] = pd(4.0, d) == 42.5;
    F8 (*pf)(float) = (F8 (*)(float))GetProcAddress(l, "rf8");
    F8 r = pf(1.5f);
    ok[2] = r.v[0] == 1.5f && r.v[1] == 2.5f;
    double (*pc)(double (*)(F8, D8)) = GetProcAddress(l, "cf8");
    ok[3] = pc(mine) == 544;
    show("F8", ok, 4);
    return bad;
}
