/* Host half of the AAPCS64 cases of tools/check-linux-sysv-boundary.cx: built only by the reference
 * compiler for lnx/arm64 (cc -O2 -shared -fPIC), never by CX.  h_* are called by the CX program through
 * dlsym pointers (CX to host), c_* call a CX function pointer (host to CX).  The shapes are the ones
 * AAPCS64 treats apart from SysV: homogeneous floating aggregates of three and four members, a 12-byte
 * integer record, a record over 16 bytes (by reference; result through x8), and arguments past the eight
 * general and eight vector registers.  Every value is exact in binary floating point. */
struct D3 { double a, b, c; };
struct F4 { float a, b, c, d; };
struct S12 { int a, b, c; };
struct S16 { long a, b; };
struct B24 { long a, b, c; };

int h_data = 1234;

/* CX to host */
double h_d3(struct D3 s) { return s.a * 100 + s.b * 10 + s.c; }
struct D3 h_mkd3(double a) { struct D3 r = {a, a * 2, a * 4}; return r; }
double h_f4(struct F4 s) { return s.a * 1000 + s.b * 100 + s.c * 10 + s.d; }
struct F4 h_mkf4(float a) { struct F4 r = {a, a + 1, a + 2, a + 3}; return r; }
long h_s12(struct S12 s) { return s.a * 100 + s.b * 10 + s.c; }
struct S12 h_mks12(int a) { struct S12 r = {a, a * 2, a * 3}; return r; }
long h_b24(struct B24 s) { return s.a * 100 + s.b * 10 + s.c; }
struct B24 h_mkb24(long a) { struct B24 r = {a, a * 2, a * 3}; return r; }
double h_spill(int a0, int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8,
               double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7,
               double d8, float f9) {
    return a0 + a1 * 2 + a2 * 3 + a3 * 4 + a4 * 5 + a5 * 6 + a6 * 7 + a7 * 8 + a8 * 9 +
           (d0 + d1 * 2 + d2 * 3 + d3 * 4 + d4 * 5 + d5 * 6 + d6 * 7 + d7 * 8 + d8 * 9) * 0.5 + f9 * 1024;
}
double h_hfa_stack(double d0, double d1, double d2, double d3, double d4, double d5, double d6, struct D3 s) {
    return d0 + d1 + d2 + d3 + d4 + d5 + d6 + s.a * 100 + s.b * 10 + s.c;
}
long h_s16_stack(long a0, long a1, long a2, long a3, long a4, long a5, long a6, struct S16 s) {
    return a0 + a1 + a2 + a3 + a4 + a5 + a6 + s.a * 100 + s.b;
}

/* host to CX */
double c_d3(double (*cb)(struct D3)) { struct D3 s = {1.5, 2.5, 3.5}; return cb(s); }
double c_mkd3(struct D3 (*cb)(double)) { struct D3 r = cb(1.5); return r.a * 100 + r.b * 10 + r.c; }
double c_f4(double (*cb)(struct F4)) { struct F4 s = {1.5f, 2.5f, 3.5f, 4.5f}; return cb(s); }
double c_mkf4(struct F4 (*cb)(float)) { struct F4 r = cb(1.5f); return r.a * 1000 + r.b * 100 + r.c * 10 + r.d; }
long c_s12(long (*cb)(struct S12)) { struct S12 s = {1, 2, 3}; return cb(s); }
long c_mks12(struct S12 (*cb)(int)) { struct S12 r = cb(3); return r.a * 100 + r.b * 10 + r.c; }
long c_b24(long (*cb)(struct B24)) { struct B24 s = {1, 2, 3}; return cb(s); }
long c_mkb24(struct B24 (*cb)(long)) { struct B24 r = cb(3); return r.a * 100 + r.b * 10 + r.c; }
double c_spill(double (*cb)(int, int, int, int, int, int, int, int, int, double, double, double, double, double,
                            double, double, double, double, float)) {
    return cb(1, 2, 3, 4, 5, 6, 7, 8, 9, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, 7.5, 8.5, 9.5, 0.25f);
}
double c_hfa_stack(double (*cb)(double, double, double, double, double, double, double, struct D3)) {
    struct D3 s = {1.5, 2.5, 3.5};
    return cb(0.5, 1, 2, 4, 8, 16, 32, s);
}
long c_s16_stack(long (*cb)(long, long, long, long, long, long, long, struct S16)) {
    struct S16 s = {7, 9};
    return cb(1, 2, 3, 4, 5, 6, 7, s);
}
