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
