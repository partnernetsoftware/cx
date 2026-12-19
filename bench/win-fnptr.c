/* Win64 indirect-call micro-benchmark (plans/win64-unannotated-fnptr-abi-design.md section 4, item 5).
 * Times CX-to-CX calls through a function pointer against the same number of direct calls, interleaved
 * in five groups of five pairs, and prints the median pointer/direct ratio in thousandths:
 *   WIN_FNPTR ratio_milli=<n> calls=<n>
 * The ratio removes the runner's speed; tools/check-win-fnptr-bench.cx compares it with
 * facts/win-fnptr-bench.tsv. */
#include <stdio.h>
#include <time.h>

enum { CALLS = 4000000, GROUPS = 5, PAIRS = 5 };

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
    long long ratio[GROUPS * PAIRS];
    int acc = 1, n = 0;
    for (int g = 0; g < GROUPS; g++)
        for (int p = 0; p < PAIRS; p++) {
            long long d = direct_run(&acc), q = pointer_run(&acc);
            ratio[n++] = d > 0 ? q * 1000 / d : 0;
        }
    printf("WIN_FNPTR ratio_milli=%lld calls=%d check=%d\n", median(ratio, n), CALLS, acc & 1);
    return 0;
}
