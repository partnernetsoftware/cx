/* Isomorphic Windows x86_64 host-ABI probe: struct-stored GetProcAddress,
 * 2-level forwarding, real msvcrt qsort callback into Tape, and pure Tape callback. */
#include <stddef.h>

extern void *LoadLibraryA(const char *);
extern void *GetProcAddress(void *, const char *);

typedef unsigned int (*getpid_fn)(void);
typedef void (*host_qsort_fn)(void *, size_t, size_t, int (*)(const void *, const void *));
typedef int (*binop_fn)(int, int);

struct HostOps {
    getpid_fn getpid;
    host_qsort_fn qsort;
};

static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return (a > b) - (a < b);
}

static int tape_add(int a, int b) { return a + b; }
static int apply_cb(binop_fn fn, int a, int b) { return fn(a, b); }

static int level2_getpid(const struct HostOps *ops) {
    return ops->getpid() > 0 ? 0 : 13;
}

static int level1_getpid(const struct HostOps *ops) {
    return level2_getpid(ops);
}

static int call_once(void) {
    void *hk = LoadLibraryA("kernel32.dll");
    void *hm = LoadLibraryA("msvcrt.dll");
    if (!hk || !hm) return 10;
    struct HostOps ops;
    ops.getpid = (getpid_fn)GetProcAddress(hk, "GetCurrentProcessId");
    ops.qsort = (host_qsort_fn)GetProcAddress(hm, "qsort");
    if (!ops.getpid || !ops.qsort) return 11;
    /* 1. Direct struct-stored GetProcAddress call */
    if (ops.getpid() == 0) return 12;
    /* 2. Two-level function forwarding of struct-stored host pointer */
    if (level1_getpid(&ops) != 0) return 13;
    /* 3. Real msvcrt qsort calling back into a Tape comparator */
    int arr[6] = { 50, 10, 40, 20, 60, 30 };
    ops.qsort((void *)arr, (size_t)6, sizeof(int), cmp_int);
    for (int i = 0; i < 6; i++) {
        if (arr[i] != (i + 1) * 10) return 14;
    }
    /* 4. Pure Tape-to-Tape callback sanity */
    if (apply_cb(tape_add, 19, 23) != 42) return 15;
    return 0;
}

int main(void) {
    int even = call_once();
    int odd = 1 + call_once();
    return even == 0 && odd == 1 ? 0 : 3;
}
