/* Regression test: Tape variadic function pointers in sysv_host mode (osx/x86_64, lnx+dlopen/section, hosted).
 * Covers k1-k4, 0/1/5/6/9 args, int/double/pointer mix, local/global/array/struct/param/return fnptr,
 * and section(".text") variadic machine code side-by-side on Linux. */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>

static int sum_i(int n, ...) {
    va_list a; va_start(a, n);
    int s = 0;
    while (n--) s += va_arg(a, int);
    va_end(a);
    return s;
}

static double sum_d(int n, ...) {
    va_list a; va_start(a, n);
    double s = 0.0;
    while (n--) s += va_arg(a, double);
    va_end(a);
    return s;
}

static long mix_idp(int tag, ...) {
    va_list a; va_start(a, tag);
    int i = va_arg(a, int);
    double d = va_arg(a, double);
    const char *p = va_arg(a, const char *);
    va_end(a);
    return (long)tag + (long)i + (long)(d * 10.0) + (long)strlen(p);
}

typedef int (*iv_t)(int, ...);
typedef double (*dv_t)(int, ...);
typedef long (*mv_t)(int, ...);

static iv_t g_iv = sum_i;
static iv_t g_arr[2] = { sum_i, sum_i };
struct holder { iv_t f; };

static int call_param(iv_t f) { return f(3, 1, 2, 3); }
static iv_t ret_fn(void) { return sum_i; }

#if defined(__linux__) && defined(__aarch64__)
__attribute__((section(".text"))) static const unsigned int add3_mc[] = { 0x8b010000u, 0x8b020000u, 0xd65f03c0u };
#elif defined(__linux__)
__attribute__((section(".text"))) static const unsigned char add3_mc[] = { 0x48, 0x8d, 0x04, 0x37, 0x48, 0x01, 0xd0, 0xc3 };
#endif

int main(void) {
    iv_t p = sum_i;
    dv_t q = sum_d;
    mv_t mv = mix_idp;
    struct holder h = { sum_i };
    int r0 = p(0);
    int r1 = p(1, 7);
    int r2 = p(2, 40, 2);
    int r5 = p(5, 1, 2, 3, 4, 5);
    int r6 = g_iv(6, 1, 2, 3, 4, 5, 6);
    int r9 = g_arr[1](9, 1, 2, 3, 4, 5, 6, 7, 8, 9);
    int rp = call_param(sum_i);
    int rm = h.f(2, 10, 20);
    int rr = ret_fn()(2, 11, 22);
    double rd = q(2, 1.5, 2.5);
    long rmix = mv(100, 23, 4.5, "hello");
    int ran = 11;
    if (r0 != 0 || r1 != 7 || r2 != 42 || r5 != 15 || r6 != 21 || r9 != 45 ||
        rp != 6 || rm != 30 || rr != 33 || rd != 4.0 || rmix != 173) {
        fprintf(stderr, "FAIL %d %d %d %d %d %d %d %d %d %g %ld\n",
                r0, r1, r2, r5, r6, r9, rp, rm, rr, rd, rmix);
        return 1;
    }
#if defined(__linux__)
    typedef long (*f3v_t)(long, ...);
    f3v_t mc = (f3v_t)(void *)add3_mc;
    long rmc = mc(1, 20L, 300L);
    if (rmc != 321) {
        fprintf(stderr, "FAIL mc=%ld\n", rmc);
        return 2;
    }
    ran++;
#endif
    printf("TAPE_VARPTR_SYSV PASS cases=%d\n", ran);
    return 0;
}
