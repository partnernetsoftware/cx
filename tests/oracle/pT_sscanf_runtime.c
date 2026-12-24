/* C99 7.19.6.2, 7.19.6.7: sscanf with floating and scanset conversions, and with a format known only at run time. */
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

static const char *pick(int n) {
    static const char *const f[] = {"%d %f %lf", "%7[a-z]%n", "%d%c%d", " %3s %x %o %i"};
    return f[n];
}

struct Point { float x; double y; char name[8]; };

static int through(const char *s, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int r = vsscanf(s, fmt, ap);
    va_end(ap);
    return r;
}

static int twice(int v) { return v * 2; }

int main(void) {
    /* floating conversions, literal format */
    float f = -1, g = -1;
    double d = -1, e = -1;
    printf("%d", sscanf("1.5 -2.25e2 .5 0x1.8p3", "%f %lf %g %la", &f, &d, &g, &e));
    printf(" %.9g %.17g %.9g %.17g\n", f, d, g, e);
    printf("%d", sscanf("0.1 1.7976931348623157e308", "%f %lf", &f, &d));
    printf(" %.9g %.17g\n", f, d);
    d = 7;
    printf("%d", sscanf("inf -infinity", "%lf %lf", &d, &e));
    printf(" %d %d\n", d > 1e308, e < -1e308);
    d = 7;
    printf("%d", sscanf("12345.678", "%*2f%4lf", &d));
    printf(" %.17g\n", d);
    d = 7;
    printf("%d", sscanf("x1.5", "%lf", &d));
    printf(" %g", d);
    printf(" %d\n", sscanf("", "%lf", &d));

    /* scansets, literal format */
    char a[16] = "?", b[16] = "?", c[16] = "?";
    printf("%d", sscanf("key=value;rest", "%15[^=]=%15[^;];%15s", a, b, c));
    printf(" [%s][%s][%s]\n", a, b, c);
    printf("%d", sscanf("2024-05-06T7", "%4[0-9]-%2[0-9]-%15[0-9A-Z]", a, b, c));
    printf(" [%s][%s][%s]\n", a, b, c);
    strcpy(a, "keep");
    printf("%d", sscanf("123", "%7[a-z]", a));
    printf(" [%s]\n", a);

    /* a format known at run time */
    int i = 0, j = 0, n = -1;
    unsigned x = 0, o = 0;
    char ch = 0;
    printf("%d", sscanf("42 1.25 -3.5", pick(0), &i, &f, &d));
    printf(" %d %g %g\n", i, f, d);
    printf("%d", sscanf("hello5", pick(1), a, &n));
    printf(" [%s] %d\n", a, n);
    printf("%d", sscanf("12:34", pick(2), &i, &ch, &j));
    printf(" %d %c %d\n", i, ch, j);
    printf("%d", sscanf("abcdef 1f 17", pick(3), a, &x, &o, &i));
    printf(" [%s]\n", a);
    char fmt[16];
    snprintf(fmt, sizeof fmt, "%%%d[ab]%%hhd", 3);
    signed char hh = 0;
    printf("%d", sscanf("abab", fmt, b, &hh));
    printf(" [%s]\n", b);

    /* a literal split in pieces, a format chosen by an expression, targets of every width */
    short h = 0;
    long long ll = 0;
    unsigned char uc = 0;
    printf("%d", sscanf("-7,9000000000,200;1e-3", "%hd," "%lld," "%hhu;" "%lf", &h, &ll, &uc, &d));
    printf(" %d %lld %d %g\n", h, ll, uc, d);
    for (int k = 0; k < 2; k++) {
        i = 0;
        f = 0;
        printf("%d", k ? sscanf("10 2.5", "%d %f", &i, &f) : sscanf("10 2.5", k ? "%f" : "%i", &i));
        printf(" %d %g\n", i, f);
    }

    /* members and array elements as targets, calls around and inside the call */
    struct Point p[2] = {{0, 0, ""}, {0, 0, ""}};
    printf("%d", twice(sscanf("1.5 2.5 top", "%f %lf %7s", &p[1].x, &p[1].y, p[1].name)) + twice(1));
    printf(" %g %g %s\n", p[1].x, p[1].y, p[1].name);
    /* C99 7.19.6.2p8: %% skips leading space; p10: an item that ends early does not match */
    printf("%d", through("  %5", "%%%d", &i));
    printf(" %d\n", i);
    printf("%d", through("5  %6", "%*d%%%d", &i));
    printf(" %d\n", i);
    d = 7;
    printf("%d", through("0xg", "%lf", &d));
    printf(" %g\n", d);
    ch = '#';
    printf("%d", through("0x15", "%3x%c", &x, &ch));
    printf(" %u %c\n", x, ch);
    /* p9: "ab" is a prefix of an item of 5 characters, so %5c fails to match; only no input at all is EOF.
       glibc takes what is there and returns 1, the C library of Windows returns EOF. */
    char five[8] = "";
#ifdef _WIN32
    printf("1");
#else
    printf("%d", through("ab", "%5c", five) != EOF);
#endif
    printf(" %d", through("", "%5c", five) == EOF);
    printf(" %d %.5s\n", through("abcde", "%5c", five), five);
    return 0;
}
