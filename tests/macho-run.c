/* Runs a macOS image that cx wrote on Linux with the same processor: maps its segments, fills its import table with
 * functions of the C library here and calls its entry.  It shows what the program computes, not that macOS takes the
 * image.  Used by tools/check-darwin-run.cx, tools/check-execl-varargs.cx and
 * tools/check-arm64-sym-parity.cx.  Usage: macho-run IMAGE */
#define _GNU_SOURCE
#if defined(REFERENCE_SIGNATURES) || defined(REFERENCE_RECORDS)
/* Linux cx has no libSystem import namespace. Resolve those declarations against
 * the native libraries, keeping the actual test and its indirect calls intact. */
#include <dlfcn.h>
#include <stdlib.h>
static void *native(const char *library, const char *name) {
    void *handle = dlopen(library, RTLD_NOW);
    void *fn = handle ? dlsym(handle, name) : 0;
    if (!fn) exit(97);
    return fn;
}
#ifdef REFERENCE_SIGNATURES
#include "tape/library_signatures.c"
typedef Complex Dc;
typedef Pair Ll;
double j0(double x) { return ((double (*)(double))native("libm.so.6", "j0"))(x); }
float remquof(float x, float y, int *q) { return ((float (*)(float, float, int *))native("libm.so.6", "remquof"))(x, y, q); }
char *inet_ntoa(Address a) { return ((char *(*)(Address))native("libc.so.6", "inet_ntoa"))(a); }
int getnameinfo(const void *a, unsigned n, char *h, unsigned nh, char *p, unsigned np, int flags) {
    return ((int (*)(const void *, unsigned, char *, unsigned, char *, unsigned, int))native("libc.so.6", "getnameinfo"))(a,n,h,nh,p,np,flags);
}
#else
#include "spec/darwin_record_calls.c"
Fc conjf(Fc x) { return ((Fc (*)(Fc))native("libm.so.6", "conjf"))(x); }
#endif
double cabs(Dc x) { return ((double (*)(Dc))native("libm.so.6", "cabs"))(x); }
Dc conj(Dc x) { return ((Dc (*)(Dc))native("libm.so.6", "conj"))(x); }
Ll lldiv(long long x, long long y) { return ((Ll (*)(long long, long long))native("libc.so.6", "lldiv"))(x, y); }
#else
#ifdef __cx__
#include <dlfcn.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#define MAP_FIXED_NOREPLACE 0x100000
static void *libc, *libm;
static void *symbol(const char *s) {
    void *fn = dlsym(libc, s);
    if (!fn) fn = dlsym(libm, s);
    if (!fn) { fprintf(stderr, "macho-run: no %s here\n", s); exit(97); }
    return fn;
}
static void *thread_self(void) { return 0; }
static void *stack_address(void *t) { return (void *)(((uintptr_t)&t + 65536) & ~4095ul); }
static size_t stack_size(void *t) { return 4 << 20; }
static int name_info(const unsigned char *at, unsigned size, char *host, unsigned nh, char *port, unsigned np, int flags) {
    unsigned char a[16] = {2};
    memcpy(a + 2, at + 2, 6);
    return ((int (*)(void *, unsigned, char *, unsigned, char *, unsigned, int))symbol("getnameinfo"))(
        a, sizeof a, host, nh, port, np, (flags & 2 ? 1 : 0) | (flags & 8 ? 2 : 0));
}
static void *darwin_realloc(void *block, size_t n) {
    return ((void *(*)(void *, size_t))symbol("realloc"))(block, n >> 63 && n < (size_t)-8192 ? 3u << 20 : n);
}
static char ***environment_address(void) { return symbol("environ"); }
static int descriptor_flags(int fd, int command, int value) {
    int (*call)(int,int,int) = symbol("fcntl");
    if (command == 4) return call(fd, 4, (value & 8 ? O_APPEND : 0) | (value & 4 ? O_NONBLOCK : 0));
    int flags = call(fd, command, value);
    return command != 3 || flags < 0 ? flags : (flags & 3) | (flags & O_APPEND ? 8 : 0) | (flags & O_NONBLOCK ? 4 : 0);
}
#else
#include <errno.h>
#include <complex.h>
#include <fcntl.h>
#include <math.h>
#include <netdb.h>
#include <signal.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/sysmacros.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

static void *thread_self(void) { return 0; }
static void *stack_address(void *t) { (void)t; return (void *)(((uintptr_t)__builtin_frame_address(0) + 65536) & ~4095ul); }
static size_t stack_size(void *t) { (void)t; return 4 << 20; }
/* 0 F_DUPFD, 1 F_GETFD, 3 F_GETFL and 4 F_SETFL with the flags as macOS numbers them */
static int descriptor_flags(int fd, int command, int value) {
    if (command == 4) return fcntl(fd, F_SETFL, (value & 8 ? O_APPEND : 0) | (value & 4 ? O_NONBLOCK : 0));
    if (command == 0) return fcntl(fd, F_DUPFD, value);
    int flags = command == 1 ? fcntl(fd, F_GETFD) : command == 3 ? fcntl(fd, F_GETFL) : -1;
    return command != 3 || flags < 0 ? flags : (flags & 3) | (flags & O_APPEND ? 8 : 0) | (flags & O_NONBLOCK ? 4 : 0);
}
/* an IPv4 address and the two numeric flags, as macOS writes them */
static int name_info(const unsigned char *at, unsigned size, char *host, unsigned nh, char *port, unsigned np, int flags) {
    struct sockaddr_in a = {AF_INET};
    (void)size;
    memcpy(&a.sin_port, at + 2, 6);
    return getnameinfo((void *)&a, sizeof a, host, nh, port, np, (flags & 2 ? NI_NUMERICHOST : 0) | (flags & 8 ? NI_NUMERICSERV : 0));
}
/* The realloc of macOS 26.5.1 returns a block of 3 MB for SIZE_MAX / 2 + 1 bytes, and refuses the sizes of the last pages. */
static void *darwin_realloc(void *block, size_t n) { return realloc(block, n >> 63 && n < (size_t)-8192 ? 3u << 20 : n); }

static int *error_address(void) { return &errno; }
static char ***environment_address(void) { return &environ; }
#endif
/* the flags as macOS numbers them; on arm64 it takes the mode, a variable argument, from the stack */
static int open_flags(int flags) {
    return (flags & 3) | (flags & 0x8 ? O_APPEND : 0) | (flags & 0x200 ? O_CREAT : 0) | (flags & 0x400 ? O_TRUNC : 0) | (flags & 0x800 ? O_EXCL : 0);
}
#ifdef __aarch64__
static int open_file(const char *path, int flags, long a, long b, long c, long d, long e, long f, int mode) { return open(path, open_flags(flags), mode); }
static int file_control(int fd, int command, long a, long b, long c, long d, long e, long f, int value) { return descriptor_flags(fd, command, value); }
#else
#define file_control descriptor_flags
static int open_file(const char *path, int flags, int mode) { return open(path, open_flags(flags), mode); }
#endif

#ifdef __cx__
/* Linux dev_t splits both fields around the original 8:8 encoding. */
static unsigned major(uint64_t d) { return ((d >> 8) & 4095) | ((d >> 32) & 0xfffff000u); }
static unsigned minor(uint64_t d) { return (d & 255) | ((d >> 12) & 0xffffff00u); }
static int *error_address(void) { return ((int *(*)(void))symbol("__errno_location"))(); }
#endif
/* The calls below give the error numbers of macOS; those up to 34 are the same but for EDEADLK and EAGAIN. */
static int darwin_error(int result) {
    static const struct { int here, there; } numbers[] = {
        {EDEADLK, 11}, {EAGAIN, 35}, {ELOOP, 62}, {ENAMETOOLONG, 63}, {ENOTEMPTY, 66}, {EOVERFLOW, 84}, {EOPNOTSUPP, 102}, {ENOSYS, 78}};
    if (result != -1) return result;
    int *err = error_address();
    for (unsigned i = 0; i < sizeof numbers / sizeof *numbers; i++) if (*err == numbers[i].here) { *err = numbers[i].there; return -1; }
    if (*err > 0 && *err < 35) return -1;
    fprintf(stderr, "macho-run: no macOS number for error %d\n", *err);
    _exit(97);
}
/* struct stat of macOS with inodes of 64 bits, 144 bytes; no flags and no generation here, and the time of birth is not known */
static int file_status(int fd, uint8_t *to) {
    struct stat st;
#ifdef __cx__
    int (*host_fstat)(int, struct stat *) = symbol("fstat");
    if (darwin_error(host_fstat(fd, &st))) return -1;
#else
    if (darwin_error(fstat(fd, &st))) return -1;
#endif
    uint32_t dev = major(st.st_dev) << 24 | minor(st.st_dev), rdev = major(st.st_rdev) << 24 | minor(st.st_rdev), block = st.st_blksize;
    uint16_t mode = st.st_mode, links = st.st_nlink;
    uint64_t inode = st.st_ino, size = st.st_size, blocks = st.st_blocks;
    memset(to, 0, 144);
    memcpy(to, &dev, 4); memcpy(to + 4, &mode, 2); memcpy(to + 6, &links, 2); memcpy(to + 8, &inode, 8);
    memcpy(to + 16, &st.st_uid, 4); memcpy(to + 20, &st.st_gid, 4); memcpy(to + 24, &rdev, 4);
    memcpy(to + 32, &st.st_atim, 16); memcpy(to + 48, &st.st_mtim, 16); memcpy(to + 64, &st.st_ctim, 16);
    memcpy(to + 96, &size, 8); memcpy(to + 104, &blocks, 8); memcpy(to + 112, &block, 4);
    return 0;
}
#ifndef __cx__
static int execute_path(const char *file, char **argv) { return darwin_error(execvp(file, argv)); }
/* AT_FDCWD is -2 on macOS */
static int open_at(int dir, const char *path, int flags, int mode) {
    static const struct { int there, here; } bits[] = {{0x4, O_NONBLOCK}, {0x8, O_APPEND}, {0x100, O_NOFOLLOW}, {0x200, O_CREAT},
        {0x400, O_TRUNC}, {0x800, O_EXCL}, {0x100000, O_DIRECTORY}, {0x1000000, O_CLOEXEC}};
    int here = flags & 3, rest = flags & ~3;
    for (unsigned i = 0; i < sizeof bits / sizeof *bits; i++) if (rest & bits[i].there) { here |= bits[i].here; rest &= ~bits[i].there; }
    if (rest || here == 3) { fprintf(stderr, "macho-run: openat: unknown flags 0x%x\n", flags); _exit(97); }
    return darwin_error(openat(dir == -2 ? AT_FDCWD : dir, path, here, mode));
}
#ifdef __aarch64__
static int open_file_at(int dir, const char *path, int flags, long a, long b, long c, long d, long e, int mode) { return open_at(dir, path, flags, mode); }
#else
#define open_file_at open_at
#endif
#endif
/* the buffer of the caller has PATH_MAX of macOS, 1024 bytes */
static char *real_path(const char *path, char *to) {
#ifdef __cx__
    char *(*canonical)(const char *, char *) = symbol("realpath");
    void (*release)(void *) = symbol("free");
#else
    char *(*canonical)(const char *, char *) = realpath;
    void (*release)(void *) = free;
#endif
    char *text = canonical(path, 0);
    if (text && strlen(text) >= 1024) { release(text); text = 0; *error_address() = ENAMETOOLONG; }
    if (!text) { darwin_error(-1); return 0; }
    if (!to) return text;
    strcpy(to, text);
    release(text);
    return to;
}

#ifndef __cx__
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

#endif
/* MAP_ANON is 0x1000 on macOS; MAP_PRIVATE and the protections have one value on both */
static void *darwin_mmap(void *at, size_t n, int prot, int flags, int fd, off_t off) {
    return mmap(at, n, prot, (flags & ~0x1000) | (flags & 0x1000 ? MAP_ANONYMOUS : 0), fd, off);
}

static const struct { const char *name; void *function; } imports[] = {
#ifdef __aarch64__
    {"_fstat", file_status},
#else
    {"_fstat$INODE64", file_status}, /* _fstat alone has inodes of 32 bits */
#endif
    {"_realpath$DARWIN_EXTSN", real_path},
#ifdef __cx__
    {"_open", open_file}, {"_fcntl", file_control}, {"_mmap", darwin_mmap}, {"_realloc", darwin_realloc},
    {"_pthread_self", thread_self}, {"_pthread_get_stackaddr_np", stack_address}, {"_pthread_get_stacksize_np", stack_size},
    {"_getnameinfo", name_info}, {"__NSGetEnviron", environment_address},
#else
    {"___error", error_address}, {"_exit", exit}, {"__exit", _exit}, {"_write", write}, {"_read", read}, {"_close", close},
    {"_lseek", lseek}, {"_isatty", isatty}, {"_malloc", malloc}, {"_free", free}, {"_mmap", darwin_mmap}, {"_mprotect", mprotect}, {"_munmap", munmap}, {"_fcntl", file_control},
    {"_pthread_self", thread_self}, {"_pthread_get_stackaddr_np", stack_address}, {"_pthread_get_stacksize_np", stack_size},
    {"_open", open_file}, {"_dlopen", loader_open}, {"_dlsym", loader_find}, {"_dlclose", loader_close}, {"_dlerror", loader_error},
    {"_j0", j0}, {"_difftime", difftime}, {"_remquof", remquof}, {"_cabs", cabs}, {"_conj", conj}, {"_conjf", conjf}, {"_lldiv", lldiv},
    {"_getnameinfo", name_info}, {"_getenv", getenv}, {"_inet_ntoa", inet_ntoa},
    {"_remove", remove}, {"_unlink", unlink}, {"_rename", rename}, {"_mkdir", mkdir}, {"_rmdir", rmdir}, {"_access", access}, {"_getpid", getpid},
    {"_calloc", calloc}, {"_realloc", darwin_realloc}, {"_setenv", setenv}, {"_unsetenv", unsetenv}, {"_dup", dup}, {"_dup2", dup2}, {"_pipe", pipe},
    {"_fork", fork}, {"_waitpid", waitpid}, {"_execv", execv}, {"_ftruncate", ftruncate}, {"_fsync", fsync}, {"_abort", abort}, {"_chdir", chdir},
    {"_strdup", strdup}, {"_chmod", chmod}, {"_strerror", strerror}, {"_perror", perror}, {"_getcwd", getcwd}, {"_inet_ntop", inet_ntop},
    {"_inet_pton", inet_pton}, {"_mkstemp", mkstemp}, {"_kill", kill}, {"_time", time}, {"_clock", clock},
    {"_execvp", execute_path}, {"_openat", open_file_at},
    {"__NSGetEnviron", environment_address},
#endif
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
#ifdef __cx__
    libc = dlopen("libc.so.6", RTLD_NOW);
    libm = dlopen("libm.so.6", RTLD_NOW);
    if (!libc || !libm) return refuse("no libc or libm");
#endif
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
#ifdef __cx__
            if (!function && name[0] == '_') function = symbol(!strcmp(name, "___error") ? "__errno_location" : name + 1);
#endif
            if (!function) fprintf(stderr, "macho-run: no %s here\n", name);
            memcpy((void *)at, &function, 8);
            at += 8;
            break;
        default: return refuse("unknown bind operation");
        }
    }
    for (int i = 0; i < segments; i++) if (length[i]) mprotect((void *)start[i], length[i], PROT_READ | PROT_WRITE | PROT_EXEC);
    if (!base || !entry) return refuse("no entry");
#if !defined(__cx__) || defined(__aarch64__)
    __builtin___clear_cache((char *)base, (char *)base + entry + 65536);
#endif
    /* as macOS starts a program: arguments, environment and the strings of the loader are one vector */
    int variables = 0;
    while (envp[variables]) variables++;
    static char self[16 + 4096] = "executable_path=";
    char **vector = calloc(argc + variables + 4, sizeof *vector), **list = vector + argc, **apple = list + variables + 1;
    if (!vector || !realpath(argv[1], self + 16)) return refuse("no path");
    memcpy(vector, argv + 1, (argc - 1) * sizeof *vector);
    memcpy(list, envp, variables * sizeof *vector);
    apple[0] = self;
#ifdef __cx__
    *environment_address() = list;
#else
    environ = list;
#endif
    exit(((int (*)(int, char **, char **, char **))(base + entry))(argc - 1, vector, list, apple));
}
#endif
