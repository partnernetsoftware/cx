/* CX half of tools/check-linux-sysv-boundary.cx (plans/linux-strict-host-interop.md): loads the host
 * library built from tests/linux-sysv-boundary-lib.c and crosses the SysV boundary in both directions
 * with floating, mixed, variadic and small-struct shapes.  One line per case, "<case> 1" when the value
 * is exact; one case per run (argv: LIBRARY CASE), so a crash names its case.  The native reference
 * compiler builds the same file with -DSB_REFERENCE as the oracle.
 * hc3-* are the three regressions found while bringing up S3 (a float argument to the host; a host
 * calling a CX double callback; a host calling a CX float callback).  A variadic CX callback is refused at
 * compile time (tests/linux-sysv-boundary-variadic.c). */
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#ifdef SB_REFERENCE
#include <dlfcn.h>
#else
extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
extern int dlclose(void *);
enum { RTLD_NOW = 2 };
#endif

struct F2 { float a, b; };
struct FI { float a; int b; };
struct BitF { int a : 5; unsigned b : 9; int c; };
struct BitD { int a : 5; double d; };
struct IB { int a : 3; int b : 20; };
struct BD { double d; int x : 5; };
struct WideBits { unsigned a : 7; long long b : 40; int c : 9; };
struct FloatBits { float f; int x : 9; int y; };
struct __attribute__((packed)) PackedBits { char c; int x : 30; long long y : 33; };
typedef double (*DIBBD)(struct IB, struct BD);
typedef struct BD (*BDIB)(struct IB);
typedef long long (*LWIDE)(int, struct WideBits, int);
typedef double (*DFLOATB)(struct FloatBits);
typedef long long (*LPACKED)(struct PackedBits);
typedef double (*CIBBD)(DIBBD);
typedef long long (*CPACKED)(LPACKED);
struct Flex { int n; int f[]; };
struct Page { char c[1500]; int z; };
typedef int (*IBITS)(int, struct BitF, struct BitD);
typedef struct BitF (*BITFI)(int);
typedef struct BitD (*BITDI)(int);
typedef int (*IFLEX)(int, struct Flex);
typedef struct Flex (*FLEXI)(int);
typedef int (*IPAGE)(int, struct Page);
typedef struct Page (*PAGEI)(int);
typedef int (*CBITS)(IBITS);
typedef int (*CMKBITS)(BITFI, BITDI);
typedef int (*CFLEX)(IFLEX, FLEXI);
typedef int (*CPAGE)(IPAGE, PAGEI);
#ifdef __x86_64__ /* a 16-byte aligned record has no arm64 host shape */
struct Pad16 { __attribute__((aligned(16))) int a; };
struct Mem16 { __attribute__((aligned(16))) int a; int b[5]; };
typedef int (*IPAD16)(int, struct Pad16, int, int, int, int, int, struct Mem16);
typedef int (*CPAD16)(IPAD16);
static int k_pad16(int a, struct Pad16 x, int b, int c, int d, int e, int f, struct Mem16 m) {
    return a + x.a * 2 + b * 3 + c * 4 + d * 5 + e * 6 + f * 7 + m.a * 100 + m.b[4] * 1000;
}
#endif

typedef double (*DF)(float);
typedef double (*DDD)(double, double);
typedef double (*DMIX)(int, float, double, int, float);
typedef float (*FF)(float);
typedef double (*DVA)(int, ...);
typedef double (*DF2)(struct F2);
typedef struct F2 (*F2FF)(float, float);
typedef double (*DFI)(struct FI);
typedef struct FI (*FIFI)(float, int);
typedef double (*DD)(double);
typedef double (*CDD)(DD);
typedef double (*CDF)(DF);
typedef double (*CMIX)(DMIX);
typedef float (*CFF)(FF);
typedef double (*CF2)(DF2);
typedef double (*CMF2)(F2FF);
typedef double (*CFI)(DFI);
typedef double (*CMFI)(FIFI);
typedef int (*IDIRTY)(_Bool, unsigned char, short, int);
typedef int (*CDIRTY)(IDIRTY);
typedef int (*INARROW)(signed char, unsigned char, short, unsigned short);
typedef int (*INARROWS)(int, int, int, int, int, int, short, unsigned char);
struct Ops { int id; INARROW narrow; };
typedef double (*CLIST)(double (*)(va_list), int, ...);
typedef double (*CLISTP)(double (*)(va_list *), int, ...);
typedef double (*CLISTR)(double (*)(va_list));
/* seven general and nine floating arguments: one of each kind is past the registers */
#define LIST 1, 1.5, -2, 2.5, 3, 3.5, 4, 4.5, 5, 5.5, 6, 6.5, 7, 7.5, 8.5, 9.5

static double k_d(double a) { return a * 3; }
static double k_f(float a) { return a * 3; }
static double k_mix(int a, float b, double c, int d, float e) { return a + b * 2 + c * 4 + d * 8 + e * 16; }
static float k_rf(float a) { return a + 0.5f; }
static double k_f2(struct F2 s) { return s.a * 10 + s.b; }
static struct F2 k_mkf2(float a, float b) { struct F2 r = {a * 2, b * 2}; return r; }
static double k_fi(struct FI s) { return s.a * 10 + s.b; }
static struct FI k_mkfi(float a, int b) { struct FI r = {a * 2, b * 2}; return r; }
static int k_dirty(_Bool b, unsigned char c, short s, int i) { return b * 1000 + (7 == c) * 100 + (s == -2) * 10 + (5 == i); }

static int k_bits(int k, struct BitF f, struct BitD d) { return k + f.a * 1000 + f.b + f.c * 10 + d.a * 100 + (int)(d.d * 4); }
static struct BitF k_mkbitf(int k) { struct BitF r = {-k, k * 100, k * 7}; return r; }
static struct BitD k_mkbitd(int k) { struct BitD r = {-k, k + 0.5}; return r; }
static double k_ibbd(struct IB i, struct BD d) { return i.a * 1000 + i.b + d.d * 2 + d.x * 100; }
static long long k_packedbits(struct PackedBits p) { return p.c + p.x + p.y; }
static int k_flex(int k, struct Flex x) { return k * 10 + x.n; }
static struct Flex k_mkflex(int k) { struct Flex r = {k * 3}; return r; }
static int k_page(int k, struct Page p) { return k + p.c[0] * 10 + p.c[1499] * 100 + p.z * 1000; }
static struct Page k_mkpage(int k) { struct Page r = {{0}, k * 2}; r.c[0] = k; r.c[1499] = k + 1; return r; }
#ifndef SB_NO_HOST_LIST
static void *(*const k_open)(const char *, int) = dlopen;
static double k_list(va_list ap) {
    double s = 0;
    for (int i = 0; i < 7; i++) { s = s * 3 + va_arg(ap, int); s = s * 3 + va_arg(ap, double); }
    s = s * 3 + va_arg(ap, double);
    return s * 3 + va_arg(ap, double);
}
struct Mixed { double a; long b; };
static double k_list_record(va_list ap) { struct Mixed s = va_arg(ap, struct Mixed); return s.a + s.b + va_arg(ap, int); }

/* a copy starts where the list is; the list moves for the caller */
static double k_list_pointer(va_list *ap) {
    va_list copy;
    va_copy(copy, *ap);
    int first = va_arg(*ap, int);
    double second = va_arg(*ap, double);
    double all = k_list(copy);
    va_end(copy);
    return first == 1 && second == 1.5 && va_arg(*ap, int) == -2 ? all : 0;
}
#endif

static double k_va(int n, ...) {
    va_list ap;
    double s = 0;
    va_start(ap, n);
    for (int i = 0; i < n; i++) s = s * 10 + (i & 1 ? va_arg(ap, double) : va_arg(ap, int));
    va_end(ap);
    return s;
}

/* File-scope pointers with external linkage to functions without it. */
DMIX g_mix = k_mix;
double (*g_triple)(double) = k_d;

static void *lib;
static void *sym(const char *name) { return dlsym(lib, name); }

static const char *want;
static int is(const char *name) { return !strcmp(want, name); }

/* argv: LIBRARY CASE; runs one case so a crash names it */
int main(int argc, char **argv) {
    if (argc != 3) return 2;
    lib = dlopen(argv[1], RTLD_NOW);
    if (!lib) return 3;
    want = argv[2];
    struct F2 f2 = {1.5f, 2.5f}, mf2;
    struct FI fi = {1.5f, 7}, mfi;
    int ok = -1;
    if (is("hc3-float-arg")) { ok = ((DF)sym("h_f"))(2.5f) == 5.0; }
    if (is("to-host-double")) { ok = ((DDD)sym("h_dd"))(1.5, 0.25) == 6.25; }
    if (is("to-host-mixed")) { ok = ((DMIX)sym("h_mix"))(1, 2.5f, 3.25, 4, 5.5f) == 139.0; }
    if (is("to-host-float-result")) { ok = ((FF)sym("h_rf"))(1.5f) == 1.75f; }
    if (is("to-host-variadic-double")) { ok = ((DVA)sym("h_va"))(3, 1.5, 2.25, 4.0) == 14.5; }
    if (is("to-host-variadic-mixed")) { ok = ((DVA)sym("h_vmix"))(4, 10, 2.5, -3, 0.25) == 84.25; }
    if (is("to-host-struct-f2")) { ok = ((DF2)sym("h_f2"))(f2) == 17.5; }
    if (is("to-host-struct-f2-result")) { mf2 = ((F2FF)sym("h_mkf2"))(1.5f, 2.5f); ok = mf2.a == 3.0f && mf2.b == 5.0f; }
    if (is("to-host-struct-fi")) { ok = ((DFI)sym("h_fi"))(fi) == 22.0; }
    if (is("to-host-struct-fi-result")) { mfi = ((FIFI)sym("h_mkfi"))(1.5f, 7); ok = mfi.a == 3.0f && mfi.b == 14; }
    if (is("hc3-callback-double")) { CDD cd = (CDD)sym("c_d"); ok = cd(k_d) == 4.5; }
    if (is("hc3-callback-float")) { CDF cf = (CDF)sym("c_f"); ok = cf(k_f) == 4.5; }
    if (is("to-cx-mixed")) { CMIX cmix = (CMIX)sym("c_mix"); ok = cmix(k_mix) == 139.0; }
    if (is("to-cx-file-scope")) {
        CMIX cmix = (CMIX)sym("c_mix");
        CDD cd = (CDD)sym("c_d");
        DMIX local = k_mix;
        ok = cmix(g_mix) == 139.0 && cd(g_triple) == 4.5 && g_mix == local && g_mix(1, 2.5f, 3.25, 4, 5.5f) == 139.0;
    }
    if (is("to-cx-library-math")) { /* the names have different lengths, and sqrt is an instruction */
        CDD cd = (CDD)sym("c_d");
        double (*cdd)(double (*)(double, double)) = (double (*)(double (*)(double, double)))sym("c_dd");
        volatile double x = 1.5, y = 2.0;
        ok = cd(sin) == sin(x) && cd(exp) == exp(x) && cd(log10) == log10(x) && cd(floor) == 1.0 && cd(round) == 2.0 &&
             cdd(pow) == pow(x, y) && cd(sqrt) == sqrt(x);
    }
    if (is("to-cx-float-result")) { CFF crf = (CFF)sym("c_rf"); ok = crf(k_rf) == 3.0f; }
    if (is("to-cx-struct-f2")) { CF2 cf2 = (CF2)sym("c_f2"); ok = cf2(k_f2) == 17.5; }
    if (is("to-cx-struct-f2-result")) { CMF2 cmf2 = (CMF2)sym("c_mkf2"); ok = cmf2(k_mkf2) == 35.0; }
    if (is("to-cx-struct-fi")) { CFI cfi = (CFI)sym("c_fi"); ok = cfi(k_fi) == 22.0; }
    if (is("to-cx-struct-fi-result")) { CMFI cmfi = (CMFI)sym("c_mkfi"); ok = cmfi(k_mkfi) == 44.0; }
    if (is("to-cx-dirty-registers")) { CDIRTY cdirty = (CDIRTY)sym("c_dirty"); ok = cdirty(k_dirty) == 1111111; }
    /* 74565 is 0x12345: 69 as a char, 9029 as a short; -70000 is -112, 144, -4464 and 61072 */
    volatile int wide = 74565, neg = -70000;
    if (is("to-host-narrow")) {
        INARROW p = (INARROW)sym("h_narrow");
        ok = p(wide, wide, wide, wide) == 108624 && p(neg, neg, neg, neg) == 405504;
    }
    if (is("to-host-narrow-member")) {
        struct Ops ops = {1, (INARROW)sym("h_narrow")}, *q = &ops;
        INARROW table[2] = {ops.narrow, ops.narrow};
        ok = ops.narrow(wide, neg, wide, neg) == 473150 && q->narrow(neg, wide, neg, wide) == 40978 &&
             table[1](wide + 1, wide, wide, wide) == 108625;
    }
    if (is("to-host-narrow-cast")) {
        ok = ((INARROW)sym("h_narrow"))(wide * 3, neg - 1, wide * 2.0, neg) == 518174;
    }
    if (is("to-host-narrow-stack")) {
        INARROWS p = (INARROWS)sym("h_narrow_stack");
        ok = p(1, 2, 3, 4, 5, 6, wide, wide) == 9236 && p(1, 2, 3, 4, 5, 6, neg, neg) == -4032;
    }
    if (is("to-host-bit-fields")) {
        struct BitF bf = ((BITFI)sym("h_mkbitf"))(3);
        struct BitD bd = ((BITDI)sym("h_mkbitd"))(2);
        ok = bf.a == -3 && bf.b == 300 && bf.c == 21 && bd.a == -2 && bd.d == 2.5 &&
             ((IBITS)sym("h_bits"))(5, bf, bd) == -2675;
    }
    if (is("to-cx-bit-fields")) {
        ok = ((CBITS)sym("c_bits"))(k_bits) == -2675 && ((CMKBITS)sym("c_mkbits"))(k_mkbitf, k_mkbitd) == -2675;
    }
    struct IB ib = {-3, 77};
    struct BD bd = {1.5, 9}, mbd;
    if (is("to-host-struct-bits")) { ok = ((DIBBD)sym("h_ibbd"))(ib, bd) == -2020.0; }
    if (is("to-host-struct-bits-result")) { mbd = ((BDIB)sym("h_mkibbd"))(ib); ok = mbd.d == 38.5 && mbd.x == -3; }
    if (is("to-cx-struct-bits")) { ok = ((CIBBD)sym("c_ibbd"))(k_ibbd) == -2020.0; }
    if (is("to-host-mixed-bits")) {
        struct WideBits wb = {99, -123456789012LL, -200};
        struct FloatBits fb = {1.5f, -200, 7};
        ok = ((LWIDE)sym("h_widebits"))(1, wb, 2) == -123456789110LL && ((DFLOATB)sym("h_floatbits"))(fb) == -191.5;
    }
    if (is("to-host-packed-bits")) {
        struct PackedBits pb = {3, -400000000, 3000000000LL};
        ok = ((LPACKED)sym("h_packedbits"))(pb) == 2600000003LL;
    }
    if (is("to-cx-packed-bits")) { ok = ((CPACKED)sym("c_packedbits"))(k_packedbits) == 2600000003LL; }
    if (is("to-host-flexible-array")) { ok = ((IFLEX)sym("h_flex"))(4, ((FLEXI)sym("h_mkflex"))(2)) == 46; }
    if (is("to-cx-flexible-array")) { ok = ((CFLEX)sym("c_flex"))(k_flex, k_mkflex) == 4615; }
    if (is("to-host-over-1024-bytes")) { ok = ((IPAGE)sym("h_page"))(7, ((PAGEI)sym("h_mkpage"))(3)) == 6437; }
    if (is("to-cx-over-1024-bytes")) { ok = ((CPAGE)sym("c_page"))(k_page, k_mkpage) == 23519; }
#ifdef __x86_64__
    struct Pad16 pad = {2};
    struct Mem16 mem = {8, {0, 0, 0, 0, 9}};
    if (is("to-host-aligned-16")) { ok = ((IPAD16)sym("h_pad16"))(1, pad, 3, 4, 5, 6, 7, mem) == 9940; }
    if (is("to-cx-aligned-16")) { ok = ((CPAD16)sym("c_pad16"))(k_pad16) == 9940; }
#else
    if (is("to-host-aligned-16") || is("to-cx-aligned-16")) ok = 1;
#endif
    if (is("cx-variadic-pointer")) { DVA va = k_va; ok = va(6, 1, 2.0, 3, 4.0, 5, 6.0) == 123456.0; }
#ifndef SB_NO_HOST_LIST
    if (is("to-cx-list") || is("to-cx-list-pointer")) {
        double r = want[10] ? ((CLISTP)sym("c_list_pointer"))(k_list_pointer, 1, LIST) : ((CLIST)sym("c_list"))(k_list, 1, LIST);
        ok = r == 20526906.5;
    }
    if (is("to-cx-list-record")) { CLISTR p = (CLISTR)sym("c_list_record"); ok = p(k_list_record) == 45.5; }
    if (is("loader-values")) { /* the loader itself, as values */
        int (*shut)(void *) = dlclose;
        void *(*find)(void *, const char *) = dlsym, *h = k_open(argv[1], RTLD_NOW);
        ok = h && ((DF)find(h, "h_f"))(2.5f) == 5.0 && !find(h, "no_such_name") && k_open == dlopen && !shut(h);
    }
#endif
    if (is("to-host-shadowing-name")) { double k_va = 1.5; ok = ((DDD)sym("h_dd"))(k_va, 0.25) == 6.25; }
    if (ok < 0) return 4;
    printf("%s %d\n", want, ok);
    return 0;
}
