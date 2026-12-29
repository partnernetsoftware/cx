/* A large local that does not fit the stack of its thread: the program ends at the guard page. It must not go on, and
 * the bytes behind the guard page keep their value. With an argument the local is variable. */
#include <stdio.h>
#include <string.h>

enum { STACK = 128 << 10, LARGE = 524288, GUARD = 65536 };
static volatile int entered, done;
static int variable;

static int fixed(void) {
    char x[LARGE];
    x[0] = 1;
    return x[0];
}

static int sized(int n) {
    char x[n];
    x[0] = 1;
    return x[0];
}

#ifdef _WIN32
void *CreateThread(void *, unsigned long long, unsigned (*)(void *), void *, unsigned, unsigned *);
unsigned WaitForSingleObject(void *, unsigned);
static unsigned work(void *a) {
    (void)a;
    entered = 1;
    done = variable ? sized(LARGE) : fixed();
    return 0;
}
static int start(void) {
    unsigned id;
    void *t = CreateThread(0, STACK, work, 0, 0x10000, &id); /* STACK is the reservation */
    if (t) WaitForSingleObject(t, 20000);
    return !t;
}
#else
#include <signal.h>
#include <sys/mman.h>
#include <unistd.h>
static char *low;
static void on_fault(int s) {
    (void)s;
    int kept = 1;
    for (int i = 0; i < LARGE; i++) kept &= low[i] == 77;
    static const char yes[] = "ended at the guard page, kept=1\n", no[] = "kept=0\n";
    if (entered && !done && kept) write(1, yes, sizeof yes - 1);
    else write(1, no, sizeof no - 1);
    _exit(3);
}
/* On a signal stack, not in a thread: any stack that is not the main one takes the same way. */
static void work(int s) {
    (void)s;
    entered = 1;
    done = variable ? sized(LARGE) : fixed();
}
static int start(void) {
    low = mmap(0, LARGE + GUARD + STACK, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (low == MAP_FAILED || mprotect(low + LARGE, GUARD, PROT_NONE)) return 1;
    memset(low, 77, LARGE);
    stack_t st;
    struct sigaction sa;
    memset(&st, 0, sizeof st);
    memset(&sa, 0, sizeof sa);
    st.ss_sp = low + LARGE + GUARD;
    st.ss_size = STACK;
    sa.sa_handler = work;
    sa.sa_flags = SA_ONSTACK;
    if (sigaltstack(&st, 0) || sigaction(SIGUSR1, &sa, 0)) return 1;
    /* the fault handler runs on the same alternate stack, below what is in use: the array is not touched yet */
    sa.sa_handler = on_fault;
    if (sigaction(SIGSEGV, &sa, 0) || sigaction(SIGBUS, &sa, 0)) return 1;
    raise(SIGUSR1);
    return 0;
}
#endif

int main(int argc, char **argv) {
    (void)argv;
    variable = argc > 1;
    int no = start();
    printf("went on: start=%d done=%d\n", no, done);
    return 0;
}
