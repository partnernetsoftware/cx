/* CX extension, not C99: 7.13.1.1p4 allows setjmp only in the forms of pC_setjmp_standard_forms.c. */
/* Operands wait for setjmp. The second return needs the values of the first. */
#include <stdio.h>
#include <setjmp.h>
static jmp_buf jb;
static int calls;
static int id(int x) { return x; }
static void back(int a, int b, int c, int v) { if (a + b + c == 60) longjmp(jb, v); }
static int assigned(void) {
    static int n;
    int v = 0;
    v = setjmp(jb);
    if (n++ < 1) longjmp(jb, 4);
    return v;
}
int main(void) {
    printf("%d\n", assigned());
    int r = id(1) + id(2) * (id(3) + id(4) * (id(5) + (id(6) == setjmp(jb))));
    if (calls++ < 1) back(id(10), id(20), id(30), 6);
    printf("%d\n", r);
    return 0;
}
