/* Runs a macOS image that cx wrote on Linux with the same processor: maps its segments, fills its import table with
 * functions of the C library here and calls its entry.  It shows what the program computes, not that macOS takes the
 * image.  Used by tools/check-darwin-run.cx.  Usage: macho-run IMAGE */
#define _GNU_SOURCE
#include <errno.h>
#include <complex.h>
#include <fcntl.h>
#include <math.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>
#include <unistd.h>

static void *thread_self(void) { return 0; }
static void *stack_address(void *t) { (void)t; return (void *)(((uintptr_t)__builtin_frame_address(0) + 65536) & ~4095ul); }
static size_t stack_size(void *t) { (void)t; return 4 << 20; }
static int descriptor_flags(int fd, int command) { return command == 1 ? fcntl(fd, F_GETFD) : -1; }
/* an IPv4 address and the two numeric flags, as macOS writes them */
static int name_info(const unsigned char *at, unsigned size, char *host, unsigned nh, char *port, unsigned np, int flags) {
    struct sockaddr_in a = {AF_INET};
    (void)size;
    memcpy(&a.sin_port, at + 2, 6);
    return getnameinfo((void *)&a, sizeof a, host, nh, port, np, (flags & 2 ? NI_NUMERICHOST : 0) | (flags & 8 ? NI_NUMERICSERV : 0));
}
static int *error_address(void) { return &errno; }

/* A loader with one library, the program itself, which has only malloc. */
static const char *loader_text;
static char loader_program;
static void *loader_open(const char *path, int mode) {
    if (!path && mode & 3) return &loader_program; /* RTLD_LAZY or RTLD_NOW */
    loader_text = "no library";
    return 0;
}
static void *loader_find(void *library, const char *name) {
    if (library == &loader_program && !strcmp(name, "malloc")) return malloc;
    loader_text = "no symbol";
    return 0;
}
static int loader_close(void *library) { return library == &loader_program ? 0 : -1; }
static const char *loader_error(void) { const char *text = loader_text; loader_text = 0; return text; }

/* MAP_ANON is 0x1000 on macOS; MAP_PRIVATE and the protections have one value on both */
static void *darwin_mmap(void *at, size_t n, int prot, int flags, int fd, off_t off) {
    return mmap(at, n, prot, (flags & ~0x1000) | (flags & 0x1000 ? MAP_ANONYMOUS : 0), fd, off);
}

static const struct { const char *name; void *function; } imports[] = {
    {"___error", error_address}, {"_exit", exit}, {"__exit", _exit}, {"_write", write}, {"_read", read}, {"_close", close},
    {"_lseek", lseek}, {"_isatty", isatty}, {"_malloc", malloc}, {"_free", free}, {"_mmap", darwin_mmap}, {"_mprotect", mprotect}, {"_munmap", munmap}, {"_fcntl", descriptor_flags},
    {"_pthread_self", thread_self}, {"_pthread_get_stackaddr_np", stack_address}, {"_pthread_get_stacksize_np", stack_size},
    {"_open", open}, {"_dlopen", loader_open}, {"_dlsym", loader_find}, {"_dlclose", loader_close}, {"_dlerror", loader_error},
    {"_j0", j0}, {"_difftime", difftime}, {"_remquof", remquof}, {"_cabs", cabs}, {"_conj", conj}, {"_conjf", conjf}, {"_lldiv", lldiv},
    {"_getnameinfo", name_info}, {"_getenv", getenv}, {"_inet_ntoa", inet_ntoa},
};
enum { IMPORTS = sizeof imports / sizeof *imports, SEGMENTS = 16 };

static int refuse(const char *what) { fprintf(stderr, "macho-run: %s\n", what); return 97; }

static uint32_t u32(const uint8_t *p) { uint32_t v; memcpy(&v, p, 4); return v; }
static uint64_t u64(const uint8_t *p) { uint64_t v; memcpy(&v, p, 8); return v; }

static uint64_t uleb(const uint8_t **p) {
    uint64_t v = 0;
    int shift = 0;
    do { v |= (uint64_t)(**p & 127) << shift; shift += 7; } while (*(*p)++ & 128);
    return v;
}

int main(int argc, char **argv, char **envp) {
    if (argc < 2) return refuse("usage: macho-run IMAGE");
    int fd = open(argv[1], O_RDONLY);
    long size = fd < 0 ? -1 : lseek(fd, 0, SEEK_END);
    if (size < 32) return refuse("no image");
    const uint8_t *image = mmap(0, (size_t)size, PROT_READ, MAP_PRIVATE, fd, 0), *command = image + 32;
    if (image == MAP_FAILED || u32(image) != 0xfeedfacfu) return refuse("no 64-bit Mach-O image");
    uint64_t start[SEGMENTS], length[SEGMENTS], entry = 0, base = 0;
    uint32_t bind = 0, bind_size = 0;
    int segments = 0;
    for (uint32_t i = 0; i < u32(image + 16); i++, command += u32(command + 4)) {
        uint32_t kind = u32(command);
        if (kind == 0x19) { /* LC_SEGMENT_64 */
            if (segments == SEGMENTS) return refuse("too many segments");
            uint64_t at = start[segments] = u64(command + 24), n = length[segments] = u64(command + 32);
            segments++;
            if (!strcmp((const char *)command + 8, "__PAGEZERO")) { length[segments - 1] = 0; continue; }
            if (!base) base = at;
            if (mmap((void *)at, n, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)at)
                return refuse("a segment has no place");
            memcpy((void *)at, image + u64(command + 40), u64(command + 48));
        }
        if (kind == 0x80000022u) { bind = u32(command + 16); bind_size = u32(command + 20); } /* LC_DYLD_INFO_ONLY */
        if (kind == 0x80000028u) entry = u64(command + 8);                                    /* LC_MAIN */
    }
    const char *name = "";
    uint64_t at = 0;
    for (const uint8_t *p = image + bind, *end = p + bind_size; p < end; ) {
        uint8_t op = *p++;
        void *function = 0;
        switch (op & 0xf0) {
        case 0x00: case 0x10: case 0x50: break;
        case 0x20: uleb(&p); break;
        case 0x40: name = (const char *)p; p += strlen(name) + 1; break;
        case 0x70: at = start[op & 15] + uleb(&p); break;
        case 0x80: at += uleb(&p); break;
        case 0x90:
            for (int i = 0; i < IMPORTS; i++) if (!strcmp(imports[i].name, name)) function = imports[i].function;
            if (!function) fprintf(stderr, "macho-run: no %s here\n", name);
            memcpy((void *)at, &function, 8);
            at += 8;
            break;
        default: return refuse("unknown bind operation");
        }
    }
    for (int i = 0; i < segments; i++) if (length[i]) mprotect((void *)start[i], length[i], PROT_READ | PROT_WRITE | PROT_EXEC);
    if (!base || !entry) return refuse("no entry");
    __builtin___clear_cache((char *)base, (char *)base + entry + 65536);
    /* as macOS starts a program: arguments, environment and the strings of the loader are one vector */
    int variables = 0;
    while (envp[variables]) variables++;
    static char self[16 + 4096] = "executable_path=";
    char **vector = calloc(argc + variables + 4, sizeof *vector), **list = vector + argc, **apple = list + variables + 1;
    if (!vector || !realpath(argv[1], self + 16)) return refuse("no path");
    memcpy(vector, argv + 1, (argc - 1) * sizeof *vector);
    memcpy(list, envp, variables * sizeof *vector);
    apple[0] = self;
    environ = list;
    exit(((int (*)(int, char **, char **, char **))(base + entry))(argc - 1, vector, list, apple));
}
