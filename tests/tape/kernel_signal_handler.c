/* A signal handler that the program gives the kernel by system call: the kernel passes the signal where the platform
 * does.  Each case runs in a child whose exit status is what the handler was given. */
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/wait.h>
#ifndef __UNISA__
long syscall(long, ...);
#define __syscall6(n, a, b, c, d, e, g) syscall(n, a, b, c, d, e, g)
#endif
#ifdef __x86_64__
#define ACTION 13
#define FLAGS 0x04000000ul /* SA_RESTORER; no handler here returns */
#else
#define ACTION 134
#define FLAGS 0ul
#endif
enum { NAMED = ACTION };
struct action { void *handler; unsigned long flags; void *restorer; unsigned long mask; };
struct table { int before; void (*call)(int); };

static void one(int sig) { _exit(sig); }
static void three(int sig, siginfo_t *info, void *context) { _exit(info && context && info->si_signo == sig ? sig + 1 : 99); }
static const struct table filed = {5, one};

static long number_later(long number, int sig, struct action *a) {
    return __syscall6(number, sig, (long)a, 0, 8, 0, 0);
}

static int child(int form) {
    struct action a = {0};
    void (*local)(int) = one;
    a.flags = FLAGS;
    a.handler = form == 3 ? (void *)filed.call : form == 4 ? (void *)local : (void *)one;
    if (form == 5) { a.handler = (void *)three; a.flags |= 4; /* SA_SIGINFO */ }
    long rc = form == 0 ? __syscall6(ACTION, SIGUSR1, (long)&a, 0, 8, 0, 0)
            : form == 1 ? __syscall6(NAMED, SIGUSR1, (long)&a, 0, 8, 0, 0)
            : form == 2 ? number_later(ACTION, SIGUSR1, &a)
            : __syscall6(ACTION + 0, SIGUSR1, (long)&a, 0, 8, 0, 0);
    if (rc) return 98;
    kill(getpid(), SIGUSR1);
    return 97;
}

static int order(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

int main(void) {
    for (int form = 0; form < 6; form++) {
        int status = 0, pid = fork();
        if (!pid) _exit(child(form));
        waitpid(pid, &status, 0);
        printf("form %d: %d\n", form, status);
    }
    /* the same values still serve calls of the program and of the library */
    int v[4] = {4, 2, 3, 1};
    qsort(v, 4, sizeof *v, order);
    int (*compare)(const void *, const void *) = order;
    printf("%d%d%d%d %d\n", v[0], v[1], v[2], v[3], compare(v, v + 1));
    return 0;
}
