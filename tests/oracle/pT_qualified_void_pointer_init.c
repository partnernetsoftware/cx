/* The address of a function or of an object starts a pointer to void that is itself const, volatile or restrict. */
#include <stdio.h>
static int f(int a) { return a + 1; }
static int g = 7;
typedef void *VP;
static void *const p = f;
static void *const t[3] = {f, &g, 0};
static void *volatile v = f;
static const VP q = f;
static struct { int k; void *const p; void *const a[2]; } s = {1, f, {&g, f}};
void *const *const pp = t;
int main(void) {
    static void *const l = f;
    static void *restrict r = &g;
    int n = ((int (*)(int))p)(1) + ((int (*)(int))t[0])(2) + *(int *)t[1] + ((int (*)(int))v)(3) + ((int (*)(int))q)(4) +
            ((int (*)(int))s.p)(5) + *(int *)s.a[0] + ((int (*)(int))s.a[1])(6) + ((int (*)(int))l)(7) + *(int *)r + ((int (*)(int))pp[0])(8);
    printf("%d %d\n", n, t[2] == 0);
    return 0;
}
