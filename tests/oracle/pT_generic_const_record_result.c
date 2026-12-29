#include <stdio.h>
/* A function whose result points to a record that a typedef makes const or volatile: the pointee keeps the
 * qualifier of the typedef, as when const is written out. */
struct S { int a; };
typedef struct S R;
typedef const struct S CR;
typedef const R CCR;
typedef volatile struct S VR;
typedef const struct { int b; } CA;
typedef const union U { int c; } CU;
static CR one = {1};
static VR two = {2};
CR *declared(int);
CCR *twice(int);
R const *behind(int);
VR *changing(int);
CR **deep(int);
CR value(int);
CA *untagged(int);
CU *joined(int);
static CR *defined(int x) { return x ? &one : 0; }
static VR *busy(void) { return &two; }
#define F(x) _Generic((x), const struct S *(*)(int): 1, struct S *(*)(int): 2, volatile struct S *(*)(int): 3, default: 4)
#define P(x) _Generic((x), const struct S *: 1, struct S *: 2, volatile struct S *: 3, default: 4)
int main(void) {
    extern CR *inner(int);
    printf("%d %d %d %d %d\n", F(declared), F(twice), F(behind), F(changing), F(inner));
    printf("%d %d %d\n", F(defined), F(&defined), F(deep));
    printf("%d %d %d\n", P(defined(1)), P(busy()), P(declared(1)));
    printf("%d\n", _Generic(deep, const struct S **(*)(int): 1, struct S **(*)(int): 2, default: 3));
    printf("%d\n", _Generic(untagged(1), CA *: 1, default: 2));
    printf("%d\n", _Generic(joined, const union U *(*)(int): 1, union U *(*)(int): 2, default: 3));
    printf("%d %d %d\n", defined(1)->a, busy()->a, value(3).a);
    return 0;
}
CR *declared(int x) { return defined(x); }
CR value(int x) { CR r = {x}; return r; }
