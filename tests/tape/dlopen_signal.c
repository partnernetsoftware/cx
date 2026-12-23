/* Regression test: Tape dlopen/dlsym + signal/sigaction on Linux x86_64 and ARM64. */
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <dlfcn.h>

static volatile int n, code, tot;
static void h(int s) { n += s; }
static void hi(int s, siginfo_t *i, void *u) { code = i->si_signo * 10 + (u != 0); n += s; }
static int cmp(const void *a, const void *b) { tot++; return *(const int *)a - *(const int *)b; }

int main(void) {
    void *l = dlopen("libc.so.6", 2);
    if (!l) { fprintf(stderr, "FAIL dlopen\n"); return 1; }
    void (*qs)(void *, size_t, size_t, int (*)(const void *, const void *)) =
        (void (*)(void *, size_t, size_t, int (*)(const void *, const void *)))dlsym(l, "qsort");
    int a[6] = {5, 2, 9, 1, 7, 3};
    signal(SIGUSR1, h);
    for (int i = 0; i < 10; i++) raise(SIGUSR1);
    struct sigaction s, o;
    memset(&s, 0, sizeof s);
    s.sa_sigaction = hi;
    s.sa_flags = SA_SIGINFO;
    sigaction(SIGUSR2, &s, 0);
    raise(SIGUSR2);
    sigaction(SIGUSR2, 0, &o);
    qs(a, 6, sizeof a[0], cmp);
    int (*rs)(int) = (int (*)(int))dlsym(l, "raise");
    rs(SIGUSR1);
    signal(SIGUSR1, SIG_IGN);
    raise(SIGUSR1);
    if (n != 11 * SIGUSR1 + SIGUSR2 || code != SIGUSR2 * 10 + 1 || o.sa_sigaction != hi || tot <= 0 || a[0] != 1 || a[5] != 9) {
        fprintf(stderr, "FAIL n=%d code=%d same=%d tot=%d a0=%d a5=%d\n", n, code, o.sa_sigaction == hi, tot, a[0], a[5]);
        return 1;
    }
    puts("TAPE_DLOPEN_SIGNAL PASS cases=2");
    return 0;
}
