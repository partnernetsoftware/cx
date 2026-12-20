/* covers: C99-7.13 */
#include <setjmp.h>
#include <stdio.h>

static jmp_buf g_jb;

static void deep_jump(jmp_buf env, int depth, int val) {
    volatile double scratch = 1.25 * (double)(depth + 1);
    int pad[8];
    pad[0] = depth;
    if (depth > 0) {
        deep_jump(env, depth - 1, val);
    }
    if (scratch < 0.0) return;
    longjmp(env, val + (pad[0] - depth));
}

int main(void) {
    volatile int step = 0;
    volatile double live_fp = 3.5;

    printf("sz_ok=%d\n", sizeof(jmp_buf) >= 64 ? 1 : 0);

    switch (setjmp(g_jb)) {
    case 0:
        printf("step=%d r=0 fp=%.1f\n", step, live_fp);
        step = 1;
        live_fp = 7.25;
        deep_jump(g_jb, 4, 42);
        return 91;
    case 42:
        printf("step=%d r=42 fp=%.2f\n", step, live_fp);
        step = 2;
        live_fp = 11.5;
        deep_jump(g_jb, 3, 0); /* C99 7.13.2.1p4: val==0 must return 1 */
        return 92;
    case 1:
        printf("step=%d r=1 fp=%.1f\n", step, live_fp);
        step = 3;
        live_fp = -2.75;
        deep_jump(g_jb, 2, -7);
        return 93;
    case -7:
        printf("step=%d r=-7 fp=%.2f\n", step, live_fp);
        break;
    default:
        return 99;
    }

    jmp_buf local_jb;
    volatile int count = 0;
    switch (setjmp(local_jb)) {
    case 0:
        printf("local count=%d lr=0\n", count);
        count = 1;
        longjmp(local_jb, 10);
        return 94;
    case 10:
        printf("local count=%d lr=10\n", count);
        count = 2;
        longjmp(local_jb, 20);
        return 95;
    case 20:
        printf("local count=%d lr=20\n", count);
        count = 3;
        longjmp(local_jb, 30);
        return 96;
    case 30:
        printf("local count=%d lr=30\n", count);
        break;
    default:
        return 98;
    }
    return 0;
}
