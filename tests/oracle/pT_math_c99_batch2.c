#include <math.h>
#include <stdio.h>

static void show_d(const char *tag, double v) {
    if (isnan(v)) printf("%s:nan\n", tag);
    else if (isinf(v)) printf("%s:%cinf\n", tag, signbit(v) ? '-' : '+');
    else if (v == 0.0) printf("%s:%c0\n", tag, signbit(v) ? '-' : '+');
    else printf("%s:%.12g\n", tag, v);
}

static void show_f(const char *tag, float v) {
    if (isnan(v)) printf("%s:nan\n", tag);
    else if (isinf(v)) printf("%s:%cinf\n", tag, signbit(v) ? '-' : '+');
    else if (v == 0.0f) printf("%s:%c0\n", tag, signbit(v) ? '-' : '+');
    else printf("%s:%.6g\n", tag, (double)v);
}

int main(void) {
    /* log2 / log2f */
    show_d("l2_1", log2(1.0));
    show_d("l2_1m", log2(0x1.fffffffffffffp-1));
    show_d("l2_1p", log2(0x1.0000000000001p0));
    show_d("l2_8", log2(8.0));
    show_d("l2_025", log2(0.25));
    show_d("l2_3", log2(3.0));
    show_d("l2_sub", log2(1e-310));
    show_d("l2_p0", log2(0.0));
    show_d("l2_n0", log2(-0.0));
    show_d("l2_neg", log2(-1.0));
    show_d("l2_inf", log2(INFINITY));
    show_d("l2_nan", log2(NAN));

    show_f("l2f_1", log2f(1.0f));
    show_f("l2f_1m", log2f(0x1.fffffep-1f));
    show_f("l2f_1p", log2f(0x1.000002p0f));
    show_f("l2f_16", log2f(16.0f));
    show_f("l2f_05", log2f(0.5f));
    show_f("l2f_p0", log2f(0.0f));
    show_f("l2f_neg", log2f(-2.0f));
    show_f("l2f_inf", log2f(INFINITY));
    show_f("l2f_nan", log2f(NAN));

    /* exp2 / exp2f */
    show_d("e2_0", exp2(0.0));
    show_d("e2_3", exp2(3.0));
    show_d("e2_m2", exp2(-2.0));
    show_d("e2_half", exp2(0.5));
    show_d("e2_sub", exp2(-1030.0));
    show_d("e2_ovf", exp2(2000.0));
    show_d("e2_udf", exp2(-2000.0));
    show_d("e2_pinf", exp2(INFINITY));
    show_d("e2_ninf", exp2(-INFINITY));
    show_d("e2_nan", exp2(NAN));

    show_f("e2f_0", exp2f(0.0f));
    show_f("e2f_4", exp2f(4.0f));
    show_f("e2f_m3", exp2f(-3.0f));
    show_f("e2f_ovf", exp2f(200.0f));
    show_f("e2f_udf", exp2f(-200.0f));
    show_f("e2f_nan", exp2f(NAN));

    /* lround / lroundf (halfway away from zero) */
    printf("lr:%ld:%ld:%ld:%ld:%ld:%ld:%ld:%ld\n",
           lround(0.0), lround(-0.0), lround(0.5), lround(1.5),
           lround(2.5), lround(-0.5), lround(-1.5), lround(-2.5));
    printf("lrf:%ld:%ld:%ld:%ld:%ld:%ld\n",
           lroundf(0.5f), lroundf(1.5f), lroundf(2.5f),
           lroundf(-0.5f), lroundf(-1.5f), lroundf(-2.5f));

    /* rint / rintf (halfway to even, signed zero preserved) */
    show_d("ri_p0", rint(0.0));
    show_d("ri_n0", rint(-0.0));
    show_d("ri_025", rint(0.25));
    show_d("ri_m025", rint(-0.25));
    show_d("ri_05", rint(0.5));
    show_d("ri_15", rint(1.5));
    show_d("ri_25", rint(2.5));
    show_d("ri_m05", rint(-0.5));
    show_d("ri_m15", rint(-1.5));
    show_d("ri_m25", rint(-2.5));
    show_d("ri_inf", rint(-INFINITY));
    show_d("ri_nan", rint(NAN));

    show_f("rif_05", rintf(0.5f));
    show_f("rif_15", rintf(1.5f));
    show_f("rif_m025", rintf(-0.25f));
    show_f("rif_m15", rintf(-1.5f));
    show_f("rif_nan", rintf(NAN));

    return 0;
}
