#include <stdio.h>

typedef float FF(double);
typedef double FD(double);
struct H { FF *hf; FD *hd; };

static float half_f(double x) { return (float)(x * 0.5); }
static double half_d(double x) { return x * 0.5; }
static int half_i(double x) { return (int)(x * 2.0); }
static int dbl_i(double x) { return (int)(x * 3.0); }

static float f4_val(struct H h, int x) { return h.hf(x); }
static float f4_ptr(struct H *p, int x) { return p->hf(x); }
static double f4_dbl(struct H h, int x) { return h.hd(x); }

int main(void) {
    struct H h = { half_f, half_d };
    float (*lf)(double) = half_f;
    double (*ld)(double) = half_d;
    int k1 = 1, k0 = 0;
    printf("%.9g %.9g %.9g | %.9g %.9g %.9g %.9g %d %d\n",
           (double)f4_val(h, 3), (double)f4_ptr(&h, 5), f4_dbl(h, 7),
           (double)(k1 ? lf : half_f)(13), (double)(k0 ? lf : half_f)(13),
           (k1 ? ld : half_d)(9), (k0 ? ld : half_d)(9),
           (k1 ? half_i : dbl_i)(4), (k0 ? half_i : dbl_i)(4));
    return 0;
}
