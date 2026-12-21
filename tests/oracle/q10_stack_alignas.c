/* q10 oracle: stack alignas <= 64 (32/64) dual-backend parity (default == tape == gcc):
 * 1. variadic va_arg + alignas(64) local
 * 2. >6 / >8 integer args (stack-passed args) + aligned local
 * 3. setjmp/longjmp + function-pointer callback (qsort comparator)
 * 4. struct with alignas(64) member and array of such structs
 * 5. VLA, deep recursion, early return before alignas, and value preservation. */
#include <stdio.h>
#include <stdint.h>
#include <stdalign.h>
#include <stdarg.h>
#include <setjmp.h>
#include <stdlib.h>

struct T32 { char c; } __attribute__((aligned(32)));
struct T64 { char c; } __attribute__((aligned(64)));
struct M64 { char p; _Alignas(64) long v; };

static int bad, checks;

static void ck(const void *p, unsigned long n) {
    if (((uintptr_t)p) % n != 0) bad++;
    checks++;
}

static long va_aligned(int n, ...) {
    alignas(64) long buf[4];
    ck(buf, 64);
    va_list ap;
    va_start(ap, n);
    long sum = 0;
    for (int i = 0; i < n; i++) sum += va_arg(ap, long);
    va_end(ap);
    buf[0] = sum;
    return buf[0];
}

static long many_args_aligned(long a1, long a2, long a3, long a4, long a5,
                              long a6, long a7, long a8, long a9, long a10) {
    alignas(64) long tmp[2];
    ck(tmp, 64);
    tmp[0] = a1 + a2 + a3 + a4 + a5 + a6 + a7 + a8 + a9 + a10;
    return tmp[0];
}

static jmp_buf g_jb;
static void do_longjmp(int v) {
    alignas(64) char pad[16];
    ck(pad, 64);
    longjmp(g_jb, v);
}

static int setjmp_aligned(void) {
    alignas(64) int local_v;
    ck(&local_v, 64);
    local_v = 123;
    int r = setjmp(g_jb);
    if (r == 0) do_longjmp(42);
    ck(&local_v, 64);
    return r == 42 ? local_v : -1;
}

static int cmp_aligned(const void *a, const void *b) {
    alignas(64) int scratch[4];
    ck(scratch, 64);
    int x = *(const int *)a, y = *(const int *)b;
    scratch[0] = (x > y) - (x < y);
    return scratch[0];
}

static int early_ret(int flag) {
    if (flag) return 77;
    alignas(64) char buf[16];
    buf[0] = 55;
    ck(buf, 64);
    return buf[0];
}

static long deep_align(int d, long acc) {
    char vla[d + 1];
    char ap[d * 3 + 5];
    vla[0] = (char)(d + 1);
    ap[0] = (char)(d + 2);

    struct T32 a;
    struct T64 b;
    struct M64 m;
    struct M64 marr[3];
    alignas(32) char c32[7];
    alignas(64) long l64;
    alignas(64) int i64;
    alignas(64) char b64[19];

    l64 = acc + 100 + d;
    i64 = d * 17 + 3;
    b64[0] = (char)(d + 9);
    c32[0] = (char)(d + 4);
    m.v = d * 11;
    marr[2].v = d * 13;

    ck(&a, 32); ck(&b, 64); ck(&m, 64); ck(&m.v, 64);
    ck(&marr[0], 64); ck(&marr[1].v, 64); ck(&marr[2].v, 64);
    ck(c32, 32); ck(&l64, 64); ck(&i64, 64); ck(b64, 64);

    long sub = d > 0 ? deep_align(d - 1, acc + 1) : 0;
    if (vla[0] != (char)(d + 1) || ap[0] != (char)(d + 2) ||
        l64 != acc + 100 + d || i64 != d * 17 + 3 ||
        b64[0] != (char)(d + 9) || c32[0] != (char)(d + 4) ||
        m.v != d * 11 || marr[2].v != d * 13) {
        bad += 1000;
    }
    return sub + l64 + i64;
}

int main(void) {
    if (va_aligned(9, 1L, 2L, 3L, 4L, 5L, 6L, 7L, 8L, 9L) != 45) return 2;
    if (many_args_aligned(1, 2, 3, 4, 5, 6, 7, 8, 9, 10) != 55) return 3;
    if (setjmp_aligned() != 123) return 4;
    int arr[5] = {5, 1, 4, 2, 3};
    qsort(arr, 5, sizeof(int), cmp_aligned);
    for (int i = 0; i < 5; i++) if (arr[i] != i + 1) return 5;
    if (early_ret(1) != 77) return 10;
    if (early_ret(0) != 55) return 11;
    long total = 0;
    for (int d = 0; d < 6; d++) total += deep_align(d, d * 10);
    printf("bad=%d total=%ld\n", bad, total);
    return bad == 0 && checks > 200 ? 0 : 1;
}
