/* Native win/x86_64: host functions taken with GetProcAddress and called through plain (unannotated)
 * function pointers.  Rule W1 (plans/win64-unannotated-fnptr-abi-design.md) makes every pointer call
 * an MS x64 call, so each case must return the host's answer.  One line per case, then a verdict:
 *   WIN_FNPTR_PLAIN case=<name> ok|bad <detail>
 *   WIN_FNPTR_PLAIN PASS|FAIL bad=<n> */
#include <stdio.h>
#include <string.h>

extern void *LoadLibraryA(const char *);
extern void *GetProcAddress(void *, const char *);

typedef int (*Len1)(const char *);
typedef unsigned long long (*Strlen1)(const char *);
typedef int (*Memmove4)(void *, unsigned long long, const void *, unsigned long long);
typedef int (*Convert6)(unsigned int, unsigned int, const char *, int, unsigned short *, int);
typedef double (*Pow2)(double, double);
typedef double (*Ldexp2)(double, int);
typedef double (*Fma3)(double, double, double);
typedef int (*Fcvt6)(char *, unsigned long long, double, int, int *, int *);
typedef int (*Snprintf)(char *, unsigned long long, const char *, ...);

struct Table { Len1 len; Pow2 pow; Fcvt6 fcvt; };

static int bad;

static void report(const char *name, int ok, const char *detail) {
    printf("WIN_FNPTR_PLAIN case=%s %s %s\n", name, ok ? "ok" : "bad", detail);
    if (!ok) bad++;
}

static void *sym(void *lib, const char *name) {
    void *p = lib ? GetProcAddress(lib, name) : 0;
    if (!p) printf("WIN_FNPTR_PLAIN missing %s\n", name);
    return p;
}

/* the pointer reaches the call as a parameter */
static double via_param(Pow2 fn, double a, double b) { return fn(a, b); }

int main(void) {
    void *k32 = LoadLibraryA("kernel32.dll");
    void *ucrt = LoadLibraryA("ucrtbase.dll");
    void *msvcrt = LoadLibraryA("msvcrt.dll");
    char detail[160];

    Len1 len = (Len1)sym(k32, "lstrlenA");
    if (len) { int r = len("hello, host"); snprintf(detail, sizeof detail, "got=%d want=11", r); report("k32-lstrlenA-1", r == 11, detail); }

    Strlen1 slen = (Strlen1)sym(ucrt, "strlen");
    if (slen) { unsigned long long r = slen("abcdefg"); snprintf(detail, sizeof detail, "got=%llu want=7", r); report("ucrt-strlen-1", r == 7, detail); }

    Memmove4 mm = (Memmove4)sym(ucrt, "memmove_s");
    if (mm) {
        char dst[8] = "........", src[4] = {'w', 'x', 'y', 'z'};
        int r = mm(dst + 2, 6, src, 4);
        int ok = r == 0 && !memcmp(dst, "..wxyz..", 8);
        snprintf(detail, sizeof detail, "rc=%d dst=%.8s want=..wxyz..", r, dst);
        report("ucrt-memmove_s-4", ok, detail);
    }

    Convert6 conv = (Convert6)sym(k32, "MultiByteToWideChar");
    if (conv) {
        unsigned short out[4] = {0, 0, 0, 0x5a5a};
        int r = conv(65001, 0, "A\xe2\x82\xac", 4, out, 3);
        int ok = r == 2 && out[0] == 0x41 && out[1] == 0x20ac && out[3] == 0x5a5a;
        snprintf(detail, sizeof detail, "got=%d out=%04x,%04x want=2 0041,20ac", r, out[0], out[1]);
        report("k32-MultiByteToWideChar-6", ok, detail);
    }

    Pow2 pw = (Pow2)sym(ucrt, "pow");
    if (pw) { double r = pw(2.0, 10.0); snprintf(detail, sizeof detail, "got=%.17g want=1024", r); report("ucrt-pow-2d", r == 1024.0, detail); }

    Ldexp2 ld = (Ldexp2)sym(ucrt, "ldexp");
    if (ld) { double r = ld(0.75, 5); snprintf(detail, sizeof detail, "got=%.17g want=24", r); report("ucrt-ldexp-d+i", r == 24.0, detail); }

    Fma3 fm = (Fma3)sym(ucrt, "fma");
    if (fm) { double r = fm(1.5, 4.0, 0.25); snprintf(detail, sizeof detail, "got=%.17g want=6.25", r); report("ucrt-fma-3d", r == 6.25, detail); }

    Fcvt6 fc = (Fcvt6)sym(ucrt, "_fcvt_s");
    if (fc) {
        char buf[32] = {0};
        int dec = -77, sign = -77;
        int r = fc(buf, sizeof buf, 3.14159, 5, &dec, &sign);
        int ok = r == 0 && !strcmp(buf, "314159") && dec == 1 && sign == 0;
        snprintf(detail, sizeof detail, "rc=%d buf=%s dec=%d sign=%d want=0 314159 1 0", r, buf, dec, sign);
        report("ucrt-_fcvt_s-6-d@2", ok, detail);
    }

    Snprintf sp = (Snprintf)sym(msvcrt, "_snprintf");
    if (sp) {
        /* 3 fixed + 6 variadic arguments: both doubles land in stack slots 5 and 7 */
        char buf[64] = {0};
        int r = sp(buf, sizeof buf, "%d %.2f %d %.2f %d %d", 1, 2.5, 3, 4.25, 5, 6);
        int ok = r == 17 && !strcmp(buf, "1 2.50 3 4.25 5 6");
        snprintf(detail, sizeof detail, "rc=%d buf=%s want=17 \"1 2.50 3 4.25 5 6\"", r, buf);
        report("msvcrt-_snprintf-3fixed+6var-d-stack", ok, detail);
        /* the first variadic argument is slot 3: a double there travels in both xmm3 and r9, and the
         * callee reads it from r9 (spilled to its home area) */
        memset(buf, 0, sizeof buf);
        r = sp(buf, sizeof buf, "%.3f|%d|%.2f", 6.125, -9, 0.75);
        ok = r == 13 && !strcmp(buf, "6.125|-9|0.75");
        snprintf(detail, sizeof detail, "rc=%d buf=%s want=13 \"6.125|-9|0.75\"", r, buf);
        report("msvcrt-_snprintf-3fixed+3var-d@3-reg", ok, detail);
    }

    /* other places a plain pointer is called from: a struct member, an array element, a parameter */
    struct Table t = { len, pw, fc };
    if (t.len) { int r = t.len("xyz"); snprintf(detail, sizeof detail, "got=%d want=3", r); report("member-lstrlenA", r == 3, detail); }
    Pow2 arr[2] = { pw, pw };
    if (arr[1]) { double r = arr[1](3.0, 4.0); snprintf(detail, sizeof detail, "got=%.17g want=81", r); report("array-pow", r == 81.0, detail); }
    if (pw) { double r = via_param(pw, 10.0, 3.0); snprintf(detail, sizeof detail, "got=%.17g want=1000", r); report("param-pow", r == 1000.0, detail); }
    if (t.fcvt) {
        char buf[32] = {0};
        int dec = -77, sign = -77;
        int r = t.fcvt(buf, sizeof buf, -2.5, 2, &dec, &sign);
        int ok = r == 0 && !strcmp(buf, "250") && dec == 1 && sign != 0;
        snprintf(detail, sizeof detail, "rc=%d buf=%s dec=%d sign=%d want=0 250 1 !0", r, buf, dec, sign);
        report("member-_fcvt_s-6", ok, detail);
    }

    int missing = !len || !slen || !mm || !conv || !pw || !ld || !fm || !fc || !sp;
    printf("WIN_FNPTR_PLAIN %s bad=%d missing=%d\n", bad || missing ? "FAIL" : "PASS", bad, missing);
    return bad || missing ? 1 : 0;
}
