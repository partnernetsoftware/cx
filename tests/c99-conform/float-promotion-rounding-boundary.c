// covers: C99-6.3.1.5 C99-6.3.1.8 C99-6.5.2.2
#include <stdarg.h>
#include <stdio.h>

static int delta(int ignored, ...) {
    va_list ap;
    va_start(ap, ignored);
    double a = va_arg(ap, double);
    double b = va_arg(ap, double);
    va_end(ap);
    return (int)(b - a);
}

int main(void) {
    volatile float f = 16777216.0f;
    float narrow = f + 1.0f;
    double wide = f + 1.0;
    float roundtrip = (float)wide;
    printf("%d %d %d %d\n", narrow == f, wide > f, roundtrip == f, delta(0, f, wide));
    return 0;
}
