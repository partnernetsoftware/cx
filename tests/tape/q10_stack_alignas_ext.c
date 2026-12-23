/* q10 default-backend extension test: stack alignments of 128 to 4096, frames past a page, arguments on the
 * stack, an aligned va_list and the return address of a function that realigns its frame.
 * Tape refuses >64 with CXM-tape-unsupported; the default backends take powers of two <= 4096. */
#include <stdio.h>
#include <stdint.h>
#include <stdalign.h>
#include <stdarg.h>

static int check_ext(int d) {
    char vla[d + 1];
    vla[0] = (char)d;
    alignas(128) int i128;
    alignas(256) char b256[19];
    i128 = d * 7 + 1;
    b256[0] = (char)(d + 3);
    if (((uintptr_t)&i128) % 128 != 0) return 1;
    if (((uintptr_t)b256) % 256 != 0) return 2;
    if (d > 0 && check_ext(d - 1) != 0) return 3;
    if (vla[0] != (char)d || i128 != d * 7 + 1 || b256[0] != (char)(d + 3)) return 4;
    return 0;
}

/* a frame of SIZE bytes at ALIGN; every page is written, and the last three arguments come on the stack or not */
#define PAGES(name, size, align) \
    static long name(long a, long b, long c, long d, long e, long f, long g, long h, long i) { \
        alignas(align) volatile char t[size]; \
        if ((uintptr_t)t % (align) != 0) return -1; \
        for (int k = 0; k < (size); k += 256) t[k] = (char)k; \
        t[0] = (char)a; \
        t[(size) - 1] = (char)i; \
        return t[0] + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7 + h * 8 + t[(size) - 1] * 9; \
    }
PAGES(near_page, 4000, 64)
PAGES(one_page, 4096, 4096)
PAGES(small_wide, 16, 2048)
PAGES(many_pages, 70000, 64)

static double mixed(int n, ...) {
    alignas(512) double sum = 0;
    va_list ap;
    va_start(ap, n);
    for (int i = 0; i < n; i++) sum += i % 2 ? va_arg(ap, double) : (double)va_arg(ap, int);
    va_end(ap);
    return (uintptr_t)&sum % 512 ? -1 : sum;
}

static int aligned_list(int n, ...) {
    _Alignas(64) va_list ap;
    _Alignas(32) va_list again;
    char t[16];
    va_start(ap, n);
    int sum = va_arg(ap, int);
    va_copy(again, ap);
    sum += va_arg(ap, int) + va_arg(again, int);
    vsnprintf(t, sizeof t, "%d", again);
    va_end(again);
    va_end(ap);
    return sum == 5 && t[0] == '7' && t[1] == 0;
}

static void *plain_return(void) { return __builtin_return_address(0); }
static void *wide_return(void) {
    alignas(64) volatile char b[4];
    b[0] = 1;
    return __builtin_return_address(0);
}

int main(void) {
    for (int d = 0; d < 5; d++) if (check_ext(d) != 0) return 1;
    if (near_page(1, 2, 3, 4, 5, 6, 7, 8, 9) != 285) return 2;
    if (one_page(1, 2, 3, 4, 5, 6, 7, 8, 9) != 285) return 3;
    if (small_wide(1, 2, 3, 4, 5, 6, 7, 8, 9) != 285) return 4;
    if (many_pages(1, 2, 3, 4, 5, 6, 7, 8, 9) != 285) return 5;
    if (mixed(10, 1, 2.5, 3, 4.5, 5, 6.5, 7, 8.5, 9, 10.5) != 57.5) return 6;
    if (!aligned_list(5, 1, 2, 7)) return 8;
    /* both calls are in this function, a few instructions apart */
    long apart = (long)((char *)wide_return() - (char *)plain_return());
    if (apart == 0 || apart < -256 || apart > 256) return 7;
    puts("Q10_EXT_128_4096 PASS");
    return 0;
}
