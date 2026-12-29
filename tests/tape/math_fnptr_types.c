// covers: C11-6.5.1.1
#include <math.h>
#include <stdio.h>

#define CHECK(f, right, wrong) \
    printf("%s %d %d\n", #f, _Generic(f, right: 1, default: 0), _Generic(f, wrong: 1, default: 0))

int main(void) {
    CHECK(exp2, double (*)(double), float (*)(double));
    CHECK(rint, double (*)(double), float (*)(double));
    CHECK(lgamma, double (*)(double), float (*)(double));
    CHECK(tgamma, double (*)(double), float (*)(double));
    CHECK(nextafter, double (*)(double, double), float (*)(double, double));
    CHECK(fma, double (*)(double, double, double), float (*)(double, double, double));
    CHECK(remquo, double (*)(double, double, int *), float (*)(double, double, int *));
    CHECK(nan, double (*)(const char *), float (*)(const char *));
    CHECK(llrint, long long (*)(double), long (*)(double));
    CHECK(llround, long long (*)(double), long (*)(double));
    CHECK(lrint, long (*)(double), long long (*)(double));
    CHECK(ilogb, int (*)(double), unsigned int (*)(double));
    CHECK(scalbn, double (*)(double, int), double (*)(double, long));
    CHECK(scalbln, double (*)(double, long), double (*)(double, int));
    CHECK(modf, double (*)(double, double *), double (*)(double, float *));
    CHECK(exp2f, float (*)(float), double (*)(float));
    CHECK(rintf, float (*)(float), double (*)(float));
    CHECK(lgammaf, float (*)(float), double (*)(float));
    CHECK(tgammaf, float (*)(float), double (*)(float));
    CHECK(nextafterf, float (*)(float, float), double (*)(float, float));
    CHECK(fmaf, float (*)(float, float, float), double (*)(float, float, float));
    CHECK(remquof, float (*)(float, float, int *), double (*)(float, float, int *));
    CHECK(nanf, float (*)(const char *), double (*)(const char *));
    CHECK(llrintf, long long (*)(float), long (*)(float));
    return 0;
}
