/* Two threads call functions that return records: each result belongs to its own call. */
#include <stdio.h>
#include <stdlib.h>
enum { ROUNDS = 12000, MEETINGS = 3 };
typedef struct { short v[3]; } Small;
typedef struct { long v[5]; } Middle;
typedef struct { long v[200]; } Large;
static long bad[2][5];

static Small small(long s) { Small r; for (int i = 0; i < 3; i++) r.v[i] = (short)s; return r; }
static Middle middle(long s) { Middle r; for (int i = 0; i < 5; i++) r.v[i] = s; return r; }
static Large large(long s) { Large r; for (int i = 0; i < 200; i++) r.v[i] = s; return r; }
static int small_bad(Small r, long s) { return r.v[0] != s || r.v[1] != s || r.v[2] != s; }
static int middle_bad(Middle r, long s) { int n = 0; for (int i = 0; i < 5; i++) n += r.v[i] != s; return n != 0; }
static int large_bad(Large r, long s) { int n = 0; for (int i = 0; i < 200; i++) n += r.v[i] != s; return n != 0; }

/* Returns 0 when both threads are here for the Nth time, so each has had its call by then. */
static long at[2];
static long both(long id, long n) {
    __atomic_store_n(&at[id], n, __ATOMIC_RELEASE);
    while (__atomic_load_n(&at[!id], __ATOMIC_ACQUIRE) < n) {}
    return 0;
}

static void work(void *arg) {
    long id = (long)arg, s = id ? 1111 : 22;
    Middle (*volatile call)(long) = middle;
    for (int i = 1; i <= MEETINGS; i++) bad[id][2] += large(s).v[both(id, i)] != s;   /* a result in one place for both is wrong here each time */
    for (int i = 0; i < ROUNDS; i++) {
        bad[id][0] += small_bad(small(s), s);
        bad[id][1] += middle_bad(middle(s), s);
        bad[id][2] += large_bad(large(s), s);
        Large l = large(s);
        bad[id][3] += large_bad(l, s);
        bad[id][4] += middle_bad(call(s), s) + (large(s).v[199] != s);
    }
}

long __builtin_cx_thread_start(void *, void *, unsigned *, void (*)(void *), void *);
static unsigned long block[4];
static unsigned tid;
int main(void) {
    char *stack = malloc(1 << 20);
    if (!stack) return 1;
    block[0] = (unsigned long)block;
    block[1] = (unsigned long)stack + 16384;
    if (__builtin_cx_thread_start(stack + (1 << 20) - 64, block, &tid, work, (void *)1) <= 0) return 1;
    work(0);
    while (__atomic_load_n(&tid, __ATOMIC_ACQUIRE)) {}
    long sum = 0;
    for (int i = 0; i < 10; i++) sum += bad[i / 5][i % 5];
    if (sum) {
        for (int i = 0; i < 5; i++) printf("%ld ", bad[0][i] + bad[1][i]);
        printf("wrong of %d\n", 2 * ROUNDS);
        return 1;
    }
    puts("C1_LINUX_RECORD_RESULTS PASS");
    return 0;
}
