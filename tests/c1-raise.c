/* raise() is for the thread that calls it: the handler runs there before raise returns, or, if that thread has the
   signal blocked, when it lets it through. Each of three threads and the main one do that ROUNDS times, one after the
   other, while the others wait. abort() of a thread ends the process by SIGABRT, with the signal at its default,
   ignored, blocked or with a handler that returns; a handler that ends the process runs in that thread. A handler that
   forks returns in both: the child ends by SIGABRT as well. The text of the header in a string stays as it is.
   -DHOST: the same with pthread_create, for another compiler. */
static const char text[] = "static int raise(int sig) { return kill(getpid(), sig); }";
static const char header[] = "static int raise(int __cxrt_sig) { return kill(getpid(), __cxrt_sig); }";
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#ifdef HOST
#include <pthread.h>
#include <sys/prctl.h>
#define NO_CORE() prctl(PR_SET_DUMPABLE, 0)
#else
#ifdef __aarch64__
#define NO_CORE() __syscall6(167, 4, 0, 0, 0, 0, 0) /* prctl(PR_SET_DUMPABLE, 0) */
#else
#define NO_CORE() __syscall6(157, 4, 0, 0, 0, 0, 0)
#endif
long __builtin_cx_thread_start(void *, void *, unsigned *, void (*)(void *), void *);
#endif

enum { ROUNDS = 1000, THREADS = 3, WAYS = 6, TIMES = 8 };
static int hits, elsewhere, early, late, done;
static int *owner; /* the errno of a thread names it */
static void set_owner(void) { __atomic_store_n(&owner, &errno, __ATOMIC_RELEASE); }
static int is_owner(void) { return __atomic_load_n(&owner, __ATOMIC_ACQUIRE) == &errno; }

static void handler(int sig) {
    (void)sig;
    if (!is_owner()) __atomic_fetch_add(&elsewhere, 1, __ATOMIC_ACQ_REL);
    __atomic_fetch_add(&hits, 1, __ATOMIC_ACQ_REL);
}
static int count(void) { return __atomic_load_n(&hits, __ATOMIC_ACQUIRE); }

static void raises(void *p) {
    sigset_t set, old;
    (void)p;
    set_owner();
    sigemptyset(&set);
    sigaddset(&set, SIGUSR1);
    for (int i = 0; i < ROUNDS; i++) {
        int n = count();
        if (raise(SIGUSR1) || count() != n + 1) late++;
        n = count();
        sigprocmask(SIG_BLOCK, &set, &old);
        if (raise(SIGUSR1) || count() != n) early++;
        sigprocmask(SIG_SETMASK, &old, 0);
        if (count() != n + 1) late++;
    }
    __atomic_fetch_add(&done, 1, __ATOMIC_ACQ_REL);
}
static int block;
static void aborts(void *p) {
    sigset_t set;
    (void)p;
    set_owner();
    sigemptyset(&set);
    sigaddset(&set, SIGABRT);
    if (block) sigprocmask(SIG_BLOCK, &set, 0);
    abort();
}
static void returns(int sig) { (void)sig; if (!is_owner()) _exit(41); }
static void mine(int sig) { (void)sig; _exit(is_owner() ? 40 : 41); }
static void forks(int sig) {
    int st = 0;
    pid_t pid = fork();
    (void)sig;
    if (pid && (pid < 0 || waitpid(pid, &st, 0) != pid || !WIFSIGNALED(st) || WTERMSIG(st) != SIGABRT)) _exit(42);
}

#ifdef HOST
static void (*host_entry)(void *); /* set before the thread starts, the next one starts when it is done */
static void *host_thread(void *p) { host_entry(p); return 0; }
#endif
static int start(void (*entry)(void *)) {
#ifdef HOST
    pthread_t t;
    host_entry = entry;
    return pthread_create(&t, 0, host_thread, 0) != 0;
#else
    static unsigned tid[THREADS];
    static int n;
    unsigned long *tcb = calloc(1, 64);
    char *stack = malloc(262144);
    if (!tcb || !stack) return 1;
    tcb[0] = (unsigned long)tcb;
    tcb[1] = (unsigned long)stack + 16384;
    return __builtin_cx_thread_start((void *)((unsigned long)(stack + 262144) & ~63UL), tcb, &tid[n++], entry, 0) <= 0;
#endif
}

/* The parent of a program whose second thread calls abort() sees the end by SIGABRT, not an exit status, whatever the
   program does with that signal. */
static int aborted(void) {
    static const char *const way[] = {"default", "returning handler", "ignored", "blocked", "own handler", "forking handler"};
    int wrong = 0;
    for (int i = 0; i < WAYS * TIMES; i++) {
        int st = 0, w = i % WAYS;
        pid_t pid = fork();
        if (!pid) {
            struct sigaction act;
            close(2); /* the child's stderr stays out of the test's output */
            NO_CORE(); /* the program that takes a core dump needs more time than the test */
            memset(&act, 0, sizeof act);
            act.sa_handler = w == 1 ? returns : w == 2 ? SIG_IGN : w == 4 ? mine : w == 5 ? forks : SIG_DFL;
            block = w == 3;
            if (sigaction(SIGABRT, &act, 0) || start(aborts)) _exit(3);
            for (;;) usleep(1000);
        }
        if (pid < 0 || waitpid(pid, &st, 0) != pid) return WAYS * TIMES;
        if (w == 4 ? !WIFEXITED(st) || WEXITSTATUS(st) != 40 : !WIFSIGNALED(st) || WTERMSIG(st) != SIGABRT) {
            printf("abort, %s: status %x\n", way[w], st);
            wrong++;
        }
    }
    return wrong;
}

int main(void) {
    struct sigaction act;
    if (sizeof text != 58 || sizeof header != 72 || strcmp(text + 28, "return kill(getpid(), sig); }") ||
        strcmp(header + 35, "return kill(getpid(), __cxrt_sig); }")) { puts("C1_RAISE FAIL string"); return 1; }
    int aborts_wrong = aborted();
    memset(&act, 0, sizeof act);
    act.sa_handler = handler;
    if (sigaction(SIGUSR1, &act, 0)) return 2;
    for (int i = 0; i < THREADS; i++) {
        if (start(raises)) { puts("C1_RAISE FAIL start"); return 1; }
        for (int k = 0; k < 20000 && __atomic_load_n(&done, __ATOMIC_ACQUIRE) <= i; k++) usleep(500);
        if (__atomic_load_n(&done, __ATOMIC_ACQUIRE) <= i) { puts("C1_RAISE FAIL a thread does not end"); return 1; }
    }
    raises(0);
    if (raise(1000) != -1 || errno != EINVAL) late++;
    if (aborts_wrong || elsewhere || early || late || done != THREADS + 1 || hits != 2 * ROUNDS * (THREADS + 1)) {
        printf("C1_RAISE FAIL hits=%d elsewhere=%d early=%d late=%d abort=%d of %d\n", hits, elsewhere, early, late,
               aborts_wrong, WAYS * TIMES);
        return 1;
    }
    puts("C1_RAISE PASS");
    return 0;
}
