/* Records of more than 4095 bytes and with unnamed bit-fields by value across the SysV boundary, for tools/check-linux-sysv-boundary.cx: the default
 * back end only.  argv: LIBRARY CASE, prints "CASE 1" when the value is exact. */
#include <stdio.h>
#include <string.h>
#ifdef SB_REFERENCE
#include <dlfcn.h>
#else
extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
enum { RTLD_NOW = 2 };
#endif

struct Large { char c[5000]; int z; };
struct Huge { char c[200000]; int z; };
struct Vast { char c[1100000]; int z; };
typedef struct Huge (*HUGEI)(int);
typedef struct Vast (*VASTI)(int);
typedef int (*IVAST)(int, struct Vast, double);
struct Small { int a, b; };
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
typedef struct FloatPad (*FPADI)(int);
typedef struct FloatPadDouble (*FPDI)(int);
typedef struct DoublePadFloat (*DPFI)(int);
typedef struct NestedPad (*NPADI)(int);
typedef struct DoublePad (*DPADI)(int);
typedef struct PadDouble (*PDI)(int);
typedef int (*CENDS)(IENDS, DPADI, PDI);
typedef int (*CPADS)(IPADS, FPADI, FPDI, DPFI, NPADI);
typedef int (*ILARGE)(int, struct Large);
typedef struct Large (*LARGEI)(int);
typedef int (*CLARGE)(ILARGE, LARGEI);

static int k_large(int k, struct Large p) { return k + p.c[0] * 10 + p.c[4999] * 100 + p.z * 1000; }
static struct Large k_mklarge(int k) { struct Large r = {{0}, k * 2}; r.c[0] = k; r.c[4999] = k + 1; return r; }
static struct Small k_small(int k) { struct Small r = {k, k + 1}; return r; } /* puts the result slots before GUARD */
static int k_pads(int k, struct FloatPad a, double x, struct FloatPadDouble b, struct DoublePadFloat c, struct NestedPad d, int n) {
    return k + a.f * 2 + x * 4 + b.f * 8 + b.d * 16 + c.d * 32 + c.f * 64 + d.f * 128 + d.g * 256 + n * 512;
}
static int k_ends(struct DoublePad a, int k, struct PadDouble b, int n) { return a.d + k * 10 + b.d * 100 + n * 1000; }
static struct DoublePad k_mkdpad(int k) { struct DoublePad r = {k}; return r; }
static struct PadDouble k_mkpd(int k) { struct PadDouble r = {k}; return r; }
static struct FloatPad k_mkfpad(int k) { struct FloatPad r = {k}; return r; }
static struct FloatPadDouble k_mkfpd(int k) { struct FloatPadDouble r = {k, k + 1}; return r; }
static struct DoublePadFloat k_mkdpf(int k) { struct DoublePadFloat r = {k, k + 1}; return r; }
static struct NestedPad k_mknpad(int k) { struct NestedPad r = {k, {k + 1}}; return r; }

static int k_union(union FloatOrPad a, int k) { return a.f * 10 + k; }
static union FloatOrPad k_mkunion(int k) { union FloatOrPad r; r.f = k; return r; }
typedef int (*IU)(union FloatOrPad, int);
typedef union FloatOrPad (*UI)(int);
typedef int (*CU)(IU, UI);

int main(int argc, char **argv) {
    void *lib = argc == 3 ? dlopen(argv[1], RTLD_NOW) : 0;
    if (!lib) return 3;
    int ok = 0;
    if (!strcmp(argv[2], "to-host-large")) ok = ((ILARGE)dlsym(lib, "h_large"))(7, ((LARGEI)dlsym(lib, "h_mklarge"))(3)) == 6437;
    if (!strcmp(argv[2], "to-cx-large")) ok = ((CLARGE)dlsym(lib, "c_large"))(k_large, k_mklarge) == 23519;
    if (!strcmp(argv[2], "to-host-unnamed-bits")) {
        struct FloatPad a = ((FPADI)dlsym(lib, "h_mkfpad"))(3);
        struct FloatPadDouble b = ((FPDI)dlsym(lib, "h_mkfpd"))(4);
        struct DoublePadFloat c = ((DPFI)dlsym(lib, "h_mkdpf"))(5);
        struct NestedPad d = ((NPADI)dlsym(lib, "h_mknpad"))(6);
        ok = ((IPADS)dlsym(lib, "h_pads"))(1, a, 2, b, c, d, 7) == 6815 && a.f == 3 && b.d == 5 && c.f == 6 && d.g == 7;
    }
    if (!strcmp(argv[2], "to-host-unnamed-bits-alone"))
        ok = ((IENDS)dlsym(lib, "h_ends"))(((DPADI)dlsym(lib, "h_mkdpad"))(1), 2, ((PDI)dlsym(lib, "h_mkpd"))(3), 4) == 4321;
    if (!strcmp(argv[2], "to-cx-unnamed-bits-alone")) ok = ((CENDS)dlsym(lib, "c_ends"))(k_ends, k_mkdpad, k_mkpd) == 4321;
    if (!strcmp(argv[2], "to-cx-unnamed-bits"))
        ok = ((CPADS)dlsym(lib, "c_pads"))(k_pads, k_mkfpad, k_mkfpd, k_mkdpf, k_mknpad) == 6815;
    if (!strcmp(argv[2], "to-host-unnamed-bits-union")) ok = ((IU)dlsym(lib, "h_union"))(((UI)dlsym(lib, "h_mkunion"))(3), 1) == 31;
    if (!strcmp(argv[2], "to-cx-unnamed-bits-union")) ok = ((CU)dlsym(lib, "c_union"))(k_union, k_mkunion) == 42;
    if (!strcmp(argv[2], "to-host-huge-result")) {
        static char guard[100000];
        int touched = 0;
        struct Huge h = ((HUGEI)dlsym(lib, "h_mkhuge"))(9);
        ok = h.c[199999] == 9 && h.z == 18 && k_small(4).b == 5;
        for (int i = 0; i < (int)sizeof guard; i++) touched |= guard[i];
        ok = ok && !touched;
    }
    if (!strcmp(argv[2], "to-host-over-1-mib")) {
        VASTI make = (VASTI)dlsym(lib, "h_mkvast");
        ok = ((IVAST)dlsym(lib, "h_vast"))(7, make(3), 2.5) == 6442;
    }
    printf("%s %d\n", argv[2], ok);
    return 0;
}
