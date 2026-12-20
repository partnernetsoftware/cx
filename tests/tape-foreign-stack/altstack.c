/* Tape code on a stack Tape does not own: a signal handler on a sigaltstack in .bss, installed with raw
 * system calls (probe b02).  The stack limit applies only to Tape's own stacks, so the handler runs.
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
static volatile int got, on_alt;
static char alt[16384];
static void h(int s, void *info, void *uc) {
    char here;
    (void)info; (void)uc;
    got = s;
    on_alt = &here >= alt && &here < alt + sizeof alt;
}
int main(void) {
    struct { void *sp; int flags; unsigned long size; } ss = {alt, 0, sizeof alt};
    long r0 = __syscall6(NR_SIGALTSTACK, (long)&ss, 0, 0, 0, 0);
    struct ksa sa = {h, 0x04000000 | 4 | 0x08000000, (void *)restorer, 0};
    long r = __syscall6(NR_SIGACTION, 10, (long)&sa, 0, 8, 0);
    long pid = __syscall6(NR_GETPID, 0, 0, 0, 0, 0);
    __syscall6(NR_KILL, pid, 10, 0, 0, 0);
    printf("altstack=%ld sigaction=%ld got=%d on_alt=%d\n", r0, r, got, on_alt);
    return got != 10 || !on_alt;
}
