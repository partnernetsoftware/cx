#include <stdio.h>
#ifdef _WIN32
#ifdef O1_REFERENCE
#include <windows.h>
#else
extern void *LoadLibraryA(const char *);
extern void *GetProcAddress(void *, const char *);
#endif
#elif defined(O1_REFERENCE)
#include <dlfcn.h>
#else
/* The Linux loader exposes these through libdl (libc on recent glibc). */
extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
enum { RTLD_NOW = 2 };
#endif

typedef double (*Probe)(int, double, float, int, double, int, double);
typedef double (*Invoke)(Probe);
typedef double (*VSum)(int, ...);
struct O1Rec { int key, id; };
typedef int (*O1Cmp)(const void *, const void *);
typedef int (*HostSort)(O1Cmp);
typedef Probe (*Echo)(Probe);
typedef double (*D0)(void);
typedef float (*F0)(void);
D0 o1_dtab[2];
F0 o1_ftab[1];

/* A floating host result through five pointer shapes: a global array element, a sum of two, a
   dereferenced pointer and a cast of void * (double), and the same for float. */
static int floating_results(void *d0, void *f0) {
    int i = 1;
    o1_dtab[0] = (D0)d0; o1_dtab[1] = o1_dtab[0]; o1_ftab[0] = (F0)f0;
    D0 p = o1_dtab[0];
    F0 q = o1_ftab[0];
    double a = o1_dtab[i](), b = o1_dtab[0]() + o1_dtab[1](), c = (*p)(), d = ((D0)d0)();
    float e = o1_ftab[0](), f = (*q)(), h = ((F0)f0)();
    return a == 3.75 && b == 7.5 && c == 3.75 && d == 3.75 && e == 1.25f && f == 1.25f && h == 1.25f;
}

static int by_key_id(const void *a, const void *b) {
    const struct O1Rec *x = a, *y = b;
    if (x->key != y->key) return x->key < y->key ? -1 : 1;
    return x->id < y->id ? -1 : x->id > y->id;
}

static double callback(int a, double b, float c, int d, double e, int f, double g) {
    if (a != -13 || b != 14.5 || c != -15.25f || d != 16 ||
        e != 17.5 || f != -18 || g != 19.25) return -1.0;
    return 28.25;
}

int main(int argc, char **argv) {
    if (argc != 2) return 2;
#ifdef _WIN32
#ifdef O1_REFERENCE
    HMODULE lib = LoadLibraryA(argv[1]);
#else
    void *lib = LoadLibraryA(argv[1]);
#endif
    if (!lib) return 3;
    Probe call = (Probe)GetProcAddress(lib, "o1_host_callee");
    Invoke invoke = (Invoke)GetProcAddress(lib, "o1_host_callback");
    VSum vsum = (VSum)GetProcAddress(lib, "o1_host_vsum");
    HostSort sort = (HostSort)GetProcAddress(lib, "o1_host_qsort");
    Echo echo = (Echo)GetProcAddress(lib, "o1_host_echo");
    void *d0 = (void *)GetProcAddress(lib, "o1_host_d0"), *f0 = (void *)GetProcAddress(lib, "o1_host_f0");
#else
    void *lib = dlopen(argv[1], RTLD_NOW);
    if (!lib) return 3;
    Probe call = (Probe)dlsym(lib, "o1_host_callee");
    Invoke invoke = (Invoke)dlsym(lib, "o1_host_callback");
    VSum vsum = (VSum)dlsym(lib, "o1_host_vsum");
    HostSort sort = (HostSort)dlsym(lib, "o1_host_qsort");
    Echo echo = (Echo)dlsym(lib, "o1_host_echo");
    void *d0 = dlsym(lib, "o1_host_d0"), *f0 = dlsym(lib, "o1_host_f0");
#endif
    if (!call || !invoke || !vsum || !sort || !echo || !d0 || !f0) return 4;
    Probe back = echo(callback);
    printf("out=%d in=%d va=%d qs=%d id=%d fr=%d", call(-3, 4.5, -5.25f, 6, 7.5, -8, 9.25) == 18.25,
           invoke(callback) == 28.25, vsum(4, 10, 2.5, -3, 0.25) == 9.75, sort(by_key_id) == 1,
           back == callback && back(-13, 14.5, -15.25f, 16, 17.5, -18, 19.25) == 28.25, floating_results(d0, f0));
    return 0;
}
