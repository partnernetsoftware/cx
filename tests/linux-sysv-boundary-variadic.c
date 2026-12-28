/* A host caller passes variadic arguments by SysV class (INTEGER registers and SSE registers apart); the
 * library's c_va calls k_va so.  Tape on lnx/x86_64 and lnx/arm64 gives k_va a platform entry, and the program
 * exits 0.  The default back end on lnx/x86_64 reads variadic arguments by slot and must refuse at compile time
 * with
 *   cx: CXM-sysv-variadic-callback: k_va is variadic and cannot be called from host code
 * (tools/check-linux-sysv-boundary.cx). */
#include <stdarg.h>
extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);

typedef double (*DVA)(int, ...);
typedef double (*CVA)(DVA);
int other_sort(void);
int other_calls(void);

static double k_va(int n, ...) {
    va_list ap;
    double s = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) s = s * 2 + va_arg(ap, double);
    va_end(ap);
    return s;
}

int k_cmp(const void *a, ...) {
    va_list ap;
    va_start(ap, a);
    const int *b = va_arg(ap, const int *);
    va_end(ap);
    return *(const int *)a - *b;
}

int k_sum(int a, ...) {
    va_list ap;
    va_start(ap, a);
    int b = va_arg(ap, int);
    va_end(ap);
    return a + b;
}

/* leave values where the next frames will be */
static long dirty(int n) {
    volatile long b[64];
    for (int i = 0; i < 64; i++) b[i] = n + i;
    return n ? dirty(n - 1) + b[3] : b[5];
}

int main(int argc, char **argv) {
    if (argc != 2) return 2;
    CVA cva = (CVA)dlsym(dlopen(argv[1], 2), "c_va");
    if (cva(k_va) != 14.5) return 1;
    /* the other file declares these without '...' */
    if (!dirty(5) || other_sort() != 12345) return 3;
    if (!dirty(6) || other_calls() != 71115) return 4;
    return 0;
}
