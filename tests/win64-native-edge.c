/* Native Win64 ABI edges of unannotated function pointers (plans/win64-unannotated-fnptr-abi-design.md
 * section 4), run on Windows x86_64 against win64edge.dll (tests/win64-native-edge.asm and
 * tests/win64-native-edge-host.c, built by the reference toolchain).  Expected output on both backends:
 *   home=1 nonvol=1 seh=1
 * home:   an assembly callee overwrites its four home slots and checks stack alignment;
 * nonvol: an assembly caller seeds every MS nonvolatile register around CX callbacks, one of which
 *         catches an exception unwound through another CX callback;
 * seh:    a host __try around a CX callback catches an exception raised below it. */
#include <stdio.h>
#include <string.h>

extern void *LoadLibraryA(const char *);
extern void *GetProcAddress(void *, const char *);

typedef int (*Home4)(int, int, int, int);
typedef int (*Cb)(int);
typedef int (*Seed)(Cb, int, int *);
typedef int (*SehRun)(Cb, int);
typedef void (*SehRaise)(int);

static SehRun seh_run;
static SehRaise seh_raise;

/* enough live integer, double and float values that the callback uses its whole register file */
static int work(int x) {
    double d = x * 1.5, e = d / 3.0 + 0.25;
    float f = (float)x / 4.0f;
    long long a = x, b = (long long)x * 3, c = x ^ 5;
    char buf[32];
    snprintf(buf, sizeof buf, "%d:%d", x, (int)(e * 8));
    return (int)(d + f) + (int)(a + b + c) + (int)strlen(buf);
}

static int raiser(int k) {
    seh_raise(k);
    return 999;
}

static int via_seh(int k) { return seh_run(raiser, k); }

int main(void) {
    void *l = LoadLibraryA("win64edge.dll");
    if (!l) { printf("win64edge.dll not found\n"); return 2; }
    Home4 h = (Home4)GetProcAddress(l, "edge_home");
    Seed s = (Seed)GetProcAddress(l, "edge_seed");
    seh_run = (SehRun)GetProcAddress(l, "seh_run");
    seh_raise = (SehRaise)GetProcAddress(l, "seh_raise");
    if (!h || !s || !seh_run || !seh_raise) { printf("win64edge.dll export missing\n"); return 2; }
    volatile long long guard = 0x5a5a5a5a5a5a5a5aLL;
    int home = h(1, 2, 3, 4) == 10 && h(-5, 6, -7, 8) == 2 && guard == 0x5a5a5a5a5a5a5a5aLL;
    int bad1 = -1, bad2 = -1;
    int r1 = s(work, 9, &bad1), r2 = s(via_seh, 7, &bad2);
    int nonvol = r1 == work(9) && bad1 == 0 && r2 == -7 && bad2 == 0;
    int seh = seh_run(raiser, 3) == -3 && seh_run(work, 2) == work(2);
    printf("home=%d nonvol=%d seh=%d\n", home, nonvol, seh);
    if (!nonvol) printf("nonvolatile mask=%x,%x results=%d,%d\n", bad1, bad2, r1, r2);
    return home && nonvol && seh ? 0 : 1;
}
