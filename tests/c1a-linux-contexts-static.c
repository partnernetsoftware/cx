/* Static program regression test for __builtin_cx_contexts:
 * enables FE_CTX_TABLE in a fully static executable (no dlopen / no host
 * pthread library), registers a custom context table for an mmap-allocated
 * stack, switches onto that mmap stack via SA_ONSTACK + raise(SIGUSR1),
 * exercises Tape stack checks and large-frame arena work on the registered
 * stack, and verifies find_ctx() was hit and the result matches. */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

enum { STACK_BYTES = 131072, GUARD_BYTES = 16384 };

/* Naming sy_foreign_enter enables FE_CTX_TABLE (shared heap + context table)
 * in a static program without linking any dynamic library. */
static void sy_foreign_enter(void) {}

#if defined(__CX_CONTEXT_TABLE__)
struct ctx_entry {
    unsigned seq, epoch;
    int tid;
    unsigned long lo, hi, alo, ahi, ctx, self, block, guard;
};
struct ctx_table {
    struct ctx_entry *(*find)(unsigned long at);
    long (*altstack)(void *lo, void *hi);
    unsigned long *hint, *epoch;
};

static struct ctx_entry alt_entry;
static unsigned long alt_ctx[8];
static struct ctx_table reg_table;
static int find_hits;

__attribute__((no_split_stack)) static struct ctx_entry *find_ctx(unsigned long at) {
    unsigned long hi = __atomic_load_n(&alt_entry.hi, __ATOMIC_ACQUIRE);
    if (hi && at >= alt_entry.lo && at < hi) {
        __atomic_fetch_add(&find_hits, 1, __ATOMIC_RELAXED);
        return &alt_entry;
    }
    return 0;
}

__attribute__((no_split_stack)) static long no_altstack(void *lo, void *hi) {
    return lo || hi ? -1 : 0;
}
#endif

static volatile long alt_sum;
static volatile int alt_ok;

static long recurse_work(int depth, int seed) {
    char buf[2048];
    memset(buf, (seed + depth) & 0x7f, sizeof buf);
    long acc = buf[0] + buf[sizeof buf - 1];
    if (depth <= 0) return acc;
    return acc + recurse_work(depth - 1, seed + 1);
}

__attribute__((no_split_stack)) static void on_usr1(int sig) {
    (void)sig;
    alt_sum = recurse_work(12, 3);
    alt_ok = 1;
}

int main(void) {
    sy_foreign_enter();

    void *mem = mmap(0, STACK_BYTES, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mem == MAP_FAILED) {
        puts("C1A_LINUX_CONTEXTS_STATIC FAIL mmap");
        return 2;
    }

#if defined(__CX_CONTEXT_TABLE__)
    alt_entry.lo = (unsigned long)mem;
    alt_entry.guard = (unsigned long)mem + GUARD_BYTES;
    alt_entry.ctx = (unsigned long)alt_ctx;
    __atomic_store_n(&alt_entry.hi, (unsigned long)mem + STACK_BYTES, __ATOMIC_RELEASE);

    reg_table.find = find_ctx;
    reg_table.altstack = no_altstack;
    void *root = __builtin_cx_contexts(&reg_table);
    if (!root) {
        puts("C1A_LINUX_CONTEXTS_STATIC FAIL register");
        munmap(mem, STACK_BYTES);
        return 2;
    }
#endif

    stack_t ss;
    memset(&ss, 0, sizeof ss);
    ss.ss_sp = mem;
    ss.ss_size = STACK_BYTES;
    if (sigaltstack(&ss, 0) != 0) {
        puts("C1A_LINUX_CONTEXTS_STATIC FAIL sigaltstack");
        munmap(mem, STACK_BYTES);
        return 2;
    }

    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_usr1;
    sa.sa_flags = SA_ONSTACK;
    if (sigaction(SIGUSR1, &sa, 0) != 0) {
        puts("C1A_LINUX_CONTEXTS_STATIC FAIL sigaction");
        munmap(mem, STACK_BYTES);
        return 2;
    }

    if (raise(SIGUSR1) != 0) {
        puts("C1A_LINUX_CONTEXTS_STATIC FAIL raise");
        munmap(mem, STACK_BYTES);
        return 2;
    }

    long expected = recurse_work(12, 3);
    munmap(mem, STACK_BYTES);

#if defined(__CX_CONTEXT_TABLE__)
    int hits = __atomic_load_n(&find_hits, __ATOMIC_RELAXED);
    if (!alt_ok || alt_sum != expected || hits <= 0) {
        printf("C1A_LINUX_CONTEXTS_STATIC FAIL ok=%d got=%ld expected=%ld hits=%d\n",
               (int)alt_ok, (long)alt_sum, expected, hits);
        return 1;
    }
#else
    if (!alt_ok || alt_sum != expected) {
        printf("C1A_LINUX_CONTEXTS_STATIC FAIL ok=%d got=%ld expected=%ld\n",
               (int)alt_ok, (long)alt_sum, expected);
        return 1;
    }
#endif
    puts("C1A_LINUX_CONTEXTS_STATIC PASS");
    return 0;
}
