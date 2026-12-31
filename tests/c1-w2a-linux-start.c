#include <sys/mman.h>

/* Draft L0 ABI: the kernel writes the same word before clone returns and
 * clears it on exit. The child receives arg, and a returned entry exits only
 * that thread. This probe never calls libc in the child. */
#ifndef C1_W2A_NO_PROTOTYPE
long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid,
                               void (*entry)(void *), void *arg);
#endif

struct Probe {
    unsigned ran;
    unsigned input;
    unsigned result;
    unsigned release;
};

static void worker(void *arg) {
    struct Probe *p = arg;
    while (!__atomic_load_n(&p->release, __ATOMIC_ACQUIRE)) {}
    p->result = p->input ^ 0x55aaU;
    __atomic_fetch_add(&p->ran, 1, __ATOMIC_RELEASE);
}

static int wait_for_exit(unsigned *tid) {
#ifdef __aarch64__
    long nr = 98;
#else
    long nr = 202;
#endif
    for (;;) {
        unsigned expected = __atomic_load_n(tid, __ATOMIC_ACQUIRE);
        if (!expected) return 0;
        /* FUTEX_WAIT, not FUTEX_WAIT_PRIVATE: the kernel clears and wakes. */
        long rc = __syscall6(nr, (long)tid, 0, (long)expected, 0, 0);
        if (rc < 0 && rc != -4 && rc != -11) return 1;
    }
}

static int check_start_and_exit(int early_exit) {
    enum { GUARD = 65536, STACK = 65536, MAP = GUARD + STACK };
    void *mapping;
    unsigned tid = 0;
    struct Probe state = {0, 0x1234U, 0, (unsigned)early_exit};
    unsigned long tcb[4];
    tcb[0] = (unsigned long)tcb;
    tcb[2] = 0;
    tcb[3] = 0;
    mapping = mmap(0, MAP, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mapping == MAP_FAILED) return 10;
    char *stack = (char *)mapping + GUARD;
    tcb[1] = (unsigned long)stack + 16384;
    if (mprotect(stack, STACK, PROT_READ | PROT_WRITE)) {
        munmap(mapping, MAP);
        return 11;
    }
    long child = __builtin_cx_thread_start(stack + STACK, tcb, &tid, worker, &state);
    if (child <= 0) {
        munmap(mapping, MAP);
        return 12;
    }
    if (early_exit) {
        /* Delay join until the kernel has already cleared the TID. The
         * native gate's timeout bounds this observation and the join. */
        while (__atomic_load_n(&tid, __ATOMIC_ACQUIRE)) {}
    } else {
        if (__atomic_load_n(&tid, __ATOMIC_ACQUIRE) != (unsigned)child) return 16;
        __atomic_store_n(&state.release, 1, __ATOMIC_RELEASE);
    }
    if (wait_for_exit(&tid) != 0) return 13;
    unsigned count = __atomic_load_n(&state.ran, __ATOMIC_ACQUIRE);
    if (munmap(mapping, MAP) != 0) return 14;
    if (count != 1) return 15;
    return state.result != (0x1234U ^ 0x55aaU);
}

int main(void) {
    int rc = check_start_and_exit(0);
    if (rc) return rc;
    rc = check_start_and_exit(1);
    return rc ? 32 + rc : 0;
}
