/* All six targets, both backends: cx_rmtree_under when the current directory cannot be determined.  The rule "never
 * the cwd or an ancestor of it" cannot be checked then, so the call must be refused (3) with the errno of the
 * failure, and the tree must stay whole.  With a cwd that can be read the same call deletes the tree.
 *   Linux, macOS: the program removes its own current directory.  getcwd then fails with ENOENT, or (macOS default
 *   backend, which asks F_GETPATH) may still name the directory that is gone; resolving that name fails with ENOENT.
 *   Windows does not let a current directory go, so the program points the import slots of its own image that the
 *   guard's getcwd and malloc go through at functions that fail on request: malloc for the path, getcwd itself, and
 *   a path that does not open.  A definition named getcwd would not do: it is the program's own, and the runtime
 *   does not call it.  An image without a malloc import reports that case as not-reached.
 *   The same slots stand in for a cwd on a volume without a drive path (a directory mapped into a Hyper-V
 *   container): it is accepted only when it is on another volume than the root and not below it.
 * Prints "RMTREE_UNDER_NOCWD PASS cases=N malloc=tested|not-reached|none" and returns 0, or names the failed case. */

static int g_mode, g_getcwd_calls, g_malloc_calls;
#ifdef _WIN32
#define SEP "\\"
#define TEMP_ENV "TEMP"
#define NATIVE __attribute__((ms_abi))
enum { M_NONE, M_MALLOC, M_GETCWD, M_CANON, M_FINAL_FAILS, M_FINAL_DEVICE, M_FINAL_UNC };
enum { V_SAME, V_OTHER, V_UNKNOWN };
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
typedef unsigned int (NATIVE *FinalFn)(void *, unsigned short *, unsigned int, unsigned int);
typedef int (NATIVE *InfoFn)(void *, unsigned char *);
static FinalFn g_final;
static InfoFn g_info;
static int g_volume; /* what the cwd's volume serial looks like */
static unsigned char g_cwd_id[52]; /* the real GetFileInformationByHandle of the cwd */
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

/* 1 when H is the cwd: the same volume serial and file index */
static int is_cwd(void *h) {
    unsigned char b[52];
    return g_info(h, b) && !memcmp(b + 28, g_cwd_id + 28, 4) && !memcmp(b + 44, g_cwd_id + 44, 8);
}
static unsigned int NATIVE bad_final(void *h, unsigned short *w, unsigned int cap, unsigned int flags) {
    const char *s = g_mode == M_FINAL_UNC ? "\\\\?\\UNC\\host\\share\\d" : "\\\\?\\ContainerMappedDirectories\\d";
    unsigned int n = (unsigned int)strlen(s), i;
    if (g_mode < M_FINAL_FAILS || !is_cwd(h)) return g_final(h, w, cap, flags);
    if (g_mode == M_FINAL_FAILS) return 0;
    if (cap <= n) return n + 1;
    for (i = 0; i <= n; i++) w[i] = (unsigned char)s[i];
    return n;
}
static int NATIVE bad_info(void *h, unsigned char *b) {
    int ok = g_info(h, b);
    if (g_mode < M_FINAL_FAILS || g_volume == V_SAME || !is_cwd(h)) return ok;
    b[28] ^= 0xff; /* also when the call fails: a guard that ignored the failure would see another volume */
    return g_volume == V_UNKNOWN ? 0 : ok;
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
    void **m, **c, **w, **f, **i;
    if (!kernel) return -1;
    g_module = (ModuleFn)GetProcAddress(kernel, "GetModuleHandleA");
    g_protect = (ProtectFn)GetProcAddress(kernel, "VirtualProtect");
    if (!g_module || !g_protect) return -1;
    m = slot("malloc"); c = slot("_getcwd"); w = slot("GetCurrentDirectoryW");
    f = slot("GetFinalPathNameByHandleW"); i = slot("GetFileInformationByHandle");
    if (!f || !i) return -1;
    /* the saved functions are set before a slot changes: the hooks may run at once */
    if (m) { g_malloc_fn = (MallocFn)*m; if (!hook(m, (void *)bad_malloc)) return -1; }
    if (c) { g_getcwd = (GetcwdFn)*c; if (!hook(c, (void *)bad_getcwd)) return -1; }
    if (w) { g_getdir = (GetDirFn)*w; if (!hook(w, (void *)bad_getdir)) return -1; }
    g_final = (FinalFn)*f; if (!hook(f, (void *)bad_final)) return -1;
    g_info = (InfoFn)*i; if (!hook(i, (void *)bad_info)) return -1;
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

#ifdef _WIN32
extern void *CreateFileW(const unsigned short *, unsigned int, unsigned int, void *, unsigned int, unsigned int, void *);
extern int CloseHandle(void *);
/* make D the cwd and remember which object it is; 1, or 0 */
static int enter(const char *d) {
    unsigned short w[4096];
    void *h;
    int ok, i = 0;
    if (chdir(d)) return 0;
    do w[i] = (unsigned char)d[i]; while (d[i++]);
    h = CreateFileW(w, 0x80, 7, 0, 3, 0x02000000, 0);
    if (h == (void *)(long long)-1) return 0;
    ok = g_info(h, g_cwd_id);
    CloseHandle(h);
    return ok;
}
/* the cwd has no drive path but is on another volume: the tree is deleted */
static void accepted(const char *name, int mode) {
    g_volume = V_OTHER;
    g_mode = mode;
    int rc = cx_rmtree_under(g_root, g_tree);
    g_mode = 0;
    g_cases++;
    if (rc != 0 || access(g_tree, 0) == 0) {
        fprintf(stderr, "RMTREE_UNDER_NOCWD FAIL case=%s rc=%d\n", name, rc);
        g_fail = 1;
        cx_rmtree_under(g_root, g_tree);
    }
    if (!plant()) { fprintf(stderr, "RMTREE_UNDER_NOCWD FAIL case=%s setup\n", name); g_fail = 1; }
}
#endif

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
    char in[4096], away[4096];
    /* AWAY is the cwd and nothing else: not the temp directory, whose final path the rules also read */
    snprintf(in, sizeof in, "%s\\in", g_root);
    snprintf(away, sizeof away, "%s-cwd", g_root);
    if (mkdir(in, 0700) || mkdir(away, 0700) || !enter(away)) { fprintf(stderr, "RMTREE_UNDER_NOCWD FAIL cwd setup\n"); return 2; }
    g_volume = V_SAME;
    refused("no-drive-path-same-volume", M_FINAL_FAILS, 0, 1);
    refused("device-path-same-volume", M_FINAL_DEVICE, 0, 1);
    g_volume = V_UNKNOWN;
    refused("no-drive-path-unknown-volume", M_FINAL_FAILS, 0, 1);
    g_volume = V_OTHER;
    refused("unc-other-volume", M_FINAL_UNC, 0, 1);
    accepted("no-drive-path-other-volume", M_FINAL_FAILS);
    accepted("device-path-other-volume", M_FINAL_DEVICE);
    if (!enter(in)) { fprintf(stderr, "RMTREE_UNDER_NOCWD FAIL cwd setup\n"); return 2; }
    refused("no-drive-path-below-root", M_FINAL_FAILS, 0, 1);
    if (chdir(t) || rmdir(in) || rmdir(away)) { fprintf(stderr, "RMTREE_UNDER_NOCWD FAIL cwd setup\n"); return 2; }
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
