/* long double has the size that <float.h> tells of, in every place where one can stand.  Each line is the same
 * for the 8-byte form (arm64 Windows and macOS) and for the 16-byte forms. */
#include <float.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SIZE = LDBL_MANT_DIG == 53 ? 8 : 16 };
struct Member { char c; long double v; char d; };
union Either { long double v; char bytes[3]; };
struct Pair { long double a, b; };

static long double global = 2.5L, table[3] = {1.0L, -2.0L, 4.25L};
static struct Member record = {'x', 7.5L, 'y'};

static long double twice(long double v) { return v + v; }
static struct Pair swap(struct Pair p) { struct Pair r = {p.b, p.a}; return r; }
static int nine(int a, long double b, double c, long double d, int e, long double f, char g, long double h, int i) {
    return a + (int)b + (int)c + (int)d + e + (int)f + g + (int)h + i;
}
static long double sum(int n, ...) {
    va_list ap;
    long double s = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) {
        long double v = va_arg(ap, long double);
        int times = va_arg(ap, int);
        s += v * times;
    }
    va_end(ap);
    return s;
}

int main(void) {
    long double local = 0.1L, copy[4], *at = table + 1;
    long double (*call)(long double) = twice;
    printf("size %d %d %d\n", sizeof(long double) == SIZE, _Alignof(long double) == SIZE, sizeof(0.0L) == SIZE);
    printf("places %d %d %d %d %d\n", offsetof(struct Member, v) == SIZE, sizeof(struct Member) == 3 * SIZE,
           sizeof(union Either) == SIZE, sizeof table == 3 * SIZE, (char *)(at + 1) - (char *)at == SIZE);
    memcpy(copy, table, sizeof table);
    copy[3] = global;
    printf("array %Lg %Lg %Lg %Lg\n", copy[0], copy[1], copy[2], copy[3]);
    printf("record %c %Lf %c\n", record.c, record.v, record.d);
    struct Pair p = swap((struct Pair){1.5L, 2.5L});
    printf("pair %Lf %Lf\n", p.a, p.b);
    printf("call %Lf %Lf %d\n", twice(local), call(global), nine(1, 2, 3, 4, 5, 6, 7, 8, 9));
    printf("variadic %Lf\n", sum(3, 1.5L, 2, 2.5L, 4, -1.0L, 3));
    printf("text %.3Le %Lf %d\n", strtold("1234.5", 0), strtold("-0.0625x", 0), (double)local == 0.1);
    printf("mixed %d %s %Lf %s %d\n", 1, "a", 0.5L, "b", 2);
    global++;
    *at *= 2;
    printf("changed %Lf %Lf %d %d\n", global, table[1], global > *at, (int)-*at);
    printf("epsilon %d %d\n", 1.0L + LDBL_EPSILON > 1.0L, (long double)(1.0L + LDBL_EPSILON / 2) == 1.0L);
    printf("digits %d\n", LDBL_MANT_DIG == 53 ? DECIMAL_DIG == 17 : DECIMAL_DIG > 17);
    return 0;
}
