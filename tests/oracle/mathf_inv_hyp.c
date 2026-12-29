#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static void print_f(const char *tag, float v) {
    if (v != v) { printf("%s=NaN\n", tag); return; }
    if (v > 1e38f) { printf("%s=+Inf\n", tag); return; }
    if (v < -1e38f) { printf("%s=-Inf\n", tag); return; }
    printf("%s=%.4f\n", tag, (double)v);
}

int main(void) {
    float (*f1[6])(float) = { acosf, asinf, atanf, sinhf, coshf, tanhf };
    float (*f2)(float, float) = atan2f;
    float xs[5] = { 0.0f, -0.0f, 0.5f, -0.5f, 1.0f };
    for (int i = 0; i < 5; i++) {
        float x = xs[i];
        print_f("acosf", acosf(x));
        print_f("asinf", asinf(x));
        print_f("atanf", atanf(x));
        print_f("sinhf", sinhf(x));
        print_f("coshf", coshf(x));
        print_f("tanhf", tanhf(x));
        if (fabs(f1[0](x) - acosf(x)) > 1e-6f) return 1;
        if (fabs(f1[1](x) - asinf(x)) > 1e-6f) return 2;
        if (fabs(f1[2](x) - atanf(x)) > 1e-6f) return 3;
        if (fabs(f1[3](x) - sinhf(x)) > 1e-6f) return 4;
        if (fabs(f1[4](x) - coshf(x)) > 1e-6f) return 5;
        if (fabs(f1[5](x) - tanhf(x)) > 1e-6f) return 6;
    }
    print_f("atan2f_pp", atan2f(1.0f, 1.0f));
    print_f("atan2f_np", atan2f(-1.0f, 1.0f));
    print_f("atan2f_fp", f2(1.0f, -1.0f));

    uint32_t nan_u = 0x7fc00000u, inf_u = 0x7f800000u;
    float qnan = 0.0f, pinf = 0.0f;
    memcpy(&qnan, &nan_u, 4);
    memcpy(&pinf, &inf_u, 4);
    print_f("acosf_nan", acosf(2.0f));
    print_f("asinf_nan", asinf(qnan));
    print_f("tanhf_inf", tanhf(pinf));
    print_f("coshf_inf", coshf(pinf));
    float ninf = -pinf, nzero = -0.0f;
    print_f("atan2f_nz_n1", atan2f(nzero, -1.0f));
    print_f("atan2f_nz_nz", atan2f(nzero, nzero));
    print_f("atan2f_pi_pi", atan2f(pinf, pinf));
    print_f("atan2f_ni_ni", atan2f(ninf, ninf));
    print_f("atan2f_pi_ni", atan2f(pinf, ninf));
    print_f("atan2f_ni_pi", atan2f(ninf, pinf));

    volatile int vi0 = 0, vi1 = 1;
    volatile unsigned long vu1 = 1UL;
    print_f("acosf_i1", acosf(vi1));
    print_f("asinf_i0", asinf(vi0));
    print_f("atanf_u1", atanf(vu1));
    print_f("atan2f_i", atan2f(vi1, vu1));
    print_f("sinhf_i0", sinhf(vi0));
    print_f("coshf_i0", coshf(vi0));
    print_f("tanhf_i0", tanhf(vi0));
    return 0;
}
