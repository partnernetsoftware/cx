/* longjmp as a value: called through a local, a member, a parameter and from a function below. */
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
typedef void leave_fn(jmp_buf, int);
static jmp_buf outer;
static struct { int n; void (*leave)(jmp_buf, int); } table = {1, longjmp};
static void below(leave_fn *f, int depth, int v) {
    volatile char room[64];
    room[depth & 63] = (char)v;
    if (depth) below(f, depth - 1, v);
    else f(outer, v);
    printf("not reached %d\n", room[0]);
}
int64_t main(void) {
    void (*g)(jmp_buf, int) = longjmp;
    jmp_buf here;
    int r = setjmp(here);
    if (!r) g(here, 7);
    printf("%d\n", r);
    r = setjmp(outer);
    if (!r) table.leave(outer, 0);
    printf("%d\n", r);
    r = setjmp(outer);
    if (!r) below(longjmp, 5, 9);
    printf("%d\n", r);
    r = setjmp(outer);
    if (!r) below(&longjmp, 0, -3);
    printf("%d %d\n", r, g == longjmp);
    return _Generic(longjmp, void (*)(jmp_buf, int): 0, default: 2);
}
