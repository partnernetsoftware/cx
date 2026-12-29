/* Two coroutines, one thread. The first one ends while a large local of the second is alive, then main uses a large local.
 * On Linux the switch is the one of ctxswitch.c, and in the second round the stacks are parts of a large local of main;
 * macOS has swapcontext and Windows has fibers. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { STACK = 100000 };
static int bad[2], cur;
static void co(void);

#if defined(_WIN32)
void *ConvertThreadToFiber(void *);
void *CreateFiber(unsigned long long, void (*)(void *), void *);
void SwitchToFiber(void *);
static void *main_fiber, *fiber[2];
static void fiber_main(void *a) { (void)a; co(); }
static void set(int i, char *stack) {
    (void)stack;
    if (!main_fiber) main_fiber = ConvertThreadToFiber(0);
    fiber[i] = CreateFiber(STACK, fiber_main, 0);
}
static void enter(int i) { SwitchToFiber(fiber[i]); }
static void leave(int i) { (void)i; SwitchToFiber(main_fiber); }
#elif defined(__APPLE__)
#include <dlfcn.h>
/* ucontext_t: the stack at 8, its size at 16, the link at 32; the registers behind it */
static _Alignas(16) long long main_at[512], co_at[2][512];
static int (*swap)(void *, void *);
static void set(int i, char *stack) {
    int (*get)(void *) = (int (*)(void *))dlsym((void *)-2, "getcontext");
    void (*make)(void *, void (*)(void), int, ...) = (void (*)(void *, void (*)(void), int, ...))dlsym((void *)-2, "makecontext");
    swap = (int (*)(void *, void *))dlsym((void *)-2, "swapcontext");
    if (!get || !make || !swap || get(co_at[i])) { puts("no contexts"); exit(2); }
    co_at[i][1] = (long long)stack;
    co_at[i][2] = STACK;
    co_at[i][4] = (long long)main_at;
    make(co_at[i], co, 0);
}
static void enter(int i) { swap(main_at, co_at[i]); }
static void leave(int i) { swap(co_at[i], main_at); }
#else
#if defined(__aarch64__)
__attribute__((section(".text"))) static const unsigned int sw_code[] = {
    0xa9b653f3u, 0xa9015bf5u, 0xa90263f7u, 0xa9036bf9u, 0xa90473fbu, 0xa9057bfdu, 0x6d0627e8u, 0x6d072feau,
    0x6d0837ecu, 0x6d093feeu, 0x910003e2u, 0xf9000002u, 0x9100003fu, 0x6d493feeu, 0x6d4837ecu, 0x6d472feau,
    0x6d4627e8u, 0xa9457bfdu, 0xa94473fbu, 0xa9436bf9u, 0xa94263f7u, 0xa9415bf5u, 0xa8ca53f3u, 0xd65f03c0u};
enum { FRAME_WORDS = 20, RET_WORD = 11 };
#else
__attribute__((section(".text"))) static const unsigned char sw_code[] = {
    0x55, 0x53, 0x41, 0x54, 0x41, 0x55, 0x41, 0x56, 0x41, 0x57, 0x48, 0x89, 0x27, 0x48, 0x89, 0xf4,
    0x41, 0x5f, 0x41, 0x5e, 0x41, 0x5d, 0x41, 0x5c, 0x5b, 0x5d, 0xc3};
enum { FRAME_WORDS = 8, RET_WORD = 6 };
#endif
typedef void (*Sw)(void **, void *);
static void *main_sp, *co_sp[2];
static void set(int i, char *stack) {
    unsigned long *sp = (unsigned long *)(((unsigned long)stack + STACK) & ~15UL) - FRAME_WORDS;
    memset(sp, 0, FRAME_WORDS * sizeof *sp);
    sp[RET_WORD] = (unsigned long)co;
    co_sp[i] = sp;
}
static void enter(int i) { ((Sw)(void *)sw_code)(&main_sp, co_sp[i]); }
static void leave(int i) { ((Sw)(void *)sw_code)(&co_sp[i], main_sp); }
#endif

static void body(int me) {
    char x[5000];
    memset(x, me + 1, sizeof x);
    leave(me);
    for (int i = 0; i < 5000; i++) bad[me] += x[i] != me + 1;
}

static void co(void) {
    int me = cur;
    body(me);
    for (;;) leave(me);
}

static int over(void) {
    char y[12000];
    memset(y, 9, sizeof y);
    return y[3];
}

static void round_of(char *a, char *b) {
    set(0, a);
    set(1, b);
    for (cur = 0; cur < 2; cur++) enter(cur);
    enter(0);
    over();
    enter(1);
    printf("bad=%d,%d\n", bad[0], bad[1]);
}

int main(void) {
    char part[2][STACK];
    round_of(malloc(STACK), malloc(STACK));
    round_of(part[0], part[1]);
    return bad[0] || bad[1];
}
