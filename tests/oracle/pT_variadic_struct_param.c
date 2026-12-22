/* Regression test: x86_64 variadic functions with by-value struct fixed
 * parameters must save rdi..r9 into __cx_va_save BEFORE Pass 2 rep movsb
 * copies struct parameters (which clobbers rdi, rsi, rcx). */
#include <stdio.h>
#include <stdarg.h>

typedef struct { char a[3]; } S3;
typedef struct { float a; int b; } FI;
typedef struct { long a, b; } S16;
typedef struct { double p, q, r; } SF;
typedef struct { long a[5]; } S40;

static long long sum_s3_int(S3 s, int n, ...) {
    va_list ap; va_start(ap, n);
    long long r = 0;
    for (int i = 0; i < n; i++) r = r * 10 + va_arg(ap, int);
    va_end(ap);
    return r * 1000 + s.a[0] * 100 + s.a[1] * 10 + s.a[2];
}

static void log_fi(FI p, int n, ...) {
    va_list ap; va_start(ap, n);
    long long a = va_arg(ap, long long);
    double b = va_arg(ap, double);
    char *c = va_arg(ap, char *);
    int d = va_arg(ap, int);
    va_end(ap);
    printf("%d %d %d %lld %.1f %s %d\n", (int)p.a, p.b, n, a, b, c, d);
}

static long long sum_s16(S16 s, int n, ...) {
    va_list ap; va_start(ap, n);
    long long r = 0;
    for (int i = 0; i < n; i++) r = r * 10 + va_arg(ap, long long);
    va_end(ap);
    return r + s.a * 10000000LL + s.b;
}

static long long sum_sf_cross(SF s, int n, ...) {
    va_list ap; va_start(ap, n);
    long long r = 0;
    for (int i = 0; i < n; i++) r = r * 10 + va_arg(ap, long long);
    va_end(ap);
    return r + (long long)(s.p + s.q + s.r);
}

static long long sum_s40(int lead, S40 s, int n, ...) {
    va_list ap; va_start(ap, n);
    long long r = 0;
    for (int i = 0; i < n; i++) r = r * 10 + va_arg(ap, long long);
    va_end(ap);
    return r + lead * 10000000LL + s.a[0] * 100 + s.a[4];
}

int main(void) {
    S3 s3 = {{ 1, 2, 3 }};
    FI fi = { 3.0f, 27 };
    S16 s16 = { 4, 9 };
    SF sf = { 1.0, 2.0, 3.0 };
    S40 s40 = {{ 2, 3, 4, 5, 6 }};
    char msg[] = "seven";
    printf("%lld\n", sum_s3_int(s3, 4, 1, 2, 3, 4));
    log_fi(fi, 4, 5LL, 2.5, msg, 88);
    printf("%lld\n", sum_s16(s16, 6, 1LL, 2LL, 3LL, 4LL, 5LL, 6LL));
    printf("%lld\n", sum_sf_cross(sf, 7, 1LL, 2LL, 3LL, 4LL, 5LL, 6LL, 7LL));
    printf("%lld\n", sum_s40(9, s40, 5, 1LL, 2LL, 3LL, 4LL, 5LL));
    return 0;
}
