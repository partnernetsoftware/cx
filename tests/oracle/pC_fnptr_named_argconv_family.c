#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

/* Family P0-D + P: named function-pointer variable/parameter argument
 * conversions (int/char -> double/float, double/float -> int/long) and
 * prototype-first direct calls (float/double -> int/long) on x86_64 & arm64. */

typedef float (*PF)(double);
typedef double (*PD)(double);
typedef float (*PG)(float);
typedef double (*P2)(int, double, float);
typedef long (*PL)(long);
typedef double (*PDI)(int);
typedef int FnI(int);
typedef int FnSC(signed char);
typedef int FnB(_Bool);
typedef int FnMix(int, _Bool, signed char);

static float half(double x) { return (float)(x * 0.5); }
static double dbl(double x) { return x * 2.0; }
static float fl(float x) { return x + 1.0f; }
static double mix3(int a, double b, float c) { return a + b * 10.0 + c * 100.0; }
static long lg(long x) { return x * 2; }
static double di(int x) { return x + 0.5; }
static int id_i(int x) { return x; }
static int id_sc(signed char x) { return (int)x; }
static int id_mix(int a, _Bool b, signed char c) { return a * 100 + (b ? 10 : 0) + (int)c; }
static uint64_t id_u64(uint64_t x) { return x; }
static int yes_bool(_Bool b) { return b ? 1 : 0; }
static _Bool gt3_uc(unsigned char a) { return a > 3; }
static _Bool call_bool_cb(_Bool (*cb)(unsigned char), unsigned char x) { return cb(x); }
static int f2i_cb(float a) { return (int)a; }
static int call_fntype_param(int cb(float), float x) { return cb(x); }
static int b10(_Bool b, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9) {
    return (b ? 1 : 0) + a1 + a2 + a3 + a4 + a5 + a6 + a7 + a8 + a9;
}
static int b15(_Bool b, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9,
               int a10, int a11, int a12, int a13, int a14) {
    return (b ? 1 : 0) + a1 + a2 + a3 + a4 + a5 + a6 + a7 + a8 + a9 + a10 + a11 + a12 + a13 + a14;
}

static PD g_pd = dbl;
static int (*g_inline_i)(int) = id_i;
static double (*g_inline_d)(double) = dbl;

static double call_param_pf(PF p, int x) { return (double)p(x); }
static double call_param_pdi(PDI p, double x) { return p(x); }

/* Family P: prototype-first functions defined after main(). */
double pf_ld(double);
float pf_lf(float);

struct H { PDI f; uint64_t (*u)(uint64_t); int (*b)(_Bool); };

int main(void) {
    PD p_loc = dbl;
    PF p_pf = half;
    PG p_pg = fl;
    P2 p_m = mix3;
    PL p_pl = lg;
    PDI p_pdi = di;
    static PF p_stat = half;
    signed char sc = 3;
    long neg = -3;
    double d = 100.25;
    float f = 3.75f;
    int i = 7;

    printf("named: %g %g %g %g %g %ld %g %g %g %g\n",
           p_loc(13), (double)p_pf(13), (double)p_pg(3),
           p_m(1, 2, 3), p_loc(sc), p_pl(2.9), p_pdi(2.9),
           g_pd(13), (double)p_stat(13), p_loc(neg));
    printf("param: %g %g inline: %d %g\n",
           call_param_pf(half, 13), call_param_pdi(di, 2.9),
           g_inline_i(d), g_inline_d(13));
    {
        struct H h = { di, id_u64, yes_bool };
        struct H *hp = &h;
        PDI arr[2] = { di, di };
        int k = 1;
        uint64_t (*pu)(uint64_t) = id_u64;
        int (*pb)(_Bool) = yes_bool;
        printf("expr: %g %g %g %g u64=%llu,%llu b=%d,%d,%d,%d\n",
               h.f(2.9), hp->f(2.9), arr[1](2.9), (k ? di : di)(2.9),
               (unsigned long long)h.u(100.25),
               (unsigned long long)pu(100.25),
               h.b(0.5), h.b(256), pb(0.5), pb(256));
    }
    {
        FnI *gi = id_i;
        FnSC *gsc = id_sc;
        FnB *gb = yes_bool;
        FnMix *gmix = id_mix;
        printf("fntd: %d %d %d %d %d b10=%d b15=%d r35=%d,%d,%d\n",
               gi(-77), gsc(-5), gb(0.5), gb(256), gmix(-7, 256, -3),
               b10(2, 0, 0, 0, 0, 0, 0, 0, 0, 0),
               b15(2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
               call_fntype_param(f2i_cb, 6.5f),
               (int)call_bool_cb(gt3_uc, 7),
               (int)call_bool_cb(gt3_uc, 1));
    }
    printf("proto_fp: i2d=%g i2f=%g d2f=%g\n",
           pf_ld(i), (double)pf_lf(i), (double)pf_lf(d));
    return 0;
}

double pf_ld(double x) { return x; }
float pf_lf(float x) { return x; }
