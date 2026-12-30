/* Large locals on threads that the C library starts, in coroutines and in signal handlers (tools/check-tape-host-threads.cx). */
#include <dlfcn.h>
#include <errno.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

typedef unsigned long word;
static int (*t_create)(word *, const void *, void *(*)(void *), void *);
static int (*t_join)(word, void **);
static void (*t_exit)(void *);
static int (*t_key)(unsigned *, void (*)(void *));
static int (*t_set)(unsigned, const void *);
static int (*c_get)(void *);
static int (*c_swap)(void *, void *);
static void (*c_make)(void *, void (*)(void), int, ...);

static void load(void) {
    void *h = dlopen("libc.so.6", RTLD_NOW);
    t_create = (int (*)(word *, const void *, void *(*)(void *), void *))dlsym(h, "pthread_create");
    t_join = (int (*)(word, void **))dlsym(h, "pthread_join");
    t_exit = (void (*)(void *))dlsym(h, "pthread_exit");
    t_key = (int (*)(unsigned *, void (*)(void *)))dlsym(h, "pthread_key_create");
    t_set = (int (*)(unsigned, const void *))dlsym(h, "pthread_setspecific");
    c_get = (int (*)(void *))dlsym(h, "getcontext");
    c_swap = (int (*)(void *, void *))dlsym(h, "swapcontext");
    c_make = (void (*)(void *, void (*)(void), int, ...))dlsym(h, "makecontext");
}

static int go, wrong;
static void wait_all(void) { __atomic_add_fetch(&go, 1, __ATOMIC_SEQ_CST); while (__atomic_load_n(&go, __ATOMIC_ACQUIRE) < 4) {} }
static int whole(const volatile unsigned char *p, int n, int v) { for (int i = 0; i < n; i += 97) if (p[i] != (unsigned char)(v + i)) return 0; return p[n - 1] == (unsigned char)v; }
static void paint(volatile unsigned char *p, int n, int v) { for (int i = 0; i < n; i += 97) p[i] = (unsigned char)(v + i); p[n - 1] = (unsigned char)v; }

/* fixed large locals, a VLA in a loop and a return out of its scope, three frames deep */
static int deep(int id, int n) {
    volatile unsigned char big[20000];
    int bad = 0;
    paint(big, 19990, id + n);
    for (int i = 0; i < 3; i++) {
        volatile unsigned char v[700 + 97 * i + id];
        paint(v, (int)sizeof v, id * 3 + i);
        if (n) bad += deep(id, n - 1);
        if (!whole(v, (int)sizeof v, id * 3 + i)) bad++;
        if (i == 2 && n) return bad + !whole(big, 19990, id + n);
        if (i == 1) continue;
    }
    return bad + !whole(big, 19990, id + n);
}
static void *busy(void *arg) {
    wait_all();
    for (int i = 0; i < 60; i++) if (deep((int)(long)arg, 2)) __atomic_add_fetch(&wrong, 1, __ATOMIC_SEQ_CST);
    return 0;
}
static int four(void) {
    word t[4];
    for (long i = 0; i < 4; i++) if (t_create(&t[i], 0, busy, (void *)(i + 1))) return 9;
    wrong += deep(70, 2);
    for (int i = 0; i < 4; i++) t_join(t[i], 0);
    printf("four wrong=%d\n", wrong);
    return 0;
}

/* The address space in KB, whatever the size of a page is; neighbouring mappings are one line of /proc/self/maps.
 * An arena has 16 MB, so 39 threads that leave one each take 624 MB; what else grows (QEMU has 36 MB) is far below LEFT. */
enum { LEFT = 16 * 16384 };
static long mapped(void) {
    char line[256];
    long kb = -1;
    FILE *f = fopen("/proc/self/status", "r");
    while (f && fgets(line, sizeof line, f)) if (!strncmp(line, "VmSize:", 7)) kb = atol(line + 7);
    if (f && fclose(f)) return -1;
    return kb;
}
static unsigned key;
static int in_key;
static void on_end(void *p) { long left = (long)p; in_key += !deep(5, 1); if (left > 1) t_set(key, (void *)(left - 1)); }
static void *once(void *arg) { if (deep(3, 1)) wrong++; if (arg) t_exit(0); return 0; }
static void *keyed(void *arg) { t_set(key, (void *)4L); return once(arg); }
static void *late(void *arg) { t_set(key, (void *)4L); return arg; }
static int many(void *(*fn)(void *), void *arg, const char *name) {
    long first = -1, end;
    for (int i = 0; i < 60; i++) {
        word t;
        if (t_create(&t, 0, fn, arg)) return 9;
        t_join(t, 0);
        if (i == 20) first = mapped();
    }
    end = mapped();
    if (first <= 0 || end <= 0) { printf("%s: no VmSize\n", name); return 8; }
    printf("%s wrong=%d key=%d grown=%d\n", name, wrong, in_key, end - first > LEFT);
    return 0;
}

/* The first large local comes in the last of the four rounds, after the destructor of the runtime. The next thread has the
 * same thread pointer and a larger stack. */
static void on_last(void *p) { long left = (long)p; if (left > 1) t_set(key, (void *)(left - 1)); else in_key += !deep(5, 1); }
static int down(int n) { volatile char s[600]; s[0] = (char)n; return n ? down(n - 1) + (s[0] != (char)n) : 0; }
static void *below(void *arg) { if (down(400) || deep(3, 1)) wrong++; return arg; }
/* two threads with one thread pointer: FIRST on the upper part of the stack, then one that needs more than that part */
enum { SMALL = 131072, WHOLE = 1048576 };
static word attr[8]; /* one for all pairs; end_pairs gives it back */
static int (*attr_destroy)(void *);
static int pair(void *(*first)(void *), void *arg, void (*meanwhile)(word)) {
    static char *at;
    static int (*stack_of)(void *, void *, word);
    word t;
    if (!at) {
        void *h = dlopen("libc.so.6", RTLD_NOW);
        at = mmap(0, WHOLE, 3, 0x22, -1, 0);
        int (*start)(void *) = (int (*)(void *))dlsym(h, "pthread_attr_init");
        attr_destroy = (int (*)(void *))dlsym(h, "pthread_attr_destroy");
        if (start(attr)) return 9;
        stack_of = (int (*)(void *, void *, word))dlsym(h, "pthread_attr_setstack");
    }
    if (mprotect(at, WHOLE - SMALL, 0) || stack_of(attr, at + WHOLE - SMALL, SMALL) || t_create(&t, attr, first, arg)) return 9;
    if (meanwhile) meanwhile(t);
    t_join(t, 0);
    if (mprotect(at, WHOLE - SMALL, 3) || stack_of(attr, at, WHOLE) || t_create(&t, attr, below, 0)) return 9;
    t_join(t, 0);
    return 0;
}
static int end_pairs(void) { return attr_destroy(attr) ? 9 : 0; }
static int last(void) {
    for (int i = 0; i < 20; i++) if (pair(late, 0, 0)) return 9;
    printf("last wrong=%d key=%d\n", wrong, in_key);
    return end_pairs();
}

/* A signal at any place of the first large local of a thread, also between the search for its record and the lock. */
static int ready, ended_n;
static volatile sig_atomic_t hit_seen, hit_wrong;
static int (*send)(word, int);
static void hit(int sig) { (void)sig; if (deep(9, 0)) hit_wrong = 1; hit_seen = 1; }
static void *target(void *arg) {
    __atomic_store_n(&ready, 1, __ATOMIC_RELEASE);
    for (volatile long k = 0; k < (long)arg; k++) {}
    if (deep(4, 1)) wrong++;
    __atomic_store_n(&ended_n, 1, __ATOMIC_RELEASE);
    return arg;
}
static void shoot(word t) {
    while (!__atomic_load_n(&ready, __ATOMIC_ACQUIRE)) {}
    while (!__atomic_load_n(&ended_n, __ATOMIC_ACQUIRE)) send(t, SIGUSR1);
}
static int storm(int threads) {
    struct sigaction a = {0};
    long until = time(0) + 4;
    send = (int (*)(word, int))dlsym(dlopen("libc.so.6", RTLD_NOW), "pthread_kill");
    a.sa_handler = hit;
    sigaction(SIGUSR1, &a, 0);
    for (int i = 0; i < threads && time(0) < until; i++) {
        ready = ended_n = 0;
        if (pair(target, (void *)(long)(i * 7 % 300), shoot)) return 9;
    }
    printf("storm wrong=%d hit=%d\n", wrong + hit_wrong, (int)hit_seen);
    return end_pairs();
}

static char alt[65536] __attribute__((aligned(16)));
static int in_handler, on_alt;
static void handler(int sig) { char here; (void)sig; in_handler += !deep(9, 1); on_alt = &here >= alt && &here < alt + sizeof alt; }
static void *signalled(void *arg) {
    stack_t s = {0};
    struct sigaction a = {0};
    s.ss_sp = alt; s.ss_size = sizeof alt;
    a.sa_handler = handler; a.sa_flags = SA_ONSTACK;
    sigaltstack(&s, 0);
    sigaction(SIGUSR1, &a, 0);
    kill(getpid(), 0);
    int (*raise_here)(word, int) = (int (*)(word, int))dlsym(dlopen("libc.so.6", RTLD_NOW), "pthread_kill");
    word (*self)(void) = (word (*)(void))dlsym(dlopen("libc.so.6", RTLD_NOW), "pthread_self");
    raise_here(self(), SIGUSR1);
    if (deep(4, 1)) wrong++;
    raise_here(self(), SIGUSR1);
    return arg;
}

/* coroutines: a ucontext_t begins with its flags, the next context and the stack (address, flags, size) */
static word uc[3][1024] __attribute__((aligned(16)));
static char stack[2][262144] __attribute__((aligned(16)));
static int co_bad, co_done;
static void step(int k) { c_swap(uc[k], uc[2]); }
static void resume(int k) { c_swap(uc[2], uc[k]); }
static void body(int k) {
    volatile unsigned char big[20000];
    paint(big, 19990, 40 + k);
    for (int i = 0; i < 3; i++) { step(k); co_bad += !whole(big, 19990, 40 + k); }
    co_done++;
}
static void co0(void) { body(0); step(0); }
static void co1(void) { body(1); step(1); }
static void co_start(int k, void (*fn)(void)) {
    c_get(uc[k]);
    uc[k][1] = 0; uc[k][2] = (word)stack[k]; uc[k][4] = sizeof stack[k];
    c_make(uc[k], fn, 0);
}
/* the coroutine ends inside the caller */
static int caller(void) {
    volatile unsigned char mine[20000];
    paint(mine, 19990, 8);
    co_start(0, co0);
    for (int i = 0; i < 4; i++) { resume(0); co_bad += deep(6, 1); }
    return !whole(mine, 19990, 8);
}
/* the caller ends first */
static int leaves(void) {
    volatile unsigned char mine[20000];
    paint(mine, 19990, 8);
    co_start(0, co0);
    resume(0);
    return !whole(mine, 19990, 8);
}
/* the first large local of the thread is in the coroutine, which ends inside the function */
static int ends(void) {
    volatile unsigned char mine[20000];
    paint(mine, 19990, 8);
    for (int i = 0; i < 3; i++) resume(0);
    return !whole(mine, 19990, 8);
}
static void *begins(void *arg) { co_start(0, co0); resume(0); wrong += ends(); return arg; }
static void *co_thread(void *arg) { wrong += caller(); return arg; }

static jmp_buf env;
static int jumps(int n) {
    volatile unsigned char outer[n];
    volatile int count = 0;
    const volatile void *volatile at = 0;
    volatile int moved = 0;
    paint(outer, n, 21);
    setjmp(env);
    if (count < 100000) {
        volatile unsigned char inner[n + 1000];
        if (at && at != inner) moved = 1;
        at = inner;
        inner[0] = 1; inner[n + 999] = 2;
        count++;
        longjmp(env, 1);
    }
    return !whole(outer, n, 21) + 2 * moved;
}
/* a coroutine between the setjmp and a VLA of the same function; before: it was suspended earlier */
static int between(int n, int before) {
    volatile int again = 0;
    co_start(0, co0);
    if (before) resume(0);
    if (!setjmp(env)) {
        if (!before) resume(0);
        volatile unsigned char v[n];
        v[0] = 1; v[n - 1] = 2;
        again = 1;
        longjmp(env, 1);
    }
    if (before) for (int i = 0; i < 3; i++) resume(0);
    return again - 1;
}
/* the coroutine that was the newest at the setjmp has ended at the jump */
static int ended(int n) {
    volatile unsigned char mine[n];
    paint(mine, n, 3);
    co_start(0, co0);
    resume(0);
    if (!setjmp(env)) {
        for (int i = 0; i < 3; i++) resume(0);
        volatile unsigned char v[n];
        v[0] = 1; v[n - 1] = 2;
        longjmp(env, 1);
    }
    return !whole(mine, n, 3) + deep(2, 1);
}
static void thrower(int n) { volatile unsigned char big[20000]; big[0] = 1; big[19999] = 2; if (n) thrower(n - 1); longjmp(env, 1); }
static int thrown(void) {
    volatile unsigned char mine[20000];
    volatile int n = 0;
    paint(mine, 19990, 13);
    setjmp(env);
    if (n++ < 5000) thrower(3);
    return !whole(mine, 19990, 13);
}
static void *jump_thread(void *arg) { wrong += jumps(5000) + thrown(); return arg; }
/* two buffers of one setjmp */
static jmp_buf envs[2];
static int two(int n) {
    volatile int back = 0, done = 0;
    for (volatile int i = 0; i < 2; i++) {
        volatile unsigned char v[n];
        paint(v, n, 60 + i);
        if (setjmp(envs[i])) back++;
        if (!whole(v, n, 60 + i)) back += 100;
        if (i == 1 && !done) { done = 1; longjmp(envs[1], 1); }
    }
    return back != 1;
}

/* one coroutine ends, a function writes where its locals were, and the other one still has its values */
static void *switches(void *arg) {
    co_start(0, co0); co_start(1, co1);
    resume(0); resume(1);
    for (int i = 0; i < 3; i++) resume(0);
    wrong += deep(6, 1);
    for (int i = 0; i < 3; i++) resume(1);
    return arg;
}
/* longjmp in a coroutine, 5000 times over 80000 bytes: more than an arena has */
static int left_n;
static void co_jump(void) { wrong += thrown(); left_n++; step(0); }
/* the setjmp of the coroutine is older than the locals of the function that resumes it for the longjmp */
static jmp_buf co_env;
static void co_back(void) {
    volatile unsigned char big[20000];
    volatile int n = 0;
    paint(big, 19990, 31);
    setjmp(co_env);
    if (!n++) { step(1); longjmp(co_env, 1); }
    wrong += !whole(big, 19990, 31);
    left_n++;
    step(1);
}
static int inside(void) {
    volatile unsigned char mine[20000];
    paint(mine, 19990, 8);
    resume(1);
    wrong += deep(6, 1);
    return !whole(mine, 19990, 8);
}
static int cojump(void) {
    volatile unsigned char mine[20000];
    paint(mine, 19990, 8);
    for (int i = 0; i < 2; i++) { co_start(0, co_jump); resume(0); wrong += deep(6, 1); }
    co_start(1, co_back);
    resume(1);
    wrong += inside();
    return !whole(mine, 19990, 8);
}
/* longjmp out of a handler on a signal stack; the function that raises has large locals on the main stack */
static void out(int sig) { volatile unsigned char big[20000]; (void)sig; paint(big, 19990, 5); left_n += whole(big, 19990, 5); longjmp(env, 1); }
static void raiser(void) { volatile unsigned char big[20000]; paint(big, 19990, 4); raise(SIGUSR1); wrong += big[0]; }
static int sigjump(void) {
    volatile unsigned char mine[20000];
    volatile int n = 0;
    stack_t s = {0};
    struct sigaction a = {0};
    s.ss_sp = alt; s.ss_size = sizeof alt;
    a.sa_handler = out; a.sa_flags = SA_ONSTACK | SA_NODEFER;
    if (sigaltstack(&s, 0) || sigaction(SIGUSR1, &a, 0)) return 9;
    paint(mine, 19990, 13);
    setjmp(env);
    if (n++ < 2000) raiser();
    return !whole(mine, 19990, 13) + deep(2, 1);
}

static int on_thread(void *(*fn)(void *)) { word t; if (t_create(&t, 0, fn, 0)) return 9; t_join(t, 0); return 0; }

int main(int argc, char **argv) {
    const char *what = argc > 1 ? argv[1] : "";
    load();
    if (!strcmp(what, "four")) return four();
    if (!strcmp(what, "return")) return many(once, 0, what);
    if (!strcmp(what, "exit")) return many(once, (void *)1, what);
    if (!strcmp(what, "keyed") || !strcmp(what, "late")) { t_key(&key, on_end); return many(what[0] == 'k' ? keyed : late, 0, what); }
    if (!strcmp(what, "last")) { t_key(&key, on_last); return last(); }
    if (!strcmp(what, "storm")) return storm(150);
    if (!strcmp(what, "signal")) { on_thread(signalled); printf("signal wrong=%d handler=%d alt=%d\n", wrong, in_handler, on_alt); return 0; }
    if (!strcmp(what, "co")) { wrong += caller(); on_thread(co_thread); printf("co wrong=%d bad=%d done=%d\n", wrong, co_bad, co_done); return 0; }
    if (!strcmp(what, "leaves")) { printf("leaves %d\n", leaves()); return 0; }
    if (!strcmp(what, "first")) { co_start(0, co0); co_start(1, co1); resume(0); resume(1); for (int i = 0; i < 3; i++) resume(0); puts("first ended"); return 0; }
    if (!strcmp(what, "reverse")) { co_start(0, co0); co_start(1, co1); resume(0); resume(1); for (int i = 0; i < 3; i++) resume(1); for (int i = 0; i < 3; i++) resume(0);
        printf("reverse bad=%d done=%d\n", co_bad, co_done); return 0; }
    if (!strcmp(what, "jump")) { wrong += jumps(5000) + thrown() + two(900); on_thread(jump_thread); printf("jump wrong=%d\n", wrong); return 0; }
    if (!strcmp(what, "after")) { printf("after %d\n", between(3000, 0)); return 0; }
    if (!strcmp(what, "before")) { int r = between(3000, 1); printf("before %d bad=%d done=%d\n", r, co_bad, co_done); return 0; }
    if (!strcmp(what, "ended")) { int r = ended(3000); printf("ended %d bad=%d done=%d\n", r, co_bad, co_done); return 0; }
    if (!strcmp(what, "begins")) { begins(0); on_thread(begins); printf("begins bad=%d done=%d wrong=%d\n", co_bad, co_done, wrong); return 0; }
    if (!strcmp(what, "switch")) { switches(0); on_thread(switches); printf("switch bad=%d done=%d wrong=%d\n", co_bad, co_done, wrong); return 0; }
    if (!strcmp(what, "cojump")) { wrong += cojump(); printf("cojump wrong=%d left=%d\n", wrong, left_n); return 0; }
    if (!strcmp(what, "sigjump")) { wrong += sigjump(); printf("sigjump wrong=%d left=%d\n", wrong, left_n); return 0; }
    return 2;
}
