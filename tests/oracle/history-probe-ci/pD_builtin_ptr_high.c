/* Historical-syntax variant of ../pD_builtin_ptr_high.c. */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#ifdef __linux__
#include <sys/mman.h>
#elif defined(_WIN32)
#ifdef __UNISA__
void *LoadLibraryA(const char *name);
void *GetProcAddress(void *module, const char *name);
#else
#include <windows.h>
#endif
#else
static char storage[64] = "a/b/c";
#endif

char *cx_oracle_external_pointer(char *p) { return p + 2; }

int main(void) {
#ifdef __linux__
    char *address = (char *)(uintptr_t)0x200000000ULL;
#ifdef __UNISA__
    char *p = (char *)__mmap(address, 4096, 3, 0x100022, -1, 0);
#else
    char *p = mmap(address, 4096, PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
#endif
    if (p != address) return 90;
#elif defined(_WIN32)
    /* The loader calls the helper with the Windows ABI on both architectures. */
    void *module = LoadLibraryA(".\\history-probe-work\\history-high-win.dll");
    if (!module) return 93;
    char **slot = (char **)GetProcAddress(module, "history_high_address");
    if (!slot) return 93;
    char *p = *slot;
    if (!p) return 94;
#else
    char *p = storage;
#endif
    if ((uintptr_t)p <= 0xffffffffULL) return 92;
    memcpy(p, "a/b/c", 6);
    char *last = strrchr(p, '/') + 1;
    char *first = strchr(p, '/') + 1;
    char *middle = strstr(p, "b/") - 1;
    char *copy = strcpy(p + 16, "xy") + 1;
    if (last != p + 4 || first != p + 2 || middle != p + 1 || copy != p + 17) return 3;
    if (memchr(p, '/', 5) != p + 1) return 4;
    char *tail = strrchr(p, '/');
    if (tail[1] != 'c') return 7;
    if (strncmp(p, "z", 1) >= 0) return 8;
    if (cx_oracle_external_pointer(p) + 2 != last ||
        cx_oracle_external_pointer(p) - p != 2 ||
        cx_oracle_external_pointer(p) >= last) return 5;
#ifdef __linux__
#ifdef __UNISA__
    if (__munmap(p, 4096)) return 91;
#else
    if (munmap(p, 4096)) return 91;
#endif
#endif
    puts("high-pointer=ok");
    return 0;
}
