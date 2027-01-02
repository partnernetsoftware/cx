#pragma cx module cx_l0_icache
#pragma cx export cx_jit_icache_sync
#include <stddef.h>

void cx_jit_icache_sync(void *addr, size_t len) {
    __builtin___clear_cache((char *)addr, (char *)addr + len);
}
