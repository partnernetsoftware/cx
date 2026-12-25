/* spec: C99-7.12
 * The float functions declared by the program, without <math.h>. */
int printf(const char *, ...);
float sinf(float), cosf(float), tanf(float), expf(float), logf(float), floorf(float), ceilf(float), sqrtf(float), fabsf(float);
float roundf(float), truncf(float), powf(float, float), fmaxf(float, float), fminf(float, float), fmodf(float, float);
float hypotf(float, float), atan2f(float x, float y);

static float (*const table[])(float) = {roundf, fabsf};
static float (*start)(float, float) = hypotf;

int main(void) {
    float (*one[])(float) = {sinf, cosf, tanf, expf, logf, floorf, ceilf, sqrtf, fabsf, roundf, truncf};
    float (*two[])(float, float) = {powf, fmaxf, fminf, fmodf, hypotf, atan2f};
    float x = -2.5f;
    for (int i = 0; i < 11; i++) printf("%.5g ", (double)one[i](1.75f));
    for (int i = 0; i < 6; i++) printf("%.5g ", (double)two[i](2.5f, 1.5f));
    printf("\n%g %g %g %.5g\n", (double)floorf(x), (double)fabsf(x), (double)fmaxf(x, 1), (double)_Generic(x, float: sinf, default: 0)(x));
    printf("%g %g %g\n", (double)table[0](x), (double)table[1](x), (double)start(3, 4));
    return 0;
}
