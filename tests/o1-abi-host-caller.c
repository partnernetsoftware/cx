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
#else
    void *lib = dlopen(argv[1], RTLD_NOW);
    if (!lib) return 3;
    Probe call = (Probe)dlsym(lib, "o1_host_callee");
    Invoke invoke = (Invoke)dlsym(lib, "o1_host_callback");
    VSum vsum = (VSum)dlsym(lib, "o1_host_vsum");
    HostSort sort = (HostSort)dlsym(lib, "o1_host_qsort");
    Echo echo = (Echo)dlsym(lib, "o1_host_echo");
#endif
    if (!call || !invoke || !vsum || !sort || !echo) return 4;
    Probe back = echo(callback);
    printf("out=%d in=%d va=%d qs=%d id=%d", call(-3, 4.5, -5.25f, 6, 7.5, -8, 9.25) == 18.25,
           invoke(callback) == 28.25, vsum(4, 10, 2.5, -3, 0.25) == 9.75, sort(by_key_id) == 1,
           back == callback && back(-13, 14.5, -15.25f, 16, 17.5, -18, 19.25) == 28.25);
    return 0;
}
