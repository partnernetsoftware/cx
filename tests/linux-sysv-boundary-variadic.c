/* Negative control of tools/check-linux-sysv-boundary.cx: a host caller passes variadic arguments by
 * SysV class (INTEGER registers and SSE registers apart), while CX reads them by slot, so passing a
 * variadic CX function to host code must be refused at compile time on both backends with
 *   cx: CXM-sysv-variadic-callback: k_va is variadic and cannot be called from host code */
#include <stdarg.h>
extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);

typedef double (*DVA)(int, ...);
typedef double (*CVA)(DVA);

static double k_va(int n, ...) {
    va_list ap;
    double s = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) s = s * 2 + va_arg(ap, double);
    va_end(ap);
    return s;
}

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    CVA cva = (CVA)dlsym(dlopen(argv[1], 2), "c_va");
    return cva(k_va) == 14.5 ? 0 : 1;
}
