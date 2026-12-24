/* Bit-fields read straight from compound literals; several literals, so that they live at different addresses. */
#include <stdio.h>

struct B { unsigned a : 2; int b : 7; int c; };
struct U { union { long long m : 40; int k; }; };
struct D { unsigned a : 8, b : 8; int c; };
struct W { unsigned a : 32; int b; };
struct F { unsigned a : 3; };
struct H { long b; unsigned a : 3; };
struct N { struct B b; int z; };
static struct B id(struct B x) { return x; }

int main(void) {
    int v = 1;
    printf("%d %d %d\n", (struct B){1, -2, 3}.a, (struct B){1, -2, 3}.b, (struct B){1, -2, 3}.c);
    printf("%d %d %d\n", (struct B){v, -v, v}.a, (struct B){v, -v, v}.b, (struct B){v, -v, v}.c);
    printf("%d %d\n", (&(struct B){v, -v, v})->a, (&(struct B){1, -5, 3})->b);
    printf("%d %d\n", id((struct B){v, v + 4, v}).b, id((struct B){2, 3, 4}).a);
    printf("%ld %d\n", (long)(struct U){.m = 77}.m, (struct N){{1, 2, 3}, 4}.b.b);
    printf("%d %d %u %d\n", (struct D){1, 2, 3}.a, (struct D){1, 2, 3}.b, (unsigned)(struct W){1, 2}.a, (struct H){3, 1}.a);
    printf("%d\n", (struct F){3}.a);
    printf("%d\n", (struct F){v}.a);
    struct B *p = &(struct B){3, -9, 1};
    printf("%d %d %d\n", p->a, p->b, p->c);
    struct F *q = &(struct F){6};
    q->a--;
    printf("%d\n", q->a);
    return 0;
}
