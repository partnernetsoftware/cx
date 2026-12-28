/* Cross-link only. The compiler uses the same private names without import pragmas. */
void *__cxrt_jit_map(void *, unsigned long, int, int, int, long);
int __cxrt_jit_unmap(void *, unsigned long);
int __cxrt_jit_protect(void *, unsigned long, int);
void *__cxrt_jit_sym(void *, const char *);
int __cxrt_jit_supported(void);
void __cxrt_jit_wp(int);
void __cxrt_jit_flush(void *, unsigned long);

int main(void) {
    void *p = __cxrt_jit_map(0, 4096, 3, 0x1802, -1, 0);
    if (p == (void *)-1) return 1;
    if (__cxrt_jit_supported()) __cxrt_jit_wp(1);
    __cxrt_jit_flush(p, 4096);
    int rc = __cxrt_jit_protect(p, 4096, 5);
    return __cxrt_jit_unmap(p, 4096) || rc || !__cxrt_jit_sym((void *)-2, "getpid");
}
