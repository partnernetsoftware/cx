/* include/host/unisacc_ffi.h -- host-driver backend for cx-pkgs std/sys/ffi.cx.
   unisacc.com carries its own <unisacc_ffi.h> (the native bridge); gcc_cx and
   clang_cx find this file instead through -idirafter <CX_ROOT>/include/host,
   so std/sys/ffi.cx keeps the unisacc mirror text byte for byte.
   It provides the uffi_* surface the module calls: UFFI_RTLD_DEFAULT,
   uffi_dlopen/dlsym/dlclose/dlerror, uffi_call, uffi_set_bridge_mode and
   uffi_last_error.  On Linux the calls go through the platform libffi: the
   headers and libffi.so must come from the same installation, because ffi_cif
   is sized by the headers at build time; a missing library or symbol is -2.
   Other hosts get stubs (null handles, -ENOSYS). */
#ifndef CX_HOST_UNISACC_FFI_H
#define CX_HOST_UNISACC_FFI_H
#include <errno.h>
#define UFFI_MAX_ARGS 32
#define UFFI_MODE_UNSET 0
#define UFFI_MODE_OFF 1
#define UFFI_MODE_FORCE 2
#define UFFI_MODE_UNKNOWN 3
#ifdef __linux__
#include <dlfcn.h>
#include <ffi.h>
/* glibc and musl define RTLD_DEFAULT as a null handle */
#define UFFI_RTLD_DEFAULT 0L

static void *uffi_lib;
static ffi_status (*uffi_prep)(ffi_cif *, ffi_abi, unsigned, ffi_type *, ffi_type **);
static ffi_status (*uffi_prep_var)(ffi_cif *, ffi_abi, unsigned, unsigned, ffi_type *, ffi_type **);
static void (*uffi_call_fn)(ffi_cif *, void (*)(void), void *, void **);
static ffi_type *uffi_types[8];
static int uffi_mode = UFFI_MODE_UNSET;
static const char *uffi_err;

static void *uffi_dlopen(const char *path, int mode) { return dlopen(path, mode); }
static void *uffi_dlsym(void *handle, const char *name) { return dlsym(handle, name); }
static int uffi_dlclose(void *handle) { return dlclose(handle); }
static char *uffi_dlerror(void) { return dlerror(); }

static int uffi_init(void) {
    int i;
    void *lib;
    if (uffi_lib) return 0;
    lib = uffi_dlopen("libffi.so", RTLD_NOW);
    if (!lib) return -2;
    uffi_prep = (ffi_status (*)(ffi_cif *, ffi_abi, unsigned, ffi_type *, ffi_type **))
        uffi_dlsym(lib, "ffi_prep_cif");
    uffi_prep_var = (ffi_status (*)(ffi_cif *, ffi_abi, unsigned, unsigned, ffi_type *, ffi_type **))
        uffi_dlsym(lib, "ffi_prep_cif_var");
    uffi_call_fn = (void (*)(ffi_cif *, void (*)(void), void *, void **))
        uffi_dlsym(lib, "ffi_call");
    uffi_types[0] = (ffi_type *)uffi_dlsym(lib, "ffi_type_void");
    uffi_types[1] = (ffi_type *)uffi_dlsym(lib, "ffi_type_sint32");
    uffi_types[2] = (ffi_type *)uffi_dlsym(lib, "ffi_type_uint32");
    uffi_types[3] = (ffi_type *)uffi_dlsym(lib, sizeof(long) == 8 ? "ffi_type_sint64" : "ffi_type_sint32");
    uffi_types[4] = (ffi_type *)uffi_dlsym(lib, sizeof(long) == 8 ? "ffi_type_uint64" : "ffi_type_uint32");
    uffi_types[5] = (ffi_type *)uffi_dlsym(lib, "ffi_type_pointer");
    uffi_types[6] = (ffi_type *)uffi_dlsym(lib, "ffi_type_double");
    uffi_types[7] = (ffi_type *)uffi_dlsym(lib, "ffi_type_float");
    for (i = 0; i < 8 && uffi_types[i]; i++) {}
    if (i != 8 || !uffi_prep || !uffi_prep_var || !uffi_call_fn) {
        uffi_dlclose(lib);
        return -2;
    }
    uffi_lib = lib;
    return 0;
}

/* -4 refused bridge mode, -3 bad vector, -2 libffi unavailable, positive
   ffi_status otherwise. Variadic double is allowed (promoted); variadic
   float is refused, matching the native bridge. */
static int uffi_call(void *fn, int ret_kind, int *kinds, void **vals, int n, int nfixed, void *ret) {
    ffi_cif cif;
    ffi_type *types[UFFI_MAX_ARGS];
    ffi_type *rtype;
    int i, st;
    if (!fn || n < 0 || n > UFFI_MAX_ARGS || (n && (!kinds || !vals))) return -3;
    if (ret_kind < 0 || ret_kind > 7) return -3;
    if (ret_kind != 0 && !ret) return -3;
    i = 0;
    while (i < n) {
        if (kinds[i] <= 0 || kinds[i] > 7 || !vals[i]) return -3;
        if (nfixed >= 0 && i >= nfixed && kinds[i] == 7) return -3;
        i++;
    }
    if (nfixed < -1 || nfixed > n) return -3;
    if (uffi_mode == UFFI_MODE_UNKNOWN) return -4;
    if (uffi_mode == UFFI_MODE_FORCE) {
        if (ret_kind == 6 || ret_kind == 7) {
            uffi_err = "bridge: floating-point arguments/results not supported";
            return -4;
        }
        i = 0;
        while (i < n) {
            if (kinds[i] == 6 || kinds[i] == 7) {
                uffi_err = "bridge: floating-point arguments/results not supported";
                return -4;
            }
            i++;
        }
        if (nfixed >= 0 && nfixed < n) { uffi_err = "bridge: variadic calls not supported"; return -4; }
        uffi_err = "bridge: not linked in this build";
        return -4;
    }
    st = uffi_init();
    if (st != 0) { uffi_err = "libffi unavailable"; return st; }
    rtype = uffi_types[ret_kind];
    i = 0;
    while (i < n) { types[i] = uffi_types[kinds[i]]; i++; }
    if (nfixed < 0) {
        st = uffi_prep(&cif, FFI_DEFAULT_ABI, (unsigned)n, rtype, types);
    } else {
        st = uffi_prep_var(&cif, FFI_DEFAULT_ABI, (unsigned)nfixed, (unsigned)n, rtype, types);
    }
    if (st != 0) return st;
    uffi_call_fn(&cif, (void (*)(void))fn, ret, vals);
    return 0;
}

static void uffi_set_bridge_mode(int mode) {
    uffi_mode = mode;
    uffi_err = (mode == UFFI_MODE_UNKNOWN) ? "UNISA_FFI_BRIDGE: unknown value" : 0;
}
static const char *uffi_last_error(void) { return uffi_err ? uffi_err : ""; }
#else
#define UFFI_RTLD_DEFAULT 0L
static void *uffi_dlopen(const char *path, int mode) { (void)path; (void)mode; return 0; }
static void *uffi_dlsym(void *handle, const char *name) { (void)handle; (void)name; return 0; }
static int uffi_dlclose(void *handle) { (void)handle; return -ENOSYS; }
static char *uffi_dlerror(void) { return "host FFI requires Linux and libffi"; }
static int uffi_call(void *fn, int ret_kind, int *kinds, void **vals, int n, int nfixed, void *ret) {
    (void)fn; (void)ret_kind; (void)kinds; (void)vals; (void)n; (void)nfixed; (void)ret;
    return -ENOSYS;
}
static void uffi_set_bridge_mode(int mode) { (void)mode; }
static const char *uffi_last_error(void) { return "host FFI requires Linux and libffi"; }
#endif
#endif
