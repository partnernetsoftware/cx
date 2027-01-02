#pragma cx module cx_rt_jit
#pragma cx export cx_jit_map
#pragma cx export cx_jit_unmap
#pragma cx export cx_jit_protect
#pragma cx export cx_jit_sym
#pragma cx export cx_jit_supported
#pragma cx export cx_jit_wp
#pragma cx export cx_jit_flush
#include <stddef.h>

#if defined(__APPLE__) && defined(__aarch64__)
void *__cxrt_jit_map(void *addr, size_t len, int prot, int flags, int fd, long off);
int __cxrt_jit_unmap(void *addr, size_t len);
int __cxrt_jit_protect(void *addr, size_t len, int prot);
void *__cxrt_jit_sym(void *handle, const char *name);
int __cxrt_jit_supported(void);
void __cxrt_jit_wp(int write_protect);
void __cxrt_jit_flush(void *addr, size_t len);
#endif

void *cx_jit_map(void *addr, size_t len, int prot, int flags, int fd, long off) {
#if defined(__APPLE__) && defined(__aarch64__)
    return __cxrt_jit_map(addr, len, prot, flags, fd, off);
#else
    (void)addr; (void)len; (void)prot; (void)flags; (void)fd; (void)off;
    return 0;
#endif
}

int cx_jit_unmap(void *addr, size_t len) {
#if defined(__APPLE__) && defined(__aarch64__)
    return __cxrt_jit_unmap(addr, len);
#else
    (void)addr; (void)len;
    return -1;
#endif
}

int cx_jit_protect(void *addr, size_t len, int prot) {
#if defined(__APPLE__) && defined(__aarch64__)
    return __cxrt_jit_protect(addr, len, prot);
#else
    (void)addr; (void)len; (void)prot;
    return -1;
#endif
}

void *cx_jit_sym(void *handle, const char *name) {
#if defined(__APPLE__) && defined(__aarch64__)
    return __cxrt_jit_sym(handle, name);
#else
    (void)handle; (void)name;
    return 0;
#endif
}

int cx_jit_supported(void) {
#if defined(__APPLE__) && defined(__aarch64__)
    return __cxrt_jit_supported();
#else
    return 0;
#endif
}

void cx_jit_wp(int write_protect) {
#if defined(__APPLE__) && defined(__aarch64__)
    __cxrt_jit_wp(write_protect);
#else
    (void)write_protect;
#endif
}

void cx_jit_flush(void *addr, size_t len) {
#if defined(__APPLE__) && defined(__aarch64__)
    __cxrt_jit_flush(addr, len);
#else
    (void)addr; (void)len;
#endif
}
