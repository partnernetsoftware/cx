/* Text written by formatted output functions of libSystem to its own stream (the imports have no effect on the
 * other systems): the imported function writes it, with each argument in the register or the stack word the
 * platform wants, and with the platform's va_list. */
#include <stdarg.h>
#ifdef __APPLE__
#pragma cx import "libSystem" fopen
#pragma cx import "libSystem" fclose
#pragma cx import "libSystem" fgets
#pragma cx import "libSystem" fputs
#pragma cx import "libSystem" fprintf
#pragma cx import "libSystem" vfprintf
#pragma cx import "libSystem" strtod
void *fopen(const char *, const char *);
int fclose(void *);
char *fgets(char *, int, void *);
int fputs(const char *, void *);
int fprintf(void *, const char *, ...);
int vfprintf(void *, const char *, va_list);
int printf(const char *, ...);
double strtod(const char *, char **);
int remove(const char *);
typedef void STREAM;
#else
#include <stdio.h>
#include <stdlib.h>
typedef FILE STREAM;
#endif
#ifdef IMPORTS_ONLY /* run by tests/osx_x64_run.c, which has no system calls of macOS */
#pragma cx import "libSystem" _exit
void _exit(int);
#endif

static STREAM *f;
#ifdef CALLS_ONLY /* the address of fprintf binds the import too */
#define writer fprintf
#else
static int (*writer)(STREAM *, const char *, ...) = fprintf;
#endif

static int forwarded(const char *m, va_list a) { return vfprintf(f, m, a); }

static int listed(const char *m, ...) {
    va_list a, b;
    va_start(a, m);
    va_copy(b, a);
    int n = vfprintf(f, m, a);
    n = n * 100 + forwarded(m, b);
    va_end(a);
    va_end(b);
    return n;
}

int main(void) {
    const char *name = "pT_darwin_import_format.txt";
    signed char c = -3;
    float half = 0.5f;
    double g = 2.25;
#ifdef IMPORTS_ONLY
    name = "/dev/stdout";
#endif
    f = fopen(name, "w");
    if (!f) return 1;
    int a = fprintf(f, "plain\n");
    int b = fputs("puts\n", f) >= 0;
    int d = fprintf(f, "%d %.2f\n", 42, g);
    int e = fprintf(f, "%d %d %d %d %d %d %d %d\n", 1, 2, 3, 4, 5, 6, 7, c);
    int h = fprintf(f, "%s %.1f %.1f %.1f %.1f %.1f %.1f %.1f %.1f %.1f %.1f %lld %d %d %d %d\n", "s", 1., 2., 3., 4.,
                    5., 6., 7., 8., 9., half, 1LL << 40, 2, 3, 4, c);
    int i = listed("%d %s %.2f %lld %d %d %d %.1f\n", 7, "v", g, 1LL << 40, c, 5, 6, half);
    int j = fprintf(f, "%d %.1f\n", fprintf(f, "in %.1f\n", 1.5), g + 0.25);
    int l = writer(f, "%d %.2f\n", 9, strtod("2.25", 0));
#ifdef IMPORTS_ONLY
    fprintf(f, "%d %d %d %d %d %d %d %d\n", a, b, d, e, h, i, j, l);
    _exit(fclose(f));
#endif
    int k = fclose(f);
    printf("%d %d %d %d %d %d %d %d %d\n", a, b, d, e, h, i, j, k, l);
    f = fopen(name, "r");
    if (!f) return 2;
    char line[128];
    while (fgets(line, sizeof line, f)) printf("%s", line);
    fclose(f);
    remove(name);
    return 0;
}
