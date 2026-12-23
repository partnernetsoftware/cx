/* errno belongs to the thread (plans/threads-design.md, C1a). One worker at a time, started with the
   private W2a entry; word 2 of its control block is its errno. */
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

long __builtin_cx_thread_start(void *stack_top, void *tcb, unsigned *clear_tid,
                               void (*entry)(void *), void *arg);

static int failed;
static int *at_start, start_value;
static unsigned long tcb[4];
static char *stack;
enum { STACK = 262144 };

__attribute__((constructor)) static void before_main(void) {
    at_start = &errno;
    close(-1);
    start_value = errno;
    errno = 0;
}

static void check(int ok, const char *what) {
    if (ok) return;
    failed++;
    printf("FAIL %s errno=%d\n", what, errno);
}

static void run(void (*entry)(void *), void *arg) {
    unsigned tid = 0;
    tcb[0] = (unsigned long)tcb;
    tcb[1] = (unsigned long)stack + 16384;
    tcb[2] = 0x7777777777777777ul;
    tcb[3] = 0;
    if (__builtin_cx_thread_start(stack + STACK, tcb, &tid, entry, arg) <= 0) {
        check(0, "start");
        return;
    }
    while (__atomic_load_n(&tid, __ATOMIC_ACQUIRE)) {}
}

struct Seen { int first, value, same; int *where; };

static void failing_close(void *arg) {
    struct Seen *s = arg;
    s->first = errno;
    s->where = &errno;
    close(-1);
    s->value = errno;
}
static void quiet(void *arg) {
    struct Seen *s = arg;
    s->first = errno;
    s->value = 1;
}
static void update(void *arg) {
    struct Seen *s = arg;
    int *p = &errno;
    s->where = p;
    errno = 7;
    errno += 3;
    errno++;
    s->first = *p;
    *p = -5;
    s->value = errno;
    s->same = sizeof errno == sizeof(int);
}
static void failing_open(void *arg) {
    struct Seen *s = arg;
    s->first = open("/nonexistent/c1a", O_RDONLY);
    s->value = errno;
}
static void failing_strtol(void *arg) {
    struct Seen *s = arg;
    s->first = strtol("99999999999999999999", 0, 10) > 0;
    s->value = errno;
}
static void failing_fopen(void *arg) {
    struct Seen *s = arg;
    s->first = fopen("/nonexistent/c1a", "r") == 0;
    s->value = errno;
}
static void keeping_perror(void *arg) {
    struct Seen *s = arg;
    int keep = dup(2), null = open("/dev/null", O_WRONLY);
    dup2(null, 2);
    errno = ENOENT;
    perror("c1a");
    s->value = errno;
    dup2(keep, 2);
    close(keep);
    close(null);
}
static void failing_stdout(void *arg) {
    struct Seen *s = arg;
    int keep = dup(1), full = open("/dev/full", O_WRONLY);
    fflush(stdout);
    dup2(full, 1);
    s->first = printf("x") < 0 || fflush(stdout) != 0;
    s->value = errno;
    dup2(keep, 1);
    close(keep);
    close(full);
}

static int in_handler, *handler_where;
static void on_signal(int sig) {
    int saved = errno;
    handler_where = &errno;
    close(-1);
    in_handler = errno == EBADF && sig == SIGUSR1;
    errno = saved;
}

int main(void) {
    struct Seen s;
    int *mine = &errno;
    check(at_start == mine && start_value == EBADF, "constructor");
    stack = mmap(0, STACK, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (stack == MAP_FAILED) return 2;

    errno = 77;
    memset(&s, 0, sizeof s);
    run(failing_close, &s);
    check(errno == 77, "worker changed main");
    check(s.first == 0, "worker did not start at 0");
    check(s.value == EBADF, "worker value");
    check(s.where != mine && s.where == (int *)&tcb[2], "worker address");
    check(mine == &errno, "main address moved");

    open("/nonexistent/c1a", O_RDONLY);
    memset(&s, 0, sizeof s);
    run(quiet, &s);
    check(errno == ENOENT && s.first == 0 && s.value == 1, "main changed worker");

    errno = 78;
    memset(&s, 0, sizeof s);
    run(update, &s);
    check(s.first == 11 && s.value == -5 && s.same, "update");
    static const struct { void (*entry)(void *); int want; const char *name; } writers[] = {
        {failing_open, ENOENT, "open"}, {failing_strtol, 0, "strtol"}, {failing_fopen, ENOENT, "fopen"},
        {keeping_perror, ENOENT, "perror"}, {failing_stdout, ENOSPC, "stdout"},
    };
    for (unsigned i = 0; i < sizeof writers / sizeof writers[0]; i++) {
        /* what the same call leaves in this thread */
        errno = 0;
        writers[i].entry(&s);
        int same = s.value;
        errno = 78;
        memset(&s, 0, sizeof s);
        run(writers[i].entry, &s);
        if (s.value != same) { failed++; printf("FAIL %s here=%d worker=%d\n", writers[i].name, same, s.value); }
        if (writers[i].want && s.value != writers[i].want) { failed++; printf("FAIL %s got=%d\n", writers[i].name, s.value); }
        check(errno == 78, writers[i].name);
    }

    static char alternate[65536];
    stack_t ss;
    memset(&ss, 0, sizeof ss);
    ss.ss_sp = alternate;
    ss.ss_size = sizeof alternate;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_signal;
    sa.sa_flags = SA_ONSTACK;
    check(sigaltstack(&ss, 0) == 0 && sigaction(SIGUSR1, &sa, 0) == 0, "signal set-up");
    errno = 79;
    raise(SIGUSR1);
    check(in_handler && handler_where == mine && errno == 79, "signal handler");
    printf("C1A_LINUX_ERRNO %s\n", failed ? "FAIL" : "PASS");
    return failed != 0;
}
