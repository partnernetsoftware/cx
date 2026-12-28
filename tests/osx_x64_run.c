/* Run a program of cx for osx/x86_64 on Linux x86_64: osx_x64_run PROGRAM.  Maps the segments and binds the imports
 * below to the C library of the host, which has the same calling convention.  A system call of macOS does not
 * work, so the program writes and exits through imports.  It shows how arguments are passed; it is no substitute
 * for macOS.  Exit status: the program's; 97 for an import it does not have, 98 for a file it cannot load. */
#define _GNU_SOURCE
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

static int *error_location(void) { return &errno; }
static void *thread_self(void) { return 0; }
static void *stack_address(void *t) { (void)t; return (char *)__builtin_frame_address(0) + 65536; }
static size_t stack_size(void *t) { (void)t; return 4u << 20; }

static const struct { const char *name; void *function; } imports[] = {
    {"___error", error_location}, {"_fopen", fopen}, {"_fclose", fclose}, {"_fgets", fgets}, {"_fputs", fputs},
    {"_fprintf", fprintf}, {"_vfprintf", vfprintf}, {"_dprintf", dprintf}, {"_vdprintf", vdprintf}, {"_exit", exit},
    {"__exit", _exit}, {"_write", write}, {"_malloc", malloc}, {"_free", free}, {"_mmap", mmap}, {"_munmap", munmap},
    {"_remove", remove}, {"_strtod", strtod}, {"_fwrite", fwrite}, {"_isatty", isatty}, {"_read", read}, {"_close", close}, {"_lseek", lseek},
    {"_pthread_self", thread_self}, {"_pthread_get_stackaddr_np", stack_address}, {"_pthread_get_stacksize_np", stack_size},
};

static uint64_t uleb(const unsigned char **p) {
    uint64_t v = 0;
    int shift = 0;
    do { v |= (uint64_t)(**p & 127) << shift; shift += 7; } while (*(*p)++ & 128);
    return v;
}

static uint32_t rd32(const unsigned char *p) { uint32_t v; memcpy(&v, p, 4); return v; }
static uint64_t rd64(const unsigned char *p) { uint64_t v; memcpy(&v, p, 8); return v; }

int main(int argc, char **argv) {
    FILE *f = argc == 2 ? fopen(argv[1], "rb") : 0;
    static unsigned char image[4 << 20];
    size_t len = f ? fread(image, 1, sizeof image, f) : 0;
    if (len < 32 || len == sizeof image || rd32(image) != 0xfeedfacfu) return 98;
    fclose(f);
    uint64_t start[16] = {0}, size[16] = {0}, base = 0, entry = 0;
    uint32_t bind = 0, bind_size = 0;
    int n = 0;
    const unsigned char *p = image + 32;
    for (uint32_t i = rd32(image + 16); i; i--, p += rd32(p + 4)) {
        uint32_t cmd = rd32(p);
        if (cmd == 0x19) { /* LC_SEGMENT_64 */
            if (n == 16) return 98;
            start[n] = rd64(p + 24);
            size[n++] = rd64(p + 32);
            if (!strcmp((const char *)p + 8, "__PAGEZERO") || !size[n - 1]) continue;
            if (!base) base = start[n - 1];
            void *at = (void *)(uintptr_t)start[n - 1];
            if (mmap(at, size[n - 1], PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE,
                     -1, 0) != at) return 98;
            memcpy(at, image + rd64(p + 40), rd64(p + 48));
        } else if (cmd == 0x80000022u) { /* LC_DYLD_INFO_ONLY */
            bind = rd32(p + 16);
            bind_size = rd32(p + 20);
        } else if (cmd == 0x80000028u) entry = rd64(p + 8); /* LC_MAIN */
    }
    if (!base || !entry) return 98;
    const char *name = "";
    uint64_t at = 0;
    for (const unsigned char *q = image + bind, *end = q + bind_size; q < end;) {
        int op = *q++;
        switch (op & 0xf0) {
        case 0x00: case 0x10: case 0x50: break;
        case 0x20: uleb(&q); break;
        case 0x40: name = (const char *)q; q += strlen(name) + 1; break;
        case 0x70: at = start[op & 15] + uleb(&q); break;
        case 0x80: at += uleb(&q); break;
        case 0x90: {
            void *function = 0;
            for (size_t i = 0; i < sizeof imports / sizeof *imports; i++)
                if (!strcmp(imports[i].name, name)) function = imports[i].function;
            if (!function) {
                fprintf(stderr, "osx_x64_run: no import %s\n", name);
                return 97;
            }
            *(void **)(uintptr_t)at = function;
            at += 8;
            break;
        }
        default: return 98;
        }
    }
    int (*program)(int, char **, char **) = (int (*)(int, char **, char **))(uintptr_t)(base + entry);
    char *none[] = {argv[1], 0};
    return program(1, none, none + 1);
}
