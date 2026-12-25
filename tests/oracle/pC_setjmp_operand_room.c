/* CX extension, not C99: 7.13.1.1p4 allows setjmp only in the forms of pC_setjmp_standard_forms.c. */
/* A statement with a little less than the 1 MiB that the default back ends can keep for setjmp: it compiles and runs.
 * tools/check-setjmp-forms.cx refuses the next larger one. The x86_64 back end counts the bytes that may be a push,
 * so constants full of 0x50 fill the room; arm64 counts its pushes, also those that are taken back. It is the estimate that
 * is near 1 MiB; pC_setjmp_waiting_operands.c has many words that really wait. */
#include <setjmp.h>
#include <stdio.h>

static jmp_buf j;
#if defined __aarch64__ && defined __GNUC__ /* the reference (cx has no __GNUC__ there): GCC needs minutes for these */
#define T0
#define REPEAT T4
#elif defined __aarch64__
#define T0 + (x - (x - (x - (x - (x - x)))))
#define REPEAT T4 T3 T3 T3
#else
#define T0 + 0x5050505050505050 - 0x5050505050505050
#define REPEAT T3 T3 T3 T3 T3 T3
#endif
#define T1 T0 T0 T0 T0 T0 T0 T0 T0 T0 T0
#define T2 T1 T1 T1 T1 T1 T1 T1 T1 T1 T1
#define T3 T2 T2 T2 T2 T2 T2 T2 T2 T2 T2
#define T4 T3 T3 T3 T3 T3 T3 T3 T3 T3 T3

int main(void) {
    volatile long x = 3;
    volatile int n = 0;
    long r = x REPEAT + setjmp(j);
    if (n < 2) { n++; longjmp(j, 4 + n); }
    printf("%ld %d\n", r, n);
    return 0;
}
