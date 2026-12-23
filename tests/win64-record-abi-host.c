/* Host half of win64rec.dll for tests/win64-record-abi.c, built only by a Windows reference compiler.
 * REC(N) exports, for the N-byte record R##N:
 *   first##N   the record in slot 0            stack##N   the record in slot 4 (on the stack), a double before it
 *   make##N    a record result, then a record argument behind the hidden pointer
 *   cb##N      calls a CX callback with the record in slots 0 and 5; cbret##N takes a record from one
 *   dirty##N   overwrites its parameter, which the caller must not see
 *   va##N      reads K pairs of a record and a double (K < 0: an int) from its variable arguments
 *   cbva##N    passes three such pairs to a variadic CX callback */
#include <stdarg.h>
#include "win64-record-abi.h"

int _fltused = 1;
int __stdcall _DllMainCRTStartup(void *h, unsigned why, void *r) { (void)h; (void)why; (void)r; return 1; }

#define X __declspec(dllexport)
#define REC(N) \
    X int first##N(R##N r, int k) { return sum(r.b, N) * 3 + k; } \
    X int stack##N(int a, double d, int c, float e, R##N r, int k) { return a + (int)d + c + (int)e + sum(r.b, N) * 3 + k; } \
    X R##N make##N(int k, R##N r) { for (int i = 0; i < N; i++) r.b[i] = (unsigned char)(r.b[i] + k + i); return r; } \
    X int cb##N(int (*f)(R##N, int, double, float, int, R##N), int k) { \
        R##N p, q; fill(p.b, N, k); fill(q.b, N, k + 7); return f(p, 1, 2.0, 3.0f, 4, q) + 1; } \
    X int cbret##N(R##N (*f)(int, R##N), int k) { R##N p; fill(p.b, N, k); p = f(k, p); return sum(p.b, N); } \
    X int dirty##N(R##N r) { int s = sum(r.b, N); volatile unsigned char *p = r.b; for (int i = 0; i < N; i++) p[i] = 0xee; return s; } \
    X int va##N(int k, ...) { \
        va_list ap; int n = k < 0 ? -k : k, s = n; va_start(ap, k); \
        while (n--) { \
            R##N p = va_arg(ap, R##N); s = s * 3 + sum(p.b, N); \
            if (k < 0) s += va_arg(ap, int); else s += (int)va_arg(ap, double); } \
        va_end(ap); return s; } \
    X int cbva##N(int (*f)(int, ...), int k) { \
        R##N p, q; fill(p.b, N, k); fill(q.b, N, k + 7); return f(3, p, 1.0, q, 2.0, p, 3.0) + 1; }
SIZES(REC)

X double f8(F8 x, float k) { return x.v[0] + 10 * x.v[1] + 100 * k; }
X double d8(double k, D8 x) { return x.d + 10 * k; }
X F8 rf8(float x) { F8 r = {{x, x + 1}}; return r; }
X double cf8(double (*f)(F8, D8)) { F8 x = {{3, 4}}; D8 y = {5}; return f(x, y) + 1; }
