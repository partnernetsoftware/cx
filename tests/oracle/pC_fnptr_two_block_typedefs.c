#include <stdio.h>

/* Two function-pointer typedefs with different signatures in one block, each
 * initialised through a cast. The second initialiser must not be taken for an
 * aggregate one. On Windows the same is done with ms_abi pointers to system
 * functions, which is how tools/gate_tmp.cx loads its imports. */

static int one(int a) { return a + 1; }
static int two(int a, int b) { return a + b; }

static void plain(void) {
    void *p = (void *)one, *q = (void *)two;
    typedef int (*F)(int);
    typedef int (*G)(int, int);
    F f = (F)p;
    G g = (G)q;
    printf("plain %d %d\n", f(4), g(5, 6));
}

#ifdef _WIN32
static void imported(void) {
    extern void *LoadLibraryA(const char *);
    extern void *GetProcAddress(void *, const char *);
    void *lib = LoadLibraryA("kernel32.dll");
    typedef int (__attribute__((ms_abi)) *Len)(const char *);
    typedef int (__attribute__((ms_abi)) *Scale)(int, int, int);
    Len len = (Len)GetProcAddress(lib, "lstrlenA");
    Scale scale = (Scale)GetProcAddress(lib, "MulDiv");
    printf("imported %d %d\n", len("seven.."), scale(6, 10, 4));
}
#else
static int len7(const char *s) { int n = 0; while (s[n]) n++; return n; }
static int muldiv(int a, int b, int c) { return a * b / c; }
static void imported(void) {
    void *p = (void *)len7, *q = (void *)muldiv;
    typedef int (*Len)(const char *);
    typedef int (*Scale)(int, int, int);
    Len len = (Len)p;
    Scale scale = (Scale)q;
    printf("imported %d %d\n", len("seven.."), scale(6, 10, 4));
}
#endif

int main(void) {
    plain();
    imported();
    return 0;
}
