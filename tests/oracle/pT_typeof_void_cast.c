/* A cast to __typeof__ of a call without a value is a cast to void: a statement, the left operand of a comma, both arms
 * of a conditional and the ends of a for take it (C99 6.5.4p2). */
#include <stdio.h>
static int calls;
static void f(void) { calls++; }
static int next(int n) { calls += n; return n; }
static void drop(int n) { return (__typeof__(f()))next(n); }
int main(void) {
    int a = 1, i, *p = &a;
    double d = 2.5;
    struct pair { int x, y; } s = {3, 4};
    (__typeof__(f()))1;
    (__typeof__(f()))next(10);
    ((__typeof__(f()))(a = 7));
    (const __typeof__(f()))d;
    (__typeof__(f()) volatile)*p;
    (__typeof__(f()))"text";
    (__typeof__(f()))s;
    (__typeof__(f()))f();
    (__typeof__(f()))(void)next(100);
    (void)(__typeof__(f()))next(1000);
    (__typeof__((__typeof__(f()))a))a;
    a = ((__typeof__(f()))next(1), a + 1);
    printf("%d %d\n", calls, a);
    a ? (__typeof__(f()))next(2) : (__typeof__(f()))next(4);
    a ? (__typeof__(f()))next(2) : f();
    if (a) (__typeof__(f()))next(3); else (__typeof__(f()))next(5);
    for ((__typeof__(f()))(i = 0); i < 3; (__typeof__(f()))i++) calls += i;
    drop(20);
    printf("%d %d %d\n", calls, i, *(int *)(__typeof__(f()) *)p);
    return 0;
}
