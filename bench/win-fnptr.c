/* Win64 indirect-call micro-benchmark (plans/win64-unannotated-fnptr-abi-design.md section 4, item 5).
 * Times CX-to-CX calls through a function pointer against the same number of direct calls, interleaved
 * in five groups of five pairs, and prints the median pointer/direct ratio in thousandths and the median
 * absolute times of both loops:
 *   WIN_FNPTR ratio_milli=<n> calls=<n> check=<n> direct_ns=<n> pointer_ns=<n>
 * tools/check-win-fnptr-bench.cx pairs candidate and parent builds on one host at eight layouts and bounds
 * the per-call increment of the pointer loop (facts/win-fnptr-bench.tsv). */
#include <stdio.h>
#include <time.h>

enum { CALLS = 4000000, GROUPS = 5, PAIRS = 5 };

/* -DPAD=n (0-7) grows the code before the loops by n statements, shifting their 32-byte alignment
 * without changing them: the gate compares candidate and parent at the same eight layouts */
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

static long long median(long long *v, int n) {
    for (int i = 1; i < n; i++)
        for (int j = i; j > 0 && v[j - 1] > v[j]; j--) { long long t = v[j]; v[j] = v[j - 1]; v[j - 1] = t; }
    return v[n / 2];
}

int main(void) {
    long long ratio[GROUPS * PAIRS], dns[GROUPS * PAIRS], pns[GROUPS * PAIRS];
    int acc = 1, n = 0;
    pad();
    for (int g = 0; g < GROUPS; g++)
        for (int p = 0; p < PAIRS; p++) {
            long long d = direct_run(&acc), q = pointer_run(&acc);
            dns[n] = d;
            pns[n] = q;
            ratio[n++] = d > 0 ? q * 1000 / d : 0;
        }
    printf("WIN_FNPTR ratio_milli=%lld calls=%d check=%d direct_ns=%lld pointer_ns=%lld\n", median(ratio, n), CALLS,
           acc & 1, median(dns, n), median(pns, n));
    return 0;
}
