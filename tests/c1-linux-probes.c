/* A frame or a variable-size array larger than the guard page of a stack must end the process, and must not write to
 * the memory below the guard (plans/threads-design.md, D7). Each function writes only the lowest bytes of its object.
 * Arguments survive the walk over the pages, also of a variadic function.
 * Tape has such objects in the arena of the thread: all cases finish, and nothing is below the guard. */
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>
long __builtin_cx_thread_start(void *, void *, unsigned *, void (*)(void *), void *);
enum { BELOW = 1 << 20, GUARD = 65536, STACK = 65536, CASES = 8 };
#ifdef __CX_LINUX_TAPE__
enum { STOPS = 0 };
#else
enum { STOPS = CASES - 2 };
#endif
static unsigned long tcb[4];
static unsigned tid;
static volatile int count = 1, large = 150000, sink;

static void frame_70000(void *p) { volatile char a[70000]; (void)p; a[0] = 1; sink = a[0]; }
static void frame_150000(void *p) { volatile char a[150000]; (void)p; a[0] = 1; sink = a[0]; }
static void frame_struct(void *p) { struct { long head; char body[90000]; } volatile s; (void)p; s.head = 1; sink = (int)s.head; }
static void frame_aligned(void *p) { volatile char a[100000] __attribute__((aligned(64))); (void)p; a[0] = 1; sink = a[0]; }
static void vla(void *p) { volatile char a[large]; (void)p; a[0] = 1; sink = a[0]; }
static void vla_rows(void *p) { volatile int a[count * 300][100]; (void)p; a[0][0] = 1; sink = a[0][0]; }
static double many(int a, long b, char c, short d, unsigned e, int f, int g, long h, double x, float y, double z, double x3, double x4, double x5, double x6, double x7, double x8) {
    volatile char low[20000];
    volatile char vla[count * 9000];
    low[0] = 1; vla[0] = 2;
    return a + 2.0 * b + 3 * c + 4 * d + 5.0 * e + 6 * f + 7 * g + 8.0 * h + 9 * x + 10 * y + 11 * z + 12 * x3 + 13 * x4 + 14 * x5 + 15 * x6 + 16 * x7 + 17 * x8 + low[0] + vla[0];
}
static double sum(int n, ...) {
    volatile char low[20000];
    va_list ap;
    double t = 0;
    low[0] = 1;
    va_start(ap, n);
    for (int i = 0; i < n; i++) t = t * 2 + va_arg(ap, int) + va_arg(ap, double);
    va_end(ap);
    return t + low[0];
}
struct big { long a, b, c; };
static struct big record(long a, long b) { volatile char low[9000]; low[0] = 1; struct big r = {a, b, low[0]}; return r; }
static void args(void *p) {
    struct big r = record(41, 42);
    double m = many(1, 2, 3, 4, 5, 6, 7, 8, 1.5, 2.5f, 3.5, 4.5, 5.5, 6.5, 7.5, 8.5, 9.5), s = sum(6, 1, 0.5, 2, 1.5, 3, 2.5, 4, 3.5, 5, 4.5, 6, 5.5);
    if (p || m != 910.5 || s != 209.5 || r.a != 41 || r.b != 42 || r.c != 1) _exit(4);
}
/* two pages at a time stay on the stack: this one must finish */
static int deep(int n) { volatile char a[5000]; a[0] = (char)n; return n ? deep(n - 1) + a[0] : 0; }
static void fits(void *p) { (void)p; sink = deep(4); }

int main(void) {
    static void (*const work[CASES])(void *) = {frame_70000, frame_150000, frame_struct, frame_aligned, vla, vla_rows, fits, args};
    static const char *const name[CASES] = {"frame-70000", "frame-150000", "frame-struct", "frame-aligned", "vla", "vla-rows", "fits", "args"};
    int bad = 0;
    for (int i = 0; i < CASES; i++) {
        char *at = mmap(0, BELOW + GUARD + STACK, 3, 0x21, -1, 0); /* shared, anonymous */
        if ((long)at == -1 || mprotect(at + BELOW, GUARD, 0)) return 2;
        fflush(stdout);
        pid_t pid = fork();
        if (!pid) {
            close(2); /* the child's stderr stays out of the probe's output */
            tcb[0] = (unsigned long)tcb;
            tcb[1] = (unsigned long)(at + BELOW + GUARD) + 16384;
            if (__builtin_cx_thread_start(at + BELOW + GUARD + STACK, tcb, &tid, work[i], 0) <= 0) _exit(3);
            while (__atomic_load_n(&tid, __ATOMIC_ACQUIRE)) usleep(100);
            _exit(0);
        }
        int st = 0, wrote = 0;
        if (waitpid(pid, &st, 0) != pid) return 2;
        for (int k = 0; k < BELOW; k++) wrote += at[k] != 0;
        int stopped = WIFSIGNALED(st) && WTERMSIG(st) == SIGSEGV;
        if (wrote || stopped != (i < STOPS) || (!stopped && st)) { printf("%s status=%x wrote=%d\n", name[i], (unsigned)st, wrote); bad++; }
        munmap(at, BELOW + GUARD + STACK);
    }
    printf("C1_LINUX_PROBES %s cases=%d\n", bad ? "FAIL" : "PASS", CASES - bad);
    return bad != 0;
}
