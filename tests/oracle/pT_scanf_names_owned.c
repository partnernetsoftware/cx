/* A program's own definitions of the scanf names are the ones it calls; the library's do not replace them. */
#include <stdio.h>
#include <stdarg.h>

static int calls;
int vsscanf(const char *s, const char *fmt, va_list ap) { (void)ap; calls++; return 100 + s[0] - '0' + (fmt[0] == '%'); }
int vfscanf(FILE *f, const char *fmt, va_list ap) { (void)f; (void)ap; calls++; return 200 + (fmt[0] == '%'); }
int vscanf(const char *fmt, va_list ap) { (void)ap; calls++; return 300 + (fmt[0] == '%'); }
int fscanf(FILE *f, const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int r = vfscanf(f, fmt, ap) + vscanf(fmt, ap) + vsscanf("5", fmt, ap);
    va_end(ap);
    calls++;
    return r;
}
int scanf(const char *fmt, ...) { calls++; return 400 + (fmt[0] == '%'); }

int main(void) {
    int v = 9;
    int a = fscanf(stdin, "%d", &v), b = scanf("%d", &v);
    int (*p)(FILE *, const char *, ...) = fscanf;
    int c = p(stdin, "x", &v);
    printf("%d %d %d %d %d\n", a, b, c, v, calls);
    return 0;
}
