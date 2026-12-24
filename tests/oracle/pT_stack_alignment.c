/* An object that needs 16-byte alignment gets it whatever the caller left on the stack: after printf-family calls
 * with an odd number of arguments, inside assignments and expressions, and through function pointers. */
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

typedef struct { _Alignas(16) char c[24]; } S;
typedef int (*F)(int);
typedef int (*V)(int, ...);
static jmp_buf env;

static int low(const void *p) { return (int)((unsigned long long)p & 15); }
static int at(int k) { _Alignas(16) char b[16]; b[0] = (char)k; return low(b) + (b[0] - k); }
static int seven(int a, int b, int c, int d, int e, int f, int g) {
    _Alignas(16) char x[16];
    x[0] = (char)g;
    return low(x) + (a + b + c + d + e + f + x[0] - 28);
}
static int record(int k) { S s[2]; s[1].c[23] = (char)k; return low(s) + low(s + 1) + s[1].c[23] - k; }
/* The default Windows and arm64 back ends refuse long double objects. */
#if defined(__linux__) && defined(__x86_64__)
static int wide(int k) { long double d = k; char c = 1; long double e = d + c; return low(&d) + low(&e) + (int)(e - d) - 1; }
#else
static int wide(int k) { return at(k); }
#endif
static int vla(int n) { _Alignas(16) char b[16]; int v[n]; v[n - 1] = 3; b[15] = 4; return low(b) + v[n - 1] + b[15] - 7; }
static int nest(int n) { _Alignas(16) char b[16]; b[0] = (char)n; return low(b) + (n ? nest(n - 1) : 0) + b[0] - n; }
static int jump(int n) { _Alignas(16) char b[16]; b[0] = 1; if (!setjmp(env)) longjmp(env, n); return low(b) + b[0] - 1; }
static int values(int k, ...) {
    _Alignas(16) char b[16];
    va_list ap;
    int s = 0;
    b[0] = 0;
    va_start(ap, k);
    for (int i = 0; i < k; i++) s += va_arg(ap, int) - i;
    va_end(ap);
    return low(b) + s + b[0];
}

int main(void) {
    char t[64];
    int r[40], n = 0;
    F p = at;
    V v = values;
    r[n++] = at(1);
    printf("a\n");
    r[n++] = at(1);
    r[n++] = p(1);
    r[n++] = values(2, 0, 1);
    r[n++] = v(7, 0, 1, 2, 3, 4, 5, 6);
    r[n++] = seven(1, 2, 3, 4, 5, 6, 7);
    printf("%d\n", 1);
    at(1);
    r[n++] = at(1);
    r[n++] = record(5);
    r[n++] = wide(9);
    r[n++] = vla(3);
    r[n++] = nest(3);
    r[n++] = jump(2);
    printf("%d %d\n", 1, 2);
    r[n++] = at(1);
    snprintf(t, sizeof t, "%d", 1);
    r[n++] = at(1);
    fprintf(stdout, "%s\n", t);
    r[n++] = at(1);
    memset(t, 0, sizeof t);
    r[n++] = 1 + at(1);
    r[n++] = 1 + (at(1) + p(2));
    r[n++] = at(at(1)) + seven(1, 2, 3, 4, 5, at(2) + 6, 7);
    r[n++] = at(1) ? 5 : record(1) + v(1, 0);
    for (int i = 0; i < n; i++) printf("%d ", r[i]);
    printf("\n");
    return 0;
}
