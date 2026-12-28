/* Host half of tools/check-linux-sysv-boundary.cx: built only by the native reference compiler (cc -O2
 * -shared -fPIC), never by CX.  h_* functions are called by the CX program through dlsym pointers (CX to
 * host); c_* functions call a CX function pointer (host to CX).  Every value is exact in binary floating
 * point, so results compare with ==. */
#include <stdarg.h>

struct F2 { float a, b; };
struct FI { float a; int b; };
struct BitF { int a : 5; unsigned b : 9; int c; };
struct BitD { int a : 5; double d; };
struct IB { int a : 3; int b : 20; };
struct BD { double d; int x : 5; };
struct WideBits { unsigned a : 7; long long b : 40; int c : 9; };
struct FloatBits { float f; int x : 9; int y; };
struct __attribute__((packed)) PackedBits { char c; int x : 30; long long y : 33; };
struct Flex { int n; int f[]; };
struct Pad16 { __attribute__((aligned(16))) int a; };
struct Mem16 { __attribute__((aligned(16))) int a; int b[5]; };
struct Page { char c[1500]; int z; };
struct Large { char c[5000]; int z; };
struct Huge { char c[200000]; int z; };
struct Vast { char c[1100000]; int z; };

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
int h_bits(int k, struct BitF f, struct BitD d) { return k + f.a * 1000 + f.b + f.c * 10 + d.a * 100 + (int)(d.d * 4); }
struct BitF h_mkbitf(int k) { struct BitF r = {-k, k * 100, k * 7}; return r; }
struct BitD h_mkbitd(int k) { struct BitD r = {-k, k + 0.5}; return r; }
double h_ibbd(struct IB i, struct BD d) { return i.a * 1000 + i.b + d.d * 2 + d.x * 100; }
struct BD h_mkibbd(struct IB i) { struct BD r = {i.b * 0.5, i.a}; return r; }
long long h_widebits(int k, struct WideBits b, int j) { return k + b.a + b.b + b.c + j; }
double h_floatbits(struct FloatBits f) { return f.f + f.x + f.y; }
long long h_packedbits(struct PackedBits p) { return p.c + p.x + p.y; }
int h_flex(int k, struct Flex x) { return k * 10 + x.n; }
struct Flex h_mkflex(int k) { struct Flex r = {k * 3}; return r; }
int h_pad16(int a, struct Pad16 x, int b, int c, int d, int e, int f, struct Mem16 m) {
    return a + x.a * 2 + b * 3 + c * 4 + d * 5 + e * 6 + f * 7 + m.a * 100 + m.b[4] * 1000;
}
int h_page(int k, struct Page p) { return k + p.c[0] * 10 + p.c[1499] * 100 + p.z * 1000; }
struct Page h_mkpage(int k) { struct Page r = {{0}, k * 2}; r.c[0] = k; r.c[1499] = k + 1; return r; }
int h_large(int k, struct Large p) { return k + p.c[0] * 10 + p.c[4999] * 100 + p.z * 1000; }
struct Large h_mklarge(int k) { struct Large r = {{0}, k * 2}; r.c[0] = k; r.c[4999] = k + 1; return r; }
struct Huge h_mkhuge(int k) { struct Huge r; for (int i = 0; i < 200000; i++) r.c[i] = k; r.z = k * 2; return r; }
int h_vast(int k, struct Vast p, double d) { return k + p.c[0] * 10 + p.c[1099999] * 100 + p.z * 1000 + (int)(d * 2); }
struct Vast h_mkvast(int k) { struct Vast r = {{0}, k * 2}; r.c[0] = k; r.c[1099999] = k + 1; return r; }

/* host to CX */
double c_d(double (*cb)(double)) { return cb(1.5); }
double c_dd(double (*cb)(double, double)) { return cb(1.5, 2.0); }
double c_f(double (*cb)(float)) { return cb(1.5f); }
double c_mix(double (*cb)(int, float, double, int, float)) { return cb(1, 2.5f, 3.25, 4, 5.5f); }
float c_rf(float (*cb)(float)) { return cb(2.5f); }
double c_va(double (*cb)(int, ...)) { return cb(3, 1.5, 2.25, 4.0); }
double c_f2(double (*cb)(struct F2)) { struct F2 s = {1.5f, 2.5f}; return cb(s); }
double c_mkf2(struct F2 (*cb)(float, float)) { struct F2 r = cb(1.5f, 2.5f); return r.a * 10 + r.b; }
double c_fi(double (*cb)(struct FI)) { struct FI s = {1.5f, 7}; return cb(s); }
double c_mkfi(struct FI (*cb)(float, int)) { struct FI r = cb(1.5f, 7); return r.a * 10 + r.b; }
int c_bits(int (*cb)(int, struct BitF, struct BitD)) { return cb(5, h_mkbitf(3), h_mkbitd(2)); }
int c_mkbits(struct BitF (*f)(int), struct BitD (*d)(int)) { return h_bits(5, f(3), d(2)); }
double c_ibbd(double (*cb)(struct IB, struct BD)) { struct IB i = {-3, 77}; struct BD d = {1.5, 9}; return cb(i, d); }
long long c_packedbits(long long (*cb)(struct PackedBits)) { struct PackedBits p = {3, -400000000, 3000000000LL}; return cb(p); }
int c_flex(int (*cb)(int, struct Flex), struct Flex (*mk)(int)) { return cb(4, h_mkflex(2)) * 100 + mk(5).n; }
int c_pad16(int (*cb)(int, struct Pad16, int, int, int, int, int, struct Mem16)) {
    struct Pad16 x = {2};
    struct Mem16 m = {8, {0, 0, 0, 0, 9}};
    return cb(1, x, 3, 4, 5, 6, 7, m);
}
int c_page(int (*cb)(int, struct Page), struct Page (*mk)(int)) { return cb(7, h_mkpage(3)) + h_page(1, mk(4)) * 2; }
int c_large(int (*cb)(int, struct Large), struct Large (*mk)(int)) { return cb(7, h_mklarge(3)) + h_large(1, mk(4)) * 2; }
/* What a register holds above the type of the argument is not the callee's to use: the ABI leaves it open. C has no
 * such call, so the machine makes it: CB(_Bool FLAG, unsigned char 7, short -2, int 5), garbage above each. */
__attribute__((visibility("hidden"))) int dirty_call(int (*cb)(_Bool, unsigned char, short, int), long flag);
#ifdef __x86_64__
__asm__(".text\n.globl dirty_call\n.hidden dirty_call\n.type dirty_call, @function\ndirty_call:\n"
        "    subq $8, %rsp\n    movq %rdi, %rax\n    movabsq $0x5a5a5a5aabcdef00, %rdi\n    orq %rsi, %rdi\n"
        "    movabsq $0x5a5a5a5affffff07, %rsi\n    movabsq $0x5a5a5a5aabcdfffe, %rdx\n    movabsq $0x5a5a5a5a00000005, %rcx\n"
        "    call *%rax\n    addq $8, %rsp\n    ret\n.size dirty_call, .-dirty_call\n");
#else
__asm__(".text\n.globl dirty_call\n.hidden dirty_call\n.type dirty_call, %function\ndirty_call:\n"
        "    stp x29, x30, [sp, #-16]!\n    mov x29, sp\n    mov x9, x0\n    ldr x0, =0x5a5a5a5aabcdef00\n    orr x0, x0, x1\n"
        "    ldr x1, =0x5a5a5a5affffff07\n    ldr x2, =0x5a5a5a5aabcdfffe\n    ldr x3, =0x5a5a5a5a00000005\n"
        "    blr x9\n    ldp x29, x30, [sp], #16\n    ret\n    .ltorg\n.size dirty_call, .-dirty_call\n");
#endif
int c_dirty(int (*cb)(_Bool, unsigned char, short, int)) { return dirty_call(cb, 0) * 10000 + dirty_call(cb, 1); }
/* The other way round, x86_64 callers extend char and short to int and Clang code relies on it: H_NARROW reads each
 * argument as an int, as Clang compiles a + b * 3 + c * 5 + d * 7.  GCC extends again, so the machine code is here.
 * H_NARROW_STACK does the same with its seventh and eighth argument.  AAPCS64 leaves this to the callee. */
#ifdef __x86_64__
__asm__(".text\n.globl h_narrow\n.type h_narrow, @function\nh_narrow:\n"
        "    leal (%rsi,%rsi,2), %eax\n    addl %edi, %eax\n    leal (%rdx,%rdx,4), %edx\n    addl %edx, %eax\n"
        "    imull $7, %ecx, %ecx\n    addl %ecx, %eax\n    ret\n.size h_narrow, .-h_narrow\n"
        ".globl h_narrow_stack\n.type h_narrow_stack, @function\nh_narrow_stack:\n"
        "    imull $3, 16(%rsp), %eax\n    addl 8(%rsp), %eax\n    ret\n.size h_narrow_stack, .-h_narrow_stack\n");
#else
int h_narrow(signed char a, unsigned char b, short c, unsigned short d) { return a + b * 3 + c * 5 + d * 7; }
int h_narrow_stack(int a, int b, int c, int d, int e, int f, short g, unsigned char h) { return g + h * 3; }
#endif

/* An unnamed bit-field with a width makes its eightbyte INTEGER, as gcc has it; clang ignores it. */
struct FloatPad { float f; int : 20; };
struct FloatPadDouble { float f; int : 32; double d; };
struct DoublePadFloat { double d; int : 20; float f; };
struct NestedPad { float f; struct { float g; int : 8; }; struct { int : 3; } h; };
struct DoublePad { double d; int : 20; };
struct PadDouble { int : 20; double d; };
union FloatOrPad { float f; int : 20; };
typedef int (*IENDS)(struct DoublePad, int, struct PadDouble, int);
typedef int (*IPADS)(int, struct FloatPad, double, struct FloatPadDouble, struct DoublePadFloat, struct NestedPad, int);
int h_pads(int k, struct FloatPad a, double x, struct FloatPadDouble b, struct DoublePadFloat c, struct NestedPad d, int n) {
    return k + a.f * 2 + x * 4 + b.f * 8 + b.d * 16 + c.d * 32 + c.f * 64 + d.f * 128 + d.g * 256 + n * 512;
}
struct FloatPad h_mkfpad(int k) { struct FloatPad r = {k}; return r; }
struct FloatPadDouble h_mkfpd(int k) { struct FloatPadDouble r = {k, k + 1}; return r; }
struct DoublePadFloat h_mkdpf(int k) { struct DoublePadFloat r = {k, k + 1}; return r; }
struct NestedPad h_mknpad(int k) { struct NestedPad r = {k, {k + 1}}; return r; }
int h_ends(struct DoublePad a, int k, struct PadDouble b, int n) { return a.d + k * 10 + b.d * 100 + n * 1000; }
struct DoublePad h_mkdpad(int k) { struct DoublePad r = {k}; return r; }
struct PadDouble h_mkpd(int k) { struct PadDouble r = {k}; return r; }
int c_ends(IENDS f, struct DoublePad (*a)(int), struct PadDouble (*b)(int)) { return f(a(1), 2, b(3), 4); }
int c_pads(IPADS f, struct FloatPad (*a)(int), struct FloatPadDouble (*b)(int), struct DoublePadFloat (*c)(int),
           struct NestedPad (*d)(int)) {
    return f(1, a(3), 2, b(4), c(5), d(6), 7);
}
/* a list that the platform's compiler made: the first arguments are still in registers */
double c_list(double (*cb)(va_list), int n, ...) { va_list v; va_start(v, n); double r = cb(v); va_end(v); return r; }
double c_list_pointer(double (*cb)(va_list *), int n, ...) { va_list v; va_start(v, n); double r = cb(&v); va_end(v); return r; }
struct Mixed { double a; long b; };
static double pass_list(double (*cb)(va_list), int n, ...) { va_list v; va_start(v, n); double r = cb(v); va_end(v); return r; }
double c_list_record(double (*cb)(va_list)) { struct Mixed s = {2.5, 40}; return pass_list(cb, 1, s, 3); }
/* A union of a float and an unnamed bit-field is no floating aggregate to GCC. */
int h_union(union FloatOrPad a, int k) { return a.f * 10 + k; }
union FloatOrPad h_mkunion(int k) { union FloatOrPad r; r.f = k; return r; }
int c_union(int (*f)(union FloatOrPad, int), union FloatOrPad (*m)(int)) { return f(m(4), 2); }
