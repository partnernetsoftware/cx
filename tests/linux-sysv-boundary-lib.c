/* Host half of tools/check-linux-sysv-boundary.cx: built only by the native reference compiler (cc -O2
 * -shared -fPIC), never by CX.  h_* functions are called by the CX program through dlsym pointers (CX to
 * host); c_* functions call a CX function pointer (host to CX).  Every value is exact in binary floating
 * point, so results compare with ==. */
#include <stdarg.h>

struct F2 { float a, b; };
struct FI { float a; int b; };

/* CX to host */
double h_f(float a) { return a * 2; }
double h_dd(double a, double b) { return a * 4 + b; }
double h_mix(int a, float b, double c, int d, float e) { return a + b * 2 + c * 4 + d * 8 + e * 16; }
float h_rf(float a) { return a + 0.25f; }
double h_va(int n, ...) {
    va_list ap;
    double s = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) s = s * 2 + va_arg(ap, double);
    va_end(ap);
    return s;
}
double h_vmix(int n, ...) {
    va_list ap;
    double s = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) s = s * 2 + ((i & 1) ? va_arg(ap, double) : (double)va_arg(ap, int));
    va_end(ap);
    return s;
}
double h_f2(struct F2 s) { return s.a * 10 + s.b; }
struct F2 h_mkf2(float a, float b) { struct F2 r = {a * 2, b * 2}; return r; }
double h_fi(struct FI s) { return s.a * 10 + s.b; }
struct FI h_mkfi(float a, int b) { struct FI r = {a * 2, b * 2}; return r; }

/* host to CX */
double c_d(double (*cb)(double)) { return cb(1.5); }
double c_f(double (*cb)(float)) { return cb(1.5f); }
double c_mix(double (*cb)(int, float, double, int, float)) { return cb(1, 2.5f, 3.25, 4, 5.5f); }
float c_rf(float (*cb)(float)) { return cb(2.5f); }
double c_va(double (*cb)(int, ...)) { return cb(3, 1.5, 2.25, 4.0); }
double c_f2(double (*cb)(struct F2)) { struct F2 s = {1.5f, 2.5f}; return cb(s); }
double c_mkf2(struct F2 (*cb)(float, float)) { struct F2 r = cb(1.5f, 2.5f); return r.a * 10 + r.b; }
double c_fi(double (*cb)(struct FI)) { struct FI s = {1.5f, 7}; return cb(s); }
double c_mkfi(struct FI (*cb)(float, int)) { struct FI r = cb(1.5f, 7); return r.a * 10 + r.b; }
