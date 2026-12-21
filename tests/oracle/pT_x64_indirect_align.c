/* Indirect call stack alignment & multi-arg oracle:
 * - 7, 8, 9, 10 integer arguments via function pointer (even and odd expression stack depth)
 * - qsort callback comparator (even and odd depth)
 * - variadic printf via function pointer */
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>

static int vprintf_wrap(const char *fmt, ...) {
  char buf[64];
  va_list ap;
  va_start(ap, fmt);
  int r = vsnprintf(buf, sizeof buf, fmt, ap);
  va_end(ap);
  fputs(buf, stdout);
  return r;
}

static long sum7(long a, long b, long c, long d, long e, long f, long g) {
  return a * 1 + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7;
}
static long sum8(long a, long b, long c, long d, long e, long f, long g, long h) {
  return sum7(a, b, c, d, e, f, g) + h * 8;
}
static long sum9(long a, long b, long c, long d, long e, long f, long g, long h, long i) {
  return sum8(a, b, c, d, e, f, g, h) + i * 9;
}
static long sum10(long a, long b, long c, long d, long e, long f, long g, long h, long i, long j) {
  return sum9(a, b, c, d, e, f, g, h, i) + j * 10;
}

static int cmp_int(const void *pa, const void *pb) {
  int a = *(const int *)pa, b = *(const int *)pb;
  return (a > b) - (a < b);
}

int main(void) {
  long (*f7)(long, long, long, long, long, long, long) = sum7;
  long (*f8)(long, long, long, long, long, long, long, long) = sum8;
  long (*f9)(long, long, long, long, long, long, long, long, long) = sum9;
  long (*f10)(long, long, long, long, long, long, long, long, long, long) = sum10;

  /* Even and odd stack depth calls */
  long r7e = f7(1, 2, 3, 4, 5, 6, 7);
  long r7o = 100 + f7(1, 2, 3, 4, 5, 6, 7);
  long r8e = f8(1, 2, 3, 4, 5, 6, 7, 8);
  long r8o = 100 + f8(1, 2, 3, 4, 5, 6, 7, 8);
  long r9e = f9(1, 2, 3, 4, 5, 6, 7, 8, 9);
  long r9o = 100 + f9(1, 2, 3, 4, 5, 6, 7, 8, 9);
  long r10e = f10(1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
  long r10o = 100 + f10(1, 2, 3, 4, 5, 6, 7, 8, 9, 10);
  printf("s7=%ld,%ld s8=%ld,%ld s9=%ld,%ld s10=%ld,%ld\n",
         r7e, r7o, r8e, r8o, r9e, r9o, r10e, r10o);

  /* qsort callback comparator */
  int a[6] = { 50, 10, 40, 20, 60, 30 };
  qsort(a, 6, sizeof(int), cmp_int);
  printf("qsort=%d,%d,%d,%d,%d,%d\n", a[0], a[1], a[2], a[3], a[4], a[5]);

  /* Variadic function via function pointer (even and odd stack depth) */
  int (*pf)(const char *, ...) = vprintf_wrap;
  int vr1 = pf("vfn=%d,%.1f\n", 42, 3.5);
  int vr2 = 1 + pf("vfn2=%d,%.1f\n", 7, 2.5);
  printf("vret=%d,%d\n", vr1, vr2 - 1);
  return 0;
}
