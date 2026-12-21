/* Tape code on a raw clone thread's stack from malloc (probe b01): the thread starts in machine code
 * placed with section(".text"), which calls a Tape function by the platform convention.
 * tools/check-tape-foreign-stack.cx. */
#include <stdio.h>
#include <stdlib.h>
long __syscall6(long n, long a, long b, long c, long d, long e);
/* long thr(flags, stack, fn, arg): clone; the child calls fn(arg) and exits */
#if defined(__aarch64__)
enum { NR_YIELD = 124 };
__attribute__((section(".text"))) static const unsigned int thr_code[] = {
    0xaa0203e9u, 0xaa0303eau, 0xd2800002u, 0xd2800003u, 0xd2800004u, 0xd2801b88u, 0xd4000001u, 0xb50000c0u,
    0xaa0a03e0u, 0xd63f0120u, 0xd2800000u, 0xd2800ba8u, 0xd4000001u, 0xd65f03c0u};
#else
enum { NR_YIELD = 24 };
__attribute__((section(".text"))) static const unsigned char thr_code[] = {
    0x49, 0x89, 0xd0, 0x49, 0x89, 0xc9, 0xb8, 0x38, 0, 0, 0, 0x31, 0xd2, 0x45, 0x31, 0xd2, 0x0f, 0x05,
    0x48, 0x85, 0xc0, 0x75, 0x11,
    0x31, 0xed, 0x4c, 0x89, 0xcf, 0x41, 0xff, 0xd0, 0xb8, 0x3c, 0, 0, 0, 0x31, 0xff, 0x0f, 0x05, 0xc3};
#endif
static volatile int done;
static volatile long seen;
static void worker(void *arg) {
    char buf[64];
    snprintf(buf, sizeof buf, "%ld", (long)arg);
    seen = atol(buf);
    done = 1;
}
int main(void) {
    long (*thr)(long, void *, void (*)(void *), void *) = (long (*)(long, void *, void (*)(void *), void *))(void *)thr_code;
    char *stk = malloc(1 << 16);
    long tid = thr(0x50f00, stk + (1 << 16), worker, (void *)42);
    if (tid <= 0) { printf("clone failed %ld\n", tid); return 1; }
    for (int i = 0; i < 1000000 && !done; i++) __syscall6(NR_YIELD, 0, 0, 0, 0, 0);
    printf("tid>0 done=%d seen=%ld\n", done, seen);
    return !done;
}
