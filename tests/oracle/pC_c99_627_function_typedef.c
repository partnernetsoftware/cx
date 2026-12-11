// covers: C99-6.2.7
#include <stdio.h>

typedef int Unary(int);
Unary inc;
int inc(int n) { return n + 1; }
int dec(int n) { return n - 1; }
Unary *global_fn = inc;
struct Ops { Unary *field; };

static int invoke(Unary cb, int n) { return cb(n); }
static int invoke_ptr(Unary *cb, int n) { return cb(n); }

typedef double Scale(double);
Scale scale;

int main(void) {
    typedef int Local(int);
    Local dec;
    Local *local_fn = dec;
    struct Ops ops = {inc};
    printf("%d %d %d %d %d %d\n", inc(1), dec(2), global_fn(3),
           local_fn(4), invoke(ops.field, 5), invoke_ptr((Unary *)ops.field, 6));
    double x = scale(2.25);
    printf("%.2f\n", x);
    return ops.field(7) != 8 || x != 4.5;
}

double scale(double x) { return 2.0 * x; }
