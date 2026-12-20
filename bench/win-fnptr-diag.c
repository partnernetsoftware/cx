/* Win64 indirect-call diagnostic (plans/win64-unannotated-fnptr-abi-design.md section 4, item 5).
 * The same loops as bench/win-fnptr.c, reported raw instead of as one median ratio, so that a
 * same-host comparison of two builds can tell which side moved:
 *   WIN_FNPTR_DIAG layout direct=<off> pointer=<off> step=<off> landing=<0|1>
 *   WIN_FNPTR_DIAG sample=<i> direct_ns=<n> pointer_ns=<n> ratio_milli=<n>
 * <off> is the body address modulo 64 (loop and call-target alignment).  landing=1 means the pointer
 * value is an MS entry preceded by a jmp-to-body landing (the internal fast path can take it).
 * Driven by tools/diag-win-fnptr.cx; prints only, never gates. */
#include <stdio.h>
#include <time.h>

enum { CALLS = 4000000, SAMPLES = 10 };

/* -DPAD=n (0-7) grows the code before the loops by n statements, shifting their 32-byte alignment
 * without changing them: a layout sweep separates alignment effects from the call sequence itself */
#ifndef PAD
#define PAD 0
#endif
static volatile int pad_sink;
static void pad(void) {
#if PAD > 0
    pad_sink = pad_sink * 3 + 1;
#endif
#if PAD > 1
    pad_sink = pad_sink * 5 + 2;
#endif
#if PAD > 2
    pad_sink = pad_sink * 7 + 3;
#endif
#if PAD > 3
    pad_sink = pad_sink * 9 + 4;
#endif
#if PAD > 4
    pad_sink = pad_sink * 11 + 5;
#endif
#if PAD > 5
    pad_sink = pad_sink * 13 + 6;
#endif
#if PAD > 6
    pad_sink = pad_sink * 15 + 7;
#endif
}

static int step(int x, int k) { return (x ^ k) + (k & 7); }
static int (*volatile via)(int, int) = step;

static long long now_ns(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (long long)t.tv_sec * 1000000000LL + t.tv_nsec;
}

static long long direct_run(int *acc) {
    long long t0 = now_ns();
    int x = *acc;
    for (int i = 0; i < CALLS; i++) x = step(x, i);
    *acc = x;
    return now_ns() - t0;
}

static long long pointer_run(int *acc) {
    int (*f)(int, int) = via;
    long long t0 = now_ns();
    int x = *acc;
    for (int i = 0; i < CALLS; i++) x = f(x, i);
    *acc = x;
    return now_ns() - t0;
}

/* the body behind a function pointer: on win/x86_64 an MS entry preceded by its jmp rel32 landing */
static const unsigned char *body_of(const void *p, int *landing) {
    const unsigned char *b = (const unsigned char *)p;
    *landing = 0;
#if defined(_WIN32) && defined(__x86_64__)
    /* The .141 fast path uses a CXMS header rather than a jump landing. */
    if (b[-8] == 'C' && b[-7] == 'X' && b[-6] == 'M' && b[-5] == 'S')
        return b + *(const int *)(b - 4);
    if (b[-5] == 0xe9) {
        *landing = 1;
        return b + *(const int *)(b - 4);
    }
#endif
    return b;
}

int main(void) {
    int acc = 1, l0 = 0, l1 = 0, l2 = 0;
    pad();
    unsigned long long d = (unsigned long long)body_of((const void *)direct_run, &l0);
    unsigned long long p = (unsigned long long)body_of((const void *)pointer_run, &l1);
    unsigned long long s = (unsigned long long)body_of((const void *)via, &l2);
    printf("WIN_FNPTR_DIAG layout pad=%d direct=%llu pointer=%llu step=%llu landing=%d\n", PAD, d & 63, p & 63,
           s & 63, l2);
    for (int i = 0; i < SAMPLES; i++) {
        long long dn = direct_run(&acc), pn = pointer_run(&acc);
        printf("WIN_FNPTR_DIAG sample=%d direct_ns=%lld pointer_ns=%lld ratio_milli=%lld\n", i, dn, pn,
               dn > 0 ? pn * 1000 / dn : 0);
    }
    printf("WIN_FNPTR_DIAG check=%d\n", acc & 1);
    return 0;
}
