/* A leaf handler has no check of its own; its checked entry must find that less than the leaf reserve is left on
 * the named alternate stack, and run where there is more.  Raw system calls: the kernel enters the handler itself.
 * tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
long __syscall6(long n, long a, long b, long c, long d, long e);
#if defined(__aarch64__)
enum { NR_SIGALTSTACK = 132, NR_SIGACTION = 134, NR_GETPID = 172, NR_KILL = 129 };
__attribute__((section(".text"))) static const unsigned int restorer[] = {0xd2801168u, 0xd4000001u};
#else
enum { NR_SIGALTSTACK = 131, NR_SIGACTION = 13, NR_GETPID = 39, NR_KILL = 62 };
__attribute__((section(".text"))) static const unsigned char restorer[] = {0xb8, 0x0f, 0, 0, 0, 0x0f, 0x05};
#endif
struct ksa { void (*h)(int, void *, void *); unsigned long flags; void *rest; unsigned long mask; };
void __builtin_cx_altstack(void *lo, void *hi);
static _Alignas(16) char alt[16384];
static char *sp;
static volatile int seen;
static void where(int sig) { char here[16]; here[0] = (char)sig; sp = here; }
static void leaf(int sig) { seen = sig; }
static void deliver(void (*handler)(int)) {
    struct ksa sa = {(void (*)(int, void *, void *))handler, 0x04000000 | 0x08000000, (void *)restorer, 0};
    __syscall6(NR_SIGACTION, 10, (long)&sa, 0, 8, 0);
    __syscall6(NR_KILL, __syscall6(NR_GETPID, 0, 0, 0, 0, 0), 10, 0, 0, 0);
}
int main(void) {
    struct { void *sp; int flags; unsigned long size; } ss = {alt, 0, sizeof alt};
    __syscall6(NR_SIGALTSTACK, (long)&ss, 0, 0, 0, 0);
    deliver(where);
    __builtin_cx_altstack(sp - 1024, alt + sizeof alt);
    deliver(leaf);
    if (seen != 10) return 1;
    puts("fits");
    fflush(stdout);
    seen = 0;
    __builtin_cx_altstack(sp - 200, alt + sizeof alt);
    deliver(leaf);
    puts("no trap");
    return 0;
}
