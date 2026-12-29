/* Macros of the program have the names of parameters and locals in the text of the C99 functions of <math.h> and <string.h>. */
#if (defined __APPLE__ || defined _WIN32) && !defined __cx__ /* their headers are not under test here */
#include <math.h>
#include <stdio.h>
#include <string.h>
#endif
#define x unknown name
#define y (7)
#define z -
#define n 2
#define s 1
#define d *
#define q 5
#define quo +
#define rest (
#include <math.h>
#include <stdio.h>
#include <string.h>

static int near(double got, double want) { return fabs(got - want) < 1e-6; }

int main(void) {
    int bits, bitsf;
    printf("%d %d %d %d\n", near(log2(8), 3), near(exp2(3), 8), near(expm1(1), 1.718281828), near(log1p(1), 0.693147181));
    printf("%d %d %d\n", near(asinh(1), 0.881373587), near(acosh(2), 1.316957897), near(atanh(0.5), 0.549306144));
    printf("%ld %g %g\n", lround(2.5), rint(2.5), fma(2, 3, 4));
    printf("%g ", remquo(7, 2, &bits));
    printf("%d %g\n", bits & 7, remainder(7, 2));
    printf("%d %d\n", nextafter(1, 2) > 1, nextafterf(1, 0) < 1);
    printf("%d %d %d %d\n", near(log2f(8), 3), near(exp2f(3), 8), near(expm1f(1), 1.718281828), near(log1pf(1), 0.693147181));
    printf("%d %d %d %d\n", near(asinhf(1), 0.881373587), near(acoshf(2), 1.316957897), near(atanhf(0.5f), 0.549306144), near(cbrtf(27), 3));
    printf("%ld %g %g\n", lroundf(2.5f), rintf(2.5f), fmaf(2, 3, 4));
    printf("%g ", remquof(7, 2, &bitsf));
    printf("%d %g\n", bitsf & 7, remainderf(7, 2));
    char text[8];
    printf("%lu %s %d\n", (unsigned long)strxfrm(text, "abc", sizeof text), text, strcoll("a", "b") < 0);
    printf("%d\n", y + n + s + q);
    return 0;
}
