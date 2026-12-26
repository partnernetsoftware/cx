/* Preloaded: a C library without __errno_location, as far as dlsym tells. */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <string.h>
void *dlsym(void *library, const char *name) {
    static void *(*real)(void *, const char *);
    if (!real) real = (void *(*)(void *, const char *))dlvsym(RTLD_NEXT, "dlsym",
#ifdef __aarch64__
        "GLIBC_2.17");
#else
        "GLIBC_2.2.5");
#endif
    return strcmp(name, "__errno_location") ? real(library, name) : 0;
}
