#include <stdio.h>
#include <math.h>
#include <setjmp.h>

#define F1(p, n) static int p##_##n(int x) { return x + n; }
#define F8(p) F1(p,0) F1(p,1) F1(p,2) F1(p,3) F1(p,4) F1(p,5) F1(p,6) F1(p,7)
#define F64(p) F8(p##_0) F8(p##_1) F8(p##_2) F8(p##_3) F8(p##_4) F8(p##_5) F8(p##_6) F8(p##_7)

F64(a) F64(b) F64(c) F64(d) F64(e) F64(f) F64(g) F64(h)

static jmp_buf env;
static void do_jump(int v) { longjmp(env, v); }

int main(void) {
    int s = a_0_0(1) + h_7_7(2);
    double r = sqrt(9.0);
    int j = setjmp(env);
    if (j == 0) do_jump(42);
    printf("ok %d %.1f %d\n", s, r, j);
    return 0;
}
