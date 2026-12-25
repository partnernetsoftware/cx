/* GNU C, not ISO C: gcc -pedantic-errors refuses both forms, gcc accepts them, and so does --via-tape.
 * - an integer added to a function or to a pointer to a function, not evaluated: the type stays
 * - a conditional expression with a pointer to a function and a void * that is no null pointer constant: void * */
#include <stdio.h>

typedef int (*FP)(int);
static int inc(int x) { return x + 1; }
static FP one = inc;
static FP const fixed = inc;
static void *any = &one;
static const void *read_only = &one;

#define KIND(p) _Generic((p), FP: 1, void *: 2, const void *: 3, default: 0)

int main(void) {
    printf("%d %d %d %d\n", KIND(inc + 1), KIND(1 + inc), KIND(one + 1), KIND(one - 1));
    printf("%d %d\n", (int)sizeof(inc + 1), (int)sizeof(1 + one));
    {
        struct { __typeof__(inc + 1) z, *y; } s = {inc, 0};
        s.y = &s.z;
        printf("%d %d\n", *s.y == inc, (*s.y)(4));
    }
    printf("%d %d %d %d\n", KIND(one ? one : any), KIND(one ? any : one), KIND(one ? inc : any), KIND(one ? any : inc));
    printf("%d %d %d %d\n", KIND(one ? &inc : any), KIND(one ? any : *inc), KIND(one ? fixed : any), KIND(one ? read_only : one));
    printf("%d %d %d\n", KIND(one ? any : inc + 1), KIND(one ? inc + 1 : any), (int)sizeof(one ? any : inc + 1));
    printf("%d %d\n", (one ? one : any) == (void *)inc, (one ? any : inc) == (void *)&one);
    return 0;
}
