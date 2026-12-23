/* Records by value between the program and Windows DLLs, and through pointers and variadic calls of its own.
 * tools/check-win-host-calls.cx builds this with the default backend and runs it on Windows.  On arm64 a record of
 * up to four doubles or floats travels in v registers and one of at most 16 bytes in x registers; the default
 * backend passed the address of both. */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

extern void *LoadLibraryA(const char *);
extern void *GetProcAddress(void *, const char *);

typedef struct { double v[2]; } Dc;
typedef struct { float v[2]; } Fc;
typedef struct { long long quot, rem; } Ll;
typedef struct { unsigned char b[5]; } Five;
typedef struct { double v[3]; } Three;
typedef struct { long long v[3]; } Big;

static int bad;
static void is(const char *what, double got, double want) {
    if (got == want) return;
    printf("WIN_RECORD_CALLS FAIL %s got %g want %g\n", what, got, want);
    bad++;
}

/* an int, eight doubles in all (the last record goes to the stack), then small and large records */
static Three mix(int k, Three a, Three b, Three c, Five d, Big e) {
    Three r = {{k + a.v[0] + b.v[1] * 10 + c.v[2] * 100, d.b[0] + d.b[4], (double)(e.v[0] + e.v[2])}};
    e.v[0] = 0;
    return r;
}

static double sum(int n, ...) {
    va_list ap;
    double s = 0;
    va_start(ap, n);
    while (n--) {
        Dc d = va_arg(ap, Dc);
        Five f = va_arg(ap, Five);
        Big b = va_arg(ap, Big);
        s += d.v[0] + d.v[1] * 10 + f.b[4] * 100 + (double)b.v[2] * 1000 + va_arg(ap, double);
    }
    va_end(ap);
    return s;
}

int main(void) {
    void *crt = LoadLibraryA("ucrtbase.dll");
    Dc (*conj_)(Dc) = (Dc (*)(Dc))GetProcAddress(crt, "conj");
    Fc (*conjf_)(Fc) = (Fc (*)(Fc))GetProcAddress(crt, "conjf");
    Dc (*build)(double, double) = (Dc (*)(double, double))GetProcAddress(crt, "_Cbuild");
    Ll (*div_)(long long, long long) = (Ll (*)(long long, long long))GetProcAddress(crt, "lldiv");
    if (!conj_ || !conjf_ || !build || !div_) {
        printf("WIN_RECORD_CALLS FAIL a function is missing from ucrtbase.dll\n");
        return 1;
    }
    Dc d = {{1.5, 2.5}};
    Fc f = {{3.5f, 4.5f}};
    d = conj_(d);
    is("conj re", d.v[0], 1.5);
    is("conj im", d.v[1], -2.5);
    f = conjf_(f);
    is("conjf re", f.v[0], 3.5);
    is("conjf im", f.v[1], -4.5);
    d = build(6.5, 7.5);
    is("_Cbuild re", d.v[0], 6.5);
    is("_Cbuild im", d.v[1], 7.5);
    Ll q = div_(1000000000007LL, 10);
    is("lldiv quot", (double)q.quot, 100000000000.0);
    is("lldiv rem", (double)q.rem, 7);

    Three a = {{1, 2, 3}}, b = {{4, 5, 6}}, c = {{7, 8, 9}};
    Five five = {{10, 0, 0, 0, 20}};
    Big big = {{100, 200, 300}};
    Three (*p)(int, Three, Three, Three, Five, Big) = mix;
    for (int i = 0; i < 2; i++) {
        Three r = i ? p(2, a, b, c, five, big) : mix(2, a, b, c, five, big);
        is("mix 0", r.v[0], 953);
        is("mix 1", r.v[1], 30);
        is("mix 2", r.v[2], 400);
    }
    is("argument unchanged", (double)big.v[0], 100);
    is("variadic", sum(2, d, five, big, 0.25, d, five, big, 0.5), 2 * (6.5 + 75 + 2000 + 300000) + 0.75);
    printf("WIN_RECORD_CALLS %s\n", bad ? "FAIL" : "PASS");
    return bad != 0;
}
