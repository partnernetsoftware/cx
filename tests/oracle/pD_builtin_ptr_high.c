#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#ifdef __linux__
#include <sys/mman.h>
#endif

#ifndef __linux__
static char storage[64];
#endif

char *cx_oracle_external_pointer(char *p);

int main(void) {
#ifdef __linux__
    char *address = (char *)(uintptr_t)0x200000000ULL;
#ifdef __UNISA__
    /* Raw Linux mmap: PROT_READ|PROT_WRITE, PRIVATE|ANONYMOUS|FIXED_NOREPLACE. */
    char *p = (char *)__mmap(address, 4096, 3, 0x100022, -1, 0);
#else
    char *p = mmap(address, 4096, PROT_READ | PROT_WRITE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
#endif
    if (p != address) return 1;
#else
    char *p = storage;
#endif
    if ((uintptr_t)p <= 0xffffffffULL) return 2;
    memcpy(p, "a/b/c", 6);
    char *last = strrchr(p, '/') + 1;
    char *first = strchr(p, '/') + 1;
    char *middle = strstr(p, "b/") - 1;
    char *copy = strcpy(p + 16, "xy") + 1;
    if (last != p + 4 || first != p + 2 || middle != p + 1 || copy != p + 17) return 3;
    if (memchr(p, '/', 5) != p + 1) return 4;
    if (strrchr(p, '/')[1] != 'c') return 7;
    if (strncmp(p, "z", 1) >= 0) return 8;
    if (cx_oracle_external_pointer(p) + 2 != last ||
        cx_oracle_external_pointer(p) - p != 2 ||
        cx_oracle_external_pointer(p) >= last) return 5;
#ifdef __linux__
#ifdef __UNISA__
    if (__munmap(p, 4096)) return 6;
#else
    if (munmap(p, 4096)) return 6;
#endif
#endif
    puts("high-pointer=ok");
    return 0;
}

char *cx_oracle_external_pointer(char *p) { return p + 2; }
