/* CX half of the AAPCS64 cases of tools/check-linux-sysv-boundary.cx: loads the host library built from
 * tests/linux-a64-boundary-lib.c and crosses the AAPCS64 boundary in both directions, then uses the
 * system math library (a host double function, a data symbol it writes, dlclose).  One line per case
 * with the values it computed; one case per run (argv: LIBRARY CASE), so a crash names its case.  The
 * reference compiler builds the same file with -DSB_REFERENCE; its output is the oracle. */
#include <stdio.h>
#include <string.h>
#ifdef SB_REFERENCE
#include <dlfcn.h>
#else
extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
extern int dlclose(void *);
extern char *dlerror(void);
enum { RTLD_NOW = 2 };
#endif

struct D3 { double a, b, c; };
struct F4 { float a, b, c, d; };
struct S12 { int a, b, c; };
struct S16 { long a, b; };
struct B24 { long a, b, c; };

typedef double (*DD3)(struct D3);
typedef struct D3 (*D3D)(double);
typedef double (*DF4)(struct F4);
typedef struct F4 (*F4F)(float);
typedef long (*LS12)(struct S12);
typedef struct S12 (*S12I)(int);
typedef long (*LB24)(struct B24);
typedef struct B24 (*B24L)(long);
typedef double (*DSPILL)(int, int, int, int, int, int, int, int, int, double, double, double, double, double,
                         double, double, double, double, float);
typedef double (*DHST)(double, double, double, double, double, double, double, struct D3);
typedef long (*LSST)(long, long, long, long, long, long, long, struct S16);
typedef double (*DDF)(double);

static double k_d3(struct D3 s) { return s.a * 100 + s.b * 10 + s.c; }
static struct D3 k_mkd3(double a) { struct D3 r = {a, a * 2, a * 4}; return r; }
static double k_f4(struct F4 s) { return s.a * 1000 + s.b * 100 + s.c * 10 + s.d; }
static struct F4 k_mkf4(float a) { struct F4 r = {a, a + 1, a + 2, a + 3}; return r; }
static long k_s12(struct S12 s) { return s.a * 100 + s.b * 10 + s.c; }
static struct S12 k_mks12(int a) { struct S12 r = {a, a * 2, a * 3}; return r; }
static long k_b24(struct B24 s) { return s.a * 100 + s.b * 10 + s.c; }
static struct B24 k_mkb24(long a) { struct B24 r = {a, a * 2, a * 3}; return r; }
static double k_spill(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
                      double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7,
                      double d8, float f9) {
    return a0 + a1 * 2 + a2 * 3 + a3 * 4 + a4 * 5 + a5 * 6 + a6 * 7 + a7 * 8 + a8 * 9 +
           (d0 + d1 * 2 + d2 * 3 + d3 * 4 + d4 * 5 + d5 * 6 + d6 * 7 + d7 * 8 + d8 * 9) * 0.5 + f9 * 1024;
}
static double k_hfa_stack(double d0, double d1, double d2, double d3, double d4, double d5, double d6, struct D3 s) {
    return d0 + d1 + d2 + d3 + d4 + d5 + d6 + s.a * 100 + s.b * 10 + s.c;
}
static long k_s16_stack(long a0, long a1, long a2, long a3, long a4, long a5, long a6, struct S16 s) {
    return a0 + a1 + a2 + a3 + a4 + a5 + a6 + s.a * 100 + s.b;
}

static void *lib;
static void *sym(const char *name) { return dlsym(lib, name); }
static const char *want;
static int is(const char *name) { return !strcmp(want, name); }

/* argv: LIBRARY CASE */
int main(int argc, char **argv) {
    if (argc != 3) return 2;
    lib = dlopen(argv[1], RTLD_NOW);
    if (!lib) return 3;
    want = argv[2];
    struct D3 d3 = {1.5, 2.5, 3.5}, rd3;
    struct F4 f4 = {1.5f, 2.5f, 3.5f, 4.5f}, rf4;
    struct S12 s12 = {1, 2, 3}, rs12;
    struct S16 s16 = {7, 9};
    struct B24 b24 = {1, 2, 3}, rb24;
    if (is("to-host-hfa3d")) printf("%s %.17g\n", want, ((DD3)sym("h_d3"))(d3));
    else if (is("to-host-hfa3d-result")) { rd3 = ((D3D)sym("h_mkd3"))(1.5); printf("%s %g %g %g\n", want, rd3.a, rd3.b, rd3.c); }
    else if (is("to-host-hfa4f")) printf("%s %.9g\n", want, ((DF4)sym("h_f4"))(f4));
    else if (is("to-host-hfa4f-result")) { rf4 = ((F4F)sym("h_mkf4"))(1.5f); printf("%s %g %g %g %g\n", want, rf4.a, rf4.b, rf4.c, rf4.d); }
    else if (is("to-host-s12")) printf("%s %ld\n", want, ((LS12)sym("h_s12"))(s12));
    else if (is("to-host-s12-result")) { rs12 = ((S12I)sym("h_mks12"))(3); printf("%s %d %d %d\n", want, rs12.a, rs12.b, rs12.c); }
    else if (is("to-host-big")) printf("%s %ld\n", want, ((LB24)sym("h_b24"))(b24));
    else if (is("to-host-big-result")) { rb24 = ((B24L)sym("h_mkb24"))(3); printf("%s %ld %ld %ld\n", want, rb24.a, rb24.b, rb24.c); }
    else if (is("to-host-spill"))
        printf("%s %.17g\n", want, ((DSPILL)sym("h_spill"))(1, 2, 3, 4, 5, 6, 7, 8, 9, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5,
                                                            7.5, 8.5, 9.5, 0.25f));
    else if (is("to-host-hfa-stack")) printf("%s %.17g\n", want, ((DHST)sym("h_hfa_stack"))(0.5, 1, 2, 4, 8, 16, 32, d3));
    else if (is("to-host-s16-stack")) printf("%s %ld\n", want, ((LSST)sym("h_s16_stack"))(1, 2, 3, 4, 5, 6, 7, s16));
    else if (is("to-cx-hfa3d")) printf("%s %.17g\n", want, ((double (*)(DD3))sym("c_d3"))(k_d3));
    else if (is("to-cx-hfa3d-result")) printf("%s %.17g\n", want, ((double (*)(D3D))sym("c_mkd3"))(k_mkd3));
    else if (is("to-cx-hfa4f")) printf("%s %.17g\n", want, ((double (*)(DF4))sym("c_f4"))(k_f4));
    else if (is("to-cx-hfa4f-result")) printf("%s %.17g\n", want, ((double (*)(F4F))sym("c_mkf4"))(k_mkf4));
    else if (is("to-cx-s12")) printf("%s %ld\n", want, ((long (*)(LS12))sym("c_s12"))(k_s12));
    else if (is("to-cx-s12-result")) printf("%s %ld\n", want, ((long (*)(S12I))sym("c_mks12"))(k_mks12));
    else if (is("to-cx-big")) printf("%s %ld\n", want, ((long (*)(LB24))sym("c_b24"))(k_b24));
    else if (is("to-cx-big-result")) printf("%s %ld\n", want, ((long (*)(B24L))sym("c_mkb24"))(k_mkb24));
    else if (is("to-cx-spill")) printf("%s %.17g\n", want, ((double (*)(DSPILL))sym("c_spill"))(k_spill));
    else if (is("to-cx-hfa-stack")) printf("%s %.17g\n", want, ((double (*)(DHST))sym("c_hfa_stack"))(k_hfa_stack));
    else if (is("to-cx-s16-stack")) printf("%s %ld\n", want, ((long (*)(LSST))sym("c_s16_stack"))(k_s16_stack));
    else if (is("data-symbol")) {
        int *p = (int *)sym("h_data");
        printf("%s %d\n", want, p ? *p : -1);
    } else if (is("system-libm")) {
        /* a real system library: a host double function, the data symbol it writes, then dlclose */
        void *m = dlopen("libm.so.6", RTLD_NOW);
        if (!m) return 5;
        DDF lg = (DDF)dlsym(m, "lgamma");
        DDF cbrt = (DDF)dlsym(m, "cbrt");
        int *sign = (int *)dlsym(m, "signgam");
        if (!lg || !cbrt || !sign) return 6;
        double c = cbrt(-27.0);
        lg(-0.5);
        printf("%s %.17g %d %d\n", want, c, *sign, dlclose(m));
    } else if (is("missing-symbol")) {
        void *p = sym("no_such_symbol");
        printf("%s %d %d %d\n", want, p == 0, dlerror() != 0, dlclose(lib));
    } else return 4;
    return 0;
}
