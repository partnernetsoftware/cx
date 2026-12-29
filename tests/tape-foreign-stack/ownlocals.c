/* Large locals of a thread that cx did not make. Two threads take turns while the locals of both are alive, so the
 * result does not depend on timing: each form is right when no thread sees a byte of the other one. */
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
void *CreateThread(void *, unsigned long long, unsigned (*)(void *), void *, unsigned, unsigned *);
void Sleep(unsigned);
#define NAP() Sleep(1)
#else
#include <signal.h>
#include <sys/mman.h>
#include <unistd.h>
#define NAP() usleep(200)
#endif

enum { STACK = 4 << 20 };
static volatile int turn, done, ticks;

static void pass(int me) {
    turn = !me;
    while (turn != me && !done && ticks < 60000) { NAP(); ticks++; }
}

static int wrong(const char *p, int n, int v) {
    int bad = 0;
    for (int i = 0; i < n; i++) bad |= p[i] != (char)v;
    return bad;
}

static int fixed(int me) {
    char x[5000];
    memset(x, me + 1, sizeof x);
    pass(me);
    return wrong(x, sizeof x, me + 1);
}

/* the first write goes to the lowest address of an array of many pages */
static int pages64k(int me) {
    char x[65536];
    x[0] = (char)(me + 3);
    pass(me);
    int bad = x[0] != me + 3;
    memset(x, me + 1, sizeof x);
    pass(me);
    return bad | wrong(x, sizeof x, me + 1);
}

static int pages512k(int me) {
    char x[524288];
    x[0] = (char)(me + 3);
    pass(me);
    int bad = x[0] != me + 3;
    memset(x, me + 1, sizeof x);
    pass(me);
    return bad | wrong(x, sizeof x, me + 1);
}

static int variable(int me, int n) {
    int bad = 0;
    for (int i = 0; i < 40; i++) {
        char x[n + i];
        x[0] = (char)(me + 5);
        memset(x + 1, me + 1, (size_t)(n + i - 1));
        if (i % 8 == 0) pass(me);
        bad |= x[0] != me + 5 || wrong(x + 1, n + i - 1, me + 1);
    }
    return bad;
}

/* writes 40 KiB of stack below its caller */
static int below(int n) {
    volatile char pad[1000];
    for (int i = 0; i < 1000; i++) pad[i] = (char)n;
    return n ? below(n - 1) + pad[n] : pad[0];
}

/* arrays in two scopes with a large fixed one, text and a number between them, and a jump out of the inner scope. The
 * calls after the text use the stack down to where the arrays would be if sp were above them. */
static int nested(int me, int n) {
    char keep[4500], text[64];
    int bad = 0, round = 0;
    memset(keep, me + 7, sizeof keep);
again:
    {
        char a[n];
        memset(a, me + 1, (size_t)n);
        for (int i = 0; i < 3; i++) {
            char b[n * 2 + i];
            memset(b, me + 11, (size_t)(n * 2 + i));
            snprintf(text, sizeof text, "%d:%.3f:%s", me, me + 0.125, "end");
            bad |= strcmp(text, me ? "1:1.125:end" : "0:0.125:end") != 0;
            bad |= below(40) != 820;
            pass(me);
            bad |= wrong(b, n * 2 + i, me + 11) | wrong(a, n, me + 1);
            if (i == 1 && round++ < 2) goto again;
        }
    }
    snprintf(text, sizeof text, "%d:%.3f:%s", me, me + 0.125, "end");
    return bad | (strcmp(text, me ? "1:1.125:end" : "0:0.125:end") != 0) | wrong(keep, sizeof keep, me + 7);
}

static int deep(int me, int n) {
    char x[4200];
    memset(x, me + 2 * n, sizeof x);
    int bad = 0;
    if (n) bad = deep(me, n - 1);
    else pass(me);
    return bad | wrong(x, sizeof x, me + 2 * n);
}

static int aligned(int me, int n) {
    _Alignas(4096) char x[8192];
    _Alignas(64) char y[4100];
    char z[n];
    memset(x, me + 1, sizeof x);
    memset(y, me + 3, sizeof y);
    memset(z, me + 5, (size_t)n);
    pass(me);
    return ((unsigned long long)(void *)x % 4096 != 0) | ((unsigned long long)(void *)y % 64 != 0) |
           wrong(x, sizeof x, me + 1) | wrong(y, sizeof y, me + 3) | wrong(z, n, me + 5);
}

static void leave(jmp_buf at, int n) {
    char x[n];
    memset(x, 99, (size_t)n);
    if (x[n - 1] == 99) longjmp(at, 1);
}

static int jumps(int me, int n) {
    jmp_buf at;
    char x[n];
    volatile int k = 0;
    memset(x, me + 1, (size_t)n);
    if (setjmp(at) && k == 200) {
        pass(me);
        return wrong(x, n, me + 1);
    }
    k++;
    leave(at, n);
    return 1;
}

struct big { char x[6000]; };
static struct big make(int v) {
    struct big b;
    memset(b.x, v, sizeof b.x);
    return b;
}
static int value(struct big b, int me) {
    pass(me);
    return wrong(b.x, sizeof b.x, me + 1);
}
static int record(int me) {
    struct big b = make(me + 1);
    return value(b, me) | wrong(b.x, sizeof b.x, me + 1);
}

#ifndef _WIN32
static volatile int handled;
static void on_signal(int s) {
    char x[5000];
    char y[s * 0 + 6000];
    memset(x, 55, sizeof x);
    memset(y, 66, 6000);
    handled = 1 + (wrong(x, sizeof x, 55) | wrong(y, 6000, 66));
}
static int signals(int me) {
    static char space[2][131072];
    char x[5000];
    stack_t st;
    struct sigaction sa;
    memset(&st, 0, sizeof st);
    st.ss_sp = space[me];
    st.ss_size = sizeof space[me];
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = on_signal;
    sa.sa_flags = SA_ONSTACK;
    memset(x, me + 1, sizeof x);
    if (me) return 0; /* raise needs a thread that the library knows */
    if (sigaltstack(&st, 0) || sigaction(SIGUSR1, &sa, 0)) return 1;
    raise(SIGUSR1);
    return handled != 1 || wrong(x, sizeof x, me + 1);
}
#else
static int signals(int me) { return me & 0; }
#endif

static int run(int me) {
    int bad = 0;
    bad |= fixed(me) << 0;
    bad |= pages64k(me) << 1;
    bad |= pages512k(me) << 2;
    bad |= variable(me, 6000) << 3;
    bad |= nested(me, 3000) << 4;
    bad |= deep(me, 40) << 5;
    bad |= aligned(me, 5000) << 6;
    bad |= jumps(me, 7000) << 7;
    bad |= record(me) << 8;
    bad |= signals(me) << 9;
    return bad;
}

static int bad[2];

#ifdef _WIN32
static unsigned work(void *a) {
#else
static void *work(void *a) {
#endif
    (void)a;
    while (turn != 1) NAP();
    bad[1] = run(1);
    done = 1;
    return 0;
}

#ifdef _WIN32
static int start(void) {
    unsigned id;
    return !CreateThread(0, 0, work, 0, 0, &id);
}
#elif defined(__APPLE__)
#include <dlfcn.h>
static int start(void) {
    static void *thread;
    int (*create)(void *, void *, void *(*)(void *), void *) =
        (int (*)(void *, void *, void *(*)(void *), void *))dlsym((void *)-2, "pthread_create");
    /* the default stack of such a thread has 512 KiB; pthread_attr_t has 64 bytes */
    static long long attr[16];
    int (*init)(void *) = (int (*)(void *))dlsym((void *)-2, "pthread_attr_init");
    int (*size)(void *, unsigned long) = (int (*)(void *, unsigned long))dlsym((void *)-2, "pthread_attr_setstacksize");
    return !create || !init || !size || init(attr) || size(attr, STACK) || create(&thread, attr, work, 0);
}
#else
/* long make(long flags, void *stack, void *(*fn)(void *), void *arg): the clone system call; the child calls FN and ends */
static const unsigned make_code[] = {
#ifdef __aarch64__
    0xaa0203ea, 0xaa0303eb, 0xd2800002, 0xd2800003, 0xd2800004, 0xd2801b88, 0xd4000001, 0xb4000040, 0xd65f03c0,
    0xaa0b03e0, 0xd63f0140, 0xd2800000, 0xd2800ba8, 0xd4000001
#else
    /* push r12, r13; r12 = fn, r13 = arg; edx = r10 = r8 = 0; eax = 56; syscall; parent: pop, ret; child: r12(r13), exit */
    0x55415441, 0x49d48949, 0xd231cd89, 0x45d23145, 0x38b8c031, 0x0f000000, 0xc0854805, 0x894c0f75, 0xd4ff41ef,
    0x3cb8ff31, 0x0f000000, 0x415d4105, 0x90c3 << 8 | 0x5c
#endif
};
static int start(void) {
    char *code = mmap(0, 4096, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    char *stack = mmap(0, STACK, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (code == MAP_FAILED || stack == MAP_FAILED) return 1;
    memcpy(code, make_code, sizeof make_code);
    __builtin___clear_cache(code, code + sizeof make_code);
    long (*make)(long, void *, void *(*)(void *), void *) = (long (*)(long, void *, void *(*)(void *), void *))code;
    /* CLONE_VM, _FS, _FILES, _SIGHAND, _THREAD, _SYSVSEM; without CLONE_SETTLS it has the thread register of main */
    return make(0x50f00, stack + STACK, work, 0) < 0;
}
#endif

int main(void) {
    if (start()) { puts("no thread"); return 2; }
    bad[0] = run(0);
    turn = 1;
    while (!done && ticks < 60000) { NAP(); ticks++; }
    printf("main=%d thread=%d done=%d\n", bad[0], bad[1], done);
    return bad[0] || bad[1] || !done;
}
