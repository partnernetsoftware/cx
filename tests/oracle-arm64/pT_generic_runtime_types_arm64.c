/* Types and functions of the runtime in a parameter list, whose text or names lie outside the program, and blocks
 * that declare the same names again. */
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <time.h>
#include <stdint.h>
typedef int (*Compare)(const void *, const void *);
typedef void (*Out)(FILE *, size_t);
typedef int (*List)(const char *, va_list);
typedef int (*Builtin)(__builtin_va_list);
typedef void (*Time)(struct tm *, time_t, int64_t);
Compare compare; Out out; List list; Builtin builtin; Time tick; size_t (*len)(const char *);
static int f(FILE *o, size_t n) { (void)o; return (int)n; }
static int sum(int n, __builtin_va_list ap) { int s = 0; while (n--) s += va_arg(ap, int); return s; }
static int add(int n, ...) { __builtin_va_list ap; va_start(ap, n); int s = sum(n, ap); va_end(ap); return s; }
int main(void) {
  printf("%d %d %d\n", _Generic(compare, int (*)(const void *, const void *): 1, default: 0), _Generic(out, void (*)(FILE *, size_t): 1, default: 0), _Generic(list, int (*)(const char *, va_list): 1, default: 0));
  printf("%d %d %d\n", _Generic(builtin, int (*)(__builtin_va_list): 1, default: 0), _Generic(builtin, int (*)(va_list): 1, default: 0), _Generic(tick, void (*)(struct tm *, time_t, int64_t): 1, default: 0));
  printf("%d\n", _Generic(&qsort, void (*)(void *, size_t, size_t, Compare): 1, default: 0));
  {
    typedef double size_t; typedef int time_t; typedef char FILE; typedef float int64_t;
    struct tm { int own; }; struct tm own = {1};
    printf("%d %d\n", _Generic(out, void (*)(FILE *, unsigned long): 1, default: 0), _Generic(out, void (*)(FILE *, size_t): 1, default: 0));
    printf("%d %d\n", _Generic(tick, void (*)(struct tm *, time_t, int64_t): 1, default: 0), _Generic(&f, int (*)(FILE *, size_t): 1, default: 0));
    printf("%d %d\n", _Generic(len, unsigned long (*)(const char *): 1, default: 0), own.own);
    printf("%d\n", _Generic(&qsort, void (*)(void *, unsigned long, unsigned long, Compare): 1, default: 0));
  }
  printf("%d\n", add(3, 4, 5, 6));
  return 0;
}
