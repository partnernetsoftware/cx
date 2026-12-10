#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long long bits(double v) {
    unsigned long long x;
    memcpy(&x, &v, sizeof x);
    return x;
}

static volatile double initialized = -1.234567895e12;

static void show(const char *s, double want) {
    char *end;
    double got = strtod(s, &end);
    printf("%016llx %016llx %ld\n", bits(want), bits(got), (long)(end - s));
}

int main(void) {
    printf("static %016llx\n", bits(initialized));
    show("0.1", 0.1);
    show("0.3", 0.3);
    show("1e23", 1e23);
    show("2.2250738585072011e-308", 2.2250738585072011e-308);
    show("2.2250738585072014e-308", 2.2250738585072014e-308);
    show("9007199254740993", 9007199254740993.0);
    show("9007199254740995", 9007199254740995.0);
    show("4.9406564584124654e-324", 4.9406564584124654e-324);
    show("2.4703282292062327e-324", 2.4703282292062327e-324);
    show("2.4703282292062328e-324", 2.4703282292062328e-324);
    show("1.7976931348623157e308", 1.7976931348623157e308);
    show("1e309", 1.0 / 0.0);
    show("-1e-999", -0.0);
    show("  +.3e+oops", 0.3);
    show(" -x", 0.0);
    show("1.", 1.);
    show(".3", .3);
    show("08.5", 08.5);
    return 0;
}
