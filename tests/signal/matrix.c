/* Behaviour of <signal.h> on Linux and macOS: every line must equal the host cc's.
   tools/check-real-signal-legacy.cx builds it with both backends. */
#include <errno.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static volatile int calls, good, depth, deepest;
static volatile double scale = 1.0;
static char alternate[262144];
static jmp_buf back;
static volatile long nowhere;

static void one(int s) { calls++; good += s == SIGUSR1; }
static void two(int s) { calls += 10; }
static void info(int s, siginfo_t *i, void *u) {
    scale = scale * 1.5 + 0.25;
    calls++;
    good += i->si_signo == s && i->si_code == SI_USER && i->si_pid == getpid() && i->si_uid == getuid() && u != 0;
}
static void fault(int s, siginfo_t *i, void *u) {
    good = (s == SIGSEGV || s == SIGBUS) && i->si_signo == s && (long)i->si_addr == nowhere;
    longjmp(back, 7);
}
static void nest(int s) {
    depth++;
    if (depth > deepest) deepest = depth;
    if (calls++ < 2) raise(s);
    depth--;
}
static void where(int s, siginfo_t *i, void *u) {
    char here;
    good = &here >= alternate && &here < alternate + sizeof alternate && i->si_signo == s;
}
static int set(int sig, void (*handler)(int), int flags) {
    struct sigaction a;
    memset(&a, 0, sizeof a);
    a.sa_handler = handler; a.sa_flags = flags;
    sigemptyset(&a.sa_mask);
    return sigaction(sig, &a, 0);
}
static int set3(int sig, void (*handler)(int, siginfo_t *, void *), int flags) {
    struct sigaction a;
    memset(&a, 0, sizeof a);
    a.sa_sigaction = handler; a.sa_flags = SA_SIGINFO | flags;
    sigemptyset(&a.sa_mask);
    return sigaction(sig, &a, 0);
}
static void reset(void) { calls = good = depth = deepest = 0; }

/* A child signals this process while it waits in read, then writes one byte.  0: the signal came before read. */
static int interrupted_read(int flags, int wait) {
    int fd[2], status = 0;
    char byte = 0;
    reset();
    set(SIGUSR1, one, flags);
    if (pipe(fd)) { printf("pipe failed\n"); return 1; }
    int parent = getpid(), child = fork();
    if (!child) {
        usleep(wait); kill(parent, SIGUSR1);
        usleep(wait); write(fd[1], "x", 1);
        _exit(0);
    }
    errno = 0;
    int n = (int)read(fd[0], &byte, 1), e = errno;
    waitpid(child, &status, 0);
    close(fd[0]); close(fd[1]);
    if (!flags && n == 1 && wait < 800000) return 0;
    printf("read flags=%s n=%d eintr=%d calls=%d\n", flags ? "restart" : "none", n, n < 0 && e == EINTR, calls);
    return 1;
}

int main(void) {
    struct sigaction old;
    sigset_t block, before, now;
    double kept = 3.25;
    long sum = 0;

    int r = set(SIGUSR1, one, 0);
    for (int i = 0; i < 500; i++) { kept += 0.5; sum += i; kill(getpid(), SIGUSR1); }
    printf("one r=%d calls=%d good=%d kept=%.2f sum=%ld\n", r, calls, good, kept, sum);

    reset();
    r = set3(SIGUSR1, info, 0);
    for (int i = 0; i < 40; i++) { kept *= 1.01; sum ^= i; kill(getpid(), SIGUSR1); }
    printf("info r=%d calls=%d good=%d kept=%.6f scale=%.6e sum=%ld\n", r, calls, good, kept, scale, sum);

    r = sigaction(SIGUSR1, 0, &old);
    printf("query r=%d same=%d siginfo=%d\n", r, old.sa_sigaction == info, (old.sa_flags & SA_SIGINFO) != 0);

    reset();
    memset(&old, 0, sizeof old);
    set(SIGUSR1, two, SA_RESTART);
    sigaction(SIGUSR1, 0, &old);
    set(SIGUSR1, SIG_IGN, 0);
    r = raise(SIGUSR1);
    printf("ignore r=%d calls=%d was=%d restart=%d\n", r, calls, old.sa_handler == two, (old.sa_flags & SA_RESTART) != 0);
    sigaction(SIGUSR1, &old, &old);
    raise(SIGUSR1);
    printf("restore calls=%d ignored=%d\n", calls, old.sa_handler == SIG_IGN);

    reset();
    nowhere = 16;
    set3(SIGSEGV, fault, SA_NODEFER);
    set3(SIGBUS, fault, SA_NODEFER);
    for (int i = 0; i < 2; i++) {
        int j = setjmp(back);
        if (!j) *(volatile int *)nowhere = 1;
        printf("fault jump=%d address=%d\n", j, good);
        good = 0;
    }
    set(SIGSEGV, SIG_DFL, 0);
    set(SIGBUS, SIG_DFL, 0);

    reset();
    set(SIGUSR1, nest, 0); raise(SIGUSR1);
    printf("defer calls=%d deepest=%d\n", calls, deepest);
    reset();
    set(SIGUSR1, nest, SA_NODEFER); raise(SIGUSR1);
    printf("nodefer calls=%d deepest=%d\n", calls, deepest);

    reset();
    set(SIGUSR1, one, SA_RESETHAND); raise(SIGUSR1);
    sigaction(SIGUSR1, 0, &old);
    printf("once calls=%d default=%d\n", calls, old.sa_handler == SIG_DFL);

    reset();
    set(SIGUSR1, one, 0);
    sigemptyset(&block);
    r = sigaddset(&block, SIGUSR1);
    printf("set add=%d member=%d other=%d", r, sigismember(&block, SIGUSR1), sigismember(&block, SIGUSR2));
    r = sigprocmask(SIG_BLOCK, &block, &before);
    raise(SIGUSR1);
    int held = calls;
    sigprocmask(SIG_SETMASK, 0, &now);
    int blocked = sigismember(&now, SIGUSR1);
    sigprocmask(SIG_SETMASK, &before, 0);
    printf(" block=%d held=%d blocked=%d delivered=%d\n", r, held, blocked, calls);
    sigfillset(&block); sigdelset(&block, SIGINT);
    printf("fill int=%d term=%d\n", sigismember(&block, SIGINT), sigismember(&block, SIGTERM));

    reset();
    stack_t stack;
    memset(&stack, 0, sizeof stack);
    stack.ss_sp = alternate; stack.ss_size = sizeof alternate;
    r = sigaltstack(&stack, 0);
    set3(SIGUSR1, where, SA_ONSTACK); raise(SIGUSR1);
    int on = good;
    good = 0;
    set3(SIGUSR1, where, 0); raise(SIGUSR1);
    printf("altstack r=%d on=%d off=%d\n", r, on, good);

    for (int wait = 50000; !interrupted_read(0, wait); wait *= 2) {}
    interrupted_read(SA_RESTART, 50000);

    void (*was)(int) = signal(SIGUSR2, two);
    int first = was == SIG_DFL;
    was = signal(SIGUSR2, SIG_IGN);
    printf("signal default=%d previous=%d ignored=%d\n", first, was == two, signal(SIGUSR2, SIG_DFL) == SIG_IGN);

    errno = 0; r = set(SIGKILL, one, 0);
    printf("kill r=%d einval=%d", r, errno == EINVAL);
    errno = 0; r = set(1000, one, 0);
    printf(" range r=%d einval=%d", r, errno == EINVAL);
    errno = 0; r = signal(SIGKILL, one) == SIG_ERR;
    printf(" signal=%d einval=%d\n", r, errno == EINVAL);

    int status = 0;
    fflush(stdout);
    int child = fork();
    if (!child) { set(SIGUSR1, one, 0); set(SIGUSR1, SIG_DFL, 0); raise(SIGUSR1); _exit(3); }
    waitpid(child, &status, 0);
    printf("default killed=%d by=%d\n", WIFSIGNALED(status), WTERMSIG(status) == SIGUSR1);
    return 0;
}
