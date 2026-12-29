/* A jump back into a function whose later calls passed a row of arguments: what the call of setjmp left on the stack is
 * gone by then, and the frame of the function has to be found all the same, also through functions that call themselves
 * and through a pointer. */
#include <setjmp.h>
#include <stdio.h>

static jmp_buf out;
static int seen;

static long down(int n, long a, long b, long c, long d);
static long (*volatile through)(int, long, long, long, long) = down;

static long down(int n, long a, long b, long c, long d) {
    long keep = a * 3 + b, more = c - d;
    if (n == 0) { seen++; longjmp(out, (int)(a & 7) + 1); }
    keep += n & 1 ? down(n - 1, b, c, d, a) : through(n - 1, d, a, b, c);
    return keep + more;
}

static long once(int n, long a, long b, long c) {
    volatile long first = a ^ b, second = c + n;
    volatile int tries = 0;
    long third[3] = {a, b, c};
    int got = setjmp(out);
    if (got && ++tries > 2) return first + second * got + third[0] - third[1] + third[2];
    if (got) down(n + got % 3, a + got, b, c, third[got % 3]);
    return down(n, a, b, c, first) + second;
}

static long nested(int n, long x) {
    long a = x * 5, r = once(n, x, x + 1, x + 2);
    if (n > 0) r += nested(n - 1, x + 1) * 3 - a;
    return r + a;
}

int main(void) {
    for (int n = 0; n < 9; n++) printf("%ld ", nested(n, n * 11 + 2));
    printf("%d\n", seen);
    return 0;
}
