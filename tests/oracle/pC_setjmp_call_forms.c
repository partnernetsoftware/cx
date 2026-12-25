/* CX extension, not C99: 7.13.1.1p4 allows setjmp only in the forms of pC_setjmp_standard_forms.c. */
/* A call of setjmp in any parentheses and behind any number of stars is a call of setjmp: with and without operands
 * that wait, in loops, and next to a variable array. Everything but the plain conditions extends C99 7.13.1.1p4. */
#include <setjmp.h>
#include <stdio.h>
#include <string.h>
/* The result goes to an object with a name first: setjmp in a store to an element, a member or through a pointer is refused
 * (tools/check-setjmp-forms.cx). */
#define STORE(x, v) do { int r_ = (v); x = r_; } while (0)

static jmp_buf j, row[3];
static volatile int n;

static void dirty(int depth) {
    volatile char b[700];
    memset((char *)b, depth, sizeof b);
    if (depth > 1) dirty(depth - 1);
}
static void again(void) {
    if (n < 2) { n++; dirty(9); longjmp(j, 5 + n); }
    printf("n=%d\n", n);
    n = 0;
}
static int id(int x) { return x; }

static void plain(void) {
    int r;
    r = setjmp(j); if (n == 2) printf("r=%d ", r); again();
    r = (setjmp)(j); if (n == 2) printf("r=%d ", r); again();
    r = (*setjmp)(j); if (n == 2) printf("r=%d ", r); again();
    r = (**setjmp)(j); if (n == 2) printf("r=%d ", r); again();
    r = (*(setjmp))(j); if (n == 2) printf("r=%d ", r); again();
}

static void waiting(void) {
    int a[2] = {0, 0};
    STORE(a[id(1)], (setjmp)(j)); printf("%d ", a[1]); again();
    STORE(a[id(1)], (*setjmp)(j)); printf("%d ", a[1]); again();
    STORE(a[id(1)], 100 - id(3) * (**setjmp)(j)); printf("%d ", a[1]); again();
    STORE(a[id(1)], 100 - id(3) * (*(setjmp))(j)); printf("%d ", a[1]); again();
}

static void loops(void) {
    volatile int i, k;
    int a[4] = {0, 0, 0, 0};
    for (i = 0; i < 4; i++) {
        n = 0;
        STORE(a[id(i)], id(1000) * i + id(7) * setjmp(j));
        if (n < 3) { n++; dirty(9); longjmp(j, n + i); }
    }
    printf("%d %d %d %d\n", a[0], a[1], a[2], a[3]);
    for (i = 0; i < 3; i++)
        for (k = 0; k < 3; k++) {
            n = 0;
            do {
                STORE(a[id(k)], id(50) - id(i) * setjmp(row[k]));
                if (n < 2) { n++; dirty(5); longjmp(row[k], n + k); }
            } while (0);
            printf("%d ", a[k]);
        }
    n = 0;
    puts("");
}

static int bad(const unsigned char *p, int size) {
    int count = 0;
    for (int i = 0; i < size; i++) count += p[i] != (unsigned char)(i * 7 + 1);
    return count;
}
/* the array is declared before setjmp and lives through every longjmp: its bytes stay */
static void variable_array(int size) {
    unsigned char p[size];
    for (int i = 0; i < size; i++) p[i] = (unsigned char)(i * 7 + 1);
    if (setjmp(j)) printf("back %d ", bad(p, size));
    again();
    int r = id(5) + id(100) * setjmp(j);
    printf("%d %d ", r, bad(p, size));
    again();
}

int main(void) {
    plain();
    waiting();
    loops();
    variable_array(10000);
    return 0;
}
