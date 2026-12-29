// covers: C99-6.8.5.3
/* A loop whose bound is past the end of an array may stop before the first bad index: a call need not return,
   and a call or a store through a pointer may lower the bound. */
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>

static jmp_buf out;
struct ops { int (*at)(int); };

static int same(int i) { return i; }
static int jump(int i) {
    if (i == 3) longjmp(out, 1);
    return i;
}
static int leave(int i) {
    if (i == 3) {
        puts("left");
        exit(0);
    }
    return i;
}
static void lower(int *n) { *n = 4; }

static int by_pointer(int n) {
    int cell[4], *p = &n, i, sum = 0;
    for (i = 0; i < n; i++) {
        *p = 4;
        cell[i] = i;
    }
    for (i = 0; i < 4; i++) sum += cell[i];
    return sum;
}

static int by_call(int n) {
    int cell[4], *p = &(n), i, sum = 0;
    for (i = 0; i < n; i++) {
        lower(p);
        cell[i] = 2 * i;
    }
    for (i = 0; i < 4; i++) sum += cell[i];
    return sum;
}

static int by_jump(int n, int (*f)(int), struct ops *o) {
    static int cell[4];
    int i;
    if (!setjmp(out))
        for (i = 0; i < n; i++) cell[i] = (*f)(i) + 1;
    if (!setjmp(out))
        for (i = 0; i < n; i++) cell[i] += o->at(i);
    if (!setjmp(out))
        for (i = 0; i < n; i++) cell[i] += o[0].at(i);
    return cell[0] + cell[1] + cell[2] + cell[3];
}

int main(void) {
    struct ops o = {jump};
    int cell[4], i, n = 4;
    printf("%d %d %d\n", by_pointer(10), by_call(10), by_jump(10, jump, &o));
    for (i = 0; i < n; i++) cell[i] = (int)(same(i) * 2.5);
    printf("%d %d\n", cell[1], cell[3]);
    n = 10;
    for (i = 0; i < n; i++) cell[i] = leave(i);
    return cell[0] + 1;
}
