/* All six targets, both backends: cx_rmtree_under when the current directory cannot be determined.  The rule "never
 * the cwd or an ancestor of it" cannot be checked then, so the call must be refused (3) with the errno of the
 * failure, and the tree must stay whole.  With a cwd that can be read the same call deletes the tree.
 *   Linux, macOS: the program removes its own current directory.  getcwd then fails with ENOENT, or (macOS default
 *   backend, which asks F_GETPATH) may still name the directory that is gone; resolving that name fails with ENOENT.
 *   Windows does not let a current directory go, so the program points the import slots of its own image that the
 *   guard's getcwd and malloc go through at functions that fail on request: malloc for the path, getcwd itself, and
 *   a path that does not open.  A definition named getcwd would not do: it is the program's own, and the runtime
 *   does not call it.  An image without a malloc import reports that case as not-reached.
 * Prints "RMTREE_UNDER_NOCWD PASS cases=N malloc=tested|not-reached|none" and returns 0, or names the failed case. */

static int g_mode, g_getcwd_calls, g_malloc_calls;
#ifdef _WIN32
#define SEP "\\"
#define TEMP_ENV "TEMP"
#define NATIVE __attribute__((ms_abi))
enum { M_NONE, M_MALLOC, M_GETCWD, M_CANON };
extern void *LoadLibraryA(const char *name);
extern void *GetProcAddress(void *module, const char *name);
typedef void *(NATIVE *ModuleFn)(const char *);
typedef int (NATIVE *ProtectFn)(void *, unsigned long long, unsigned int, unsigned int *);
static ModuleFn g_module;
static ProtectFn g_protect;
static const char k_nowhere[] = "C:\\cx-no-such-directory";
typedef char *(NATIVE *GetcwdFn)(char *, int);
typedef unsigned int (NATIVE *GetDirFn)(unsigned int, unsigned short *);
typedef void *(NATIVE *MallocFn)(unsigned long long);
static GetcwdFn g_getcwd;
static GetDirFn g_getdir;
static MallocFn g_malloc_fn;

/* the C runtime's _getcwd: the default backend */
static char *NATIVE bad_getcwd(char *b, int n) {
    if (g_mode) g_getcwd_calls++;
    if (g_mode == M_GETCWD) { errno = 5; return 0; }
    if (g_mode != M_CANON) return g_getcwd(b, n);
    if (!b || n < (int)sizeof k_nowhere) return 0;
    memcpy(b, k_nowhere, sizeof k_nowhere);
    return b;
}
/* kernel32's GetCurrentDirectoryW: the Tape backend, whose getcwd reports a failure as EIO (5) */
static unsigned int NATIVE bad_getdir(unsigned int cap, unsigned short *w) {
    unsigned int n = sizeof k_nowhere - 1, i;
    /* Count one logical cwd request, not its second call to fill the buffer. */
    if (g_mode && !cap) g_getcwd_calls++;
    if (g_mode == M_GETCWD) return 0;
    if (g_mode != M_CANON) return g_getdir(cap, w);
    if (cap <= n) return n + 1;
    for (i = 0; i <= n; i++) w[i] = (unsigned char)k_nowhere[i];
    return n;
}
static void *NATIVE bad_malloc(unsigned long long n) {
    if (g_mode == M_MALLOC && g_malloc_calls++ == 0) { errno = 12; return 0; }
    return g_malloc_fn(n);
}

static unsigned int u32(const unsigned char *p) {
    return (unsigned int)p[0] | (unsigned int)p[1] << 8 | (unsigned int)p[2] << 16 | (unsigned int)p[3] << 24;
}
/* The import address slot of NAME in this image, or 0. */
static void **slot(const char *name) {
    unsigned char *base = (unsigned char *)g_module(0);
    unsigned char *d;
    if (!base) return 0;
    for (d = base + u32(base + u32(base + 60) + 24 + 112 + 8); u32(d + 12); d += 20) {
        unsigned char *names = base + u32(d);
        void **slots = (void **)(base + u32(d + 16));
        for (int i = 0; u32(names + 8 * i) || u32(names + 8 * i + 4); i++)
            if (!(u32(names + 8 * i + 4) >> 31) && !strcmp((char *)base + u32(names + 8 * i) + 2, name)) return slots + i;
    }
    return 0;
}
/* Point slot AT at FN; the function it held, or 0. */
static void *hook(void **at, void *fn) {
    unsigned int old = 0;
    void *was;
    if (!at || !g_protect(at, sizeof *at, 4, &old)) return 0;
    was = *at;
    *at = fn;
    g_protect(at, sizeof *at, old, &old);
    return was;
}
static int hook_all(void) {
    void *kernel = LoadLibraryA("kernel32.dll");
    void **m, **c, **w;
    if (!kernel) return -1;
    g_module = (ModuleFn)GetProcAddress(kernel, "GetModuleHandleA");
    g_protect = (ProtectFn)GetProcAddress(kernel, "VirtualProtect");
    if (!g_module || !g_protect) return -1;
    m = slot("malloc"); c = slot("_getcwd"); w = slot("GetCurrentDirectoryW");
    /* the saved functions are set before a slot changes: the hooks may run at once */
    if (m) { g_malloc_fn = (MallocFn)*m; if (!hook(m, (void *)bad_malloc)) return -1; }
    if (c) { g_getcwd = (GetcwdFn)*c; if (!hook(c, (void *)bad_getcwd)) return -1; }
    if (w) { g_getdir = (GetDirFn)*w; if (!hook(w, (void *)bad_getdir)) return -1; }
    return c || w ? 0 : -1;
}
#else
#include <sys/stat.h>
#define SEP "/"
#define TEMP_ENV "TMPDIR"
#endif

static char g_root[4096], g_tree[4096], g_sub[4096], g_f1[4096], g_f2[4096];
static int g_cases, g_fail;
static const char *g_malloc = "none";

static int put(const char *p) {
    FILE *f = fopen(p, "wb");
    return f && fputs("keep", f) >= 0 && fclose(f) == 0;
}
static int keeps(const char *p) {
    char b[8];
    FILE *f = fopen(p, "rb");
    size_t n = f ? fread(b, 1, sizeof b, f) : 0;
    if (f) fclose(f);
    return n == 4 && memcmp(b, "keep", 4) == 0;
}
static int plant(void) { return !mkdir(g_tree, 0700) && !mkdir(g_sub, 0700) && put(g_f1) && put(g_f2); }

/* WANT_E 0: errno is not checked */
static void refused(const char *name, int mode, int want_e, int want_getcwd) {
#ifdef _WIN32
    if (mode == M_MALLOC) {
        g_malloc = g_malloc_fn ? "tested" : "not-reached";
        if (!g_malloc_fn) return;
    }
#endif
    g_getcwd_calls = g_malloc_calls = 0;
    errno = 0;
    g_mode = mode;
    int rc = cx_rmtree_under(g_root, g_tree), e = errno, calls = g_getcwd_calls;
    g_mode = 0;
    int whole = keeps(g_f1) && keeps(g_f2);
    g_cases++;
    if (rc != 3 || (want_e && e != want_e) || calls != want_getcwd || !whole) {
        fprintf(stderr, "RMTREE_UNDER_NOCWD FAIL case=%s rc=%d errno=%d getcwd=%d tree=%s\n", name, rc, e, calls, whole ? "whole" : "DAMAGED");
        g_fail = 1;
        if (!whole) { cx_rmtree_under(g_root, g_tree); plant(); }
    }
}

int main(void) {
    char t[4096];
    const char *raw = getenv(TEMP_ENV);
#ifndef _WIN32
    if (!raw || !raw[0]) raw = "/tmp";
#endif
    if (!raw || !realpath(raw, t)) { fprintf(stderr, "RMTREE_UNDER_NOCWD FAIL no canonical temp directory\n"); return 2; }
    snprintf(g_root, sizeof g_root, "%s" SEP "cx-rmu-nocwd-%d", t, (int)getpid());
    snprintf(g_tree, sizeof g_tree, "%s" SEP "tree", g_root);
    snprintf(g_sub, sizeof g_sub, "%s" SEP "sub", g_tree);
    snprintf(g_f1, sizeof g_f1, "%s" SEP "a.txt", g_tree);
    snprintf(g_f2, sizeof g_f2, "%s" SEP "b.txt", g_sub);
    if (mkdir(g_root, 0700) || !plant()) { fprintf(stderr, "RMTREE_UNDER_NOCWD FAIL setup\n"); return 2; }
#ifdef _WIN32
    if (hook_all()) { fprintf(stderr, "RMTREE_UNDER_NOCWD FAIL no import slot to hook\n"); return 2; }
    refused("malloc", M_MALLOC, 12, 0);
    refused("getcwd", M_GETCWD, 5, 1);
    refused("canonical", M_CANON, 0, 1);
#else
    char d[4096];
    snprintf(d, sizeof d, "%s/d", g_root);
    const char *step = mkdir(d, 0700) ? "mkdir" : chdir(d) ? "chdir" : rmdir(d) ? "rmdir" : 0;
    if (step || access(d, 0) == 0) {
        fprintf(stderr, "RMTREE_UNDER_NOCWD FAIL the current directory was not removed: %s errno=%d\n", step ? step : "access", errno);
        return 2;
    }
#ifdef __linux__
    if (getcwd(t, sizeof t)) { fprintf(stderr, "RMTREE_UNDER_NOCWD FAIL getcwd names a removed directory\n"); return 2; }
#endif
    refused("removed-cwd", 0, ENOENT, 0);
    if (chdir("/")) return 2;
#endif
    int rc = cx_rmtree_under(g_root, g_tree);
    g_cases++;
    if (rc != 0 || access(g_tree, 0) == 0) {
        fprintf(stderr, "RMTREE_UNDER_NOCWD FAIL case=readable-cwd rc=%d\n", rc);
        g_fail = 1;
    }
    rmdir(g_root);
    if (g_fail) return 1;
    printf("RMTREE_UNDER_NOCWD PASS cases=%d malloc=%s\n", g_cases, g_malloc);
    return 0;
}
