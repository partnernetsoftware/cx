/* An integer constant converts to float in one rounding, in an initializer as
 * at run time (C99 6.3.1.4p2): not through double. */
#ifdef __clang__
#pragma clang diagnostic ignored "-Wimplicit-const-int-float-conversion"
#endif
#include <stdio.h>

static float f_signed = 1152921573326323713;
static float f_negative = -1152921573326323713;
static float f_unsigned = 9223371761976868863u;
static float f_array[2] = { 1, 1152921573326323713 };
static struct { char c; float f; } member = { 1, 1152921573326323713 };
static struct { float f[2]; } inner = {{ 1, 1152921573326323713 }};
static double d_mixed = 1152921573326323713 * 1.0f;
static float f_exact = 16777216;
static float f_even = 16777217;

int main(void) {
    static float local = 1152921573326323713;
    static struct { float f; } record = { 1152921573326323713 };
    volatile long long v = 1152921573326323713;
    float r = v;
    printf("%.17g %.17g %.17g\n", f_signed, f_negative, f_unsigned);
    printf("%.17g %.17g %.17g %.17g\n", f_array[1], member.f, inner.f[1], d_mixed);
    printf("%.17g %.17g %.17g %.17g %.17g\n", f_exact, f_even, local, record.f, r);
    printf("%d\n", f_signed == r);
    return 0;
}
