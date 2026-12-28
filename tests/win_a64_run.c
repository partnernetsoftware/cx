/* Run a program of cx for win/arm64 on Linux arm64 (usually under qemu-aarch64): win_a64_run PROGRAM [ARG...]
 * It maps the image at its base and binds its imports to functions here.  It shows what the generated code does with
 * registers, stack and memory.  It is emulation, not a run on Windows: no loader checks, no unwinding, no guard page, no thread block.
 *
 * It has these functions, on bytes and ASCII names only:
 *   kernel32: ExitProcess SetThreadStackGuarantee GetLastError SetLastError GetStdHandle WriteFile ReadFile CloseHandle CreateFileW
 *     DeleteFileW MoveFileExW GetProcessHeap HeapAlloc HeapReAlloc HeapFree MultiByteToWideChar WideCharToMultiByte
 *     GetEnvironmentVariableA SetEnvironmentVariableA LoadLibraryA GetProcAddress FreeLibrary GetCurrentProcessId
 *     GetTickCount64 Sleep QueryPerformanceCounter QueryPerformanceFrequency GetSystemTimeAsFileTime
 *   C runtime: _write _read _wopen _open_osfhandle _close _lseeki64 _chsize_s _commit _isatty _unlink _setmode _set_fmode puts putchar
 *     fflush malloc calloc realloc free exit _configure_narrow_argv __p___argc __p___argv _errno _set_invalid_parameter_handler strlen
 *     strcmp strncmp memcpy memmove memset memcmp getenv qsort _time64 _localtime64 _gmtime64 _mktime64
 * A call of any other import, or of one of these with a value it does not handle, ends the run with a message.
 *
 * Exit status: the program's; 96 when it reaches a system call instruction, which Windows does not have; 97 for an import
 * or a value that is not supported; 98 for a file it cannot load. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <malloc.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

typedef unsigned short wide;

static int prog_argc;
static char **prog_argv;
static unsigned last_error;
static unsigned char *base;

static void unsupported(const char *what) { fprintf(stderr, "win_a64_run: unsupported %s\n", what); _exit(97); }
static void unsupported_import(const char *name) { fprintf(stderr, "win_a64_run: unsupported import %s\n", name); _exit(97); }

/* the value of a kernel32 function: 0 leaves the reason in GetLastError */
static int result(int good) {
    if (!good) last_error = errno == ENOENT ? 2 : errno == EACCES ? 5 : errno == EBADF ? 6 : errno == EEXIST ? 80 : 31;
    return good;
}
static void name_of(char *out, int cap, const wide *w) {
    int n = 0;
    for (; w[n]; n++) {
        if (w[n] > 126 || n == cap - 1) unsupported("file name");
        out[n] = (char)(w[n] == '\\' ? '/' : w[n]);
    }
    out[n] = 0;
}

/* kernel32 */
static void k_exit(unsigned code) { exit((int)code); }
static int k_guarantee(unsigned *size) { return 1; }
static unsigned k_get_error(void) { return last_error; }
static void k_set_error(unsigned e) { last_error = e; }
static long k_std(unsigned which) {
    if (which < 4294967284u || which > 4294967286u) unsupported("GetStdHandle");
    return 4294967286u - which;
}
static int k_write(long fd, const void *p, unsigned n, unsigned *done, void *over) {
    if (over) unsupported("WriteFile with an OVERLAPPED");
    long r = write((int)fd, p, n);
    if (done) *done = r < 0 ? 0 : (unsigned)r;
    return result(r >= 0);
}
static int k_read(long fd, void *p, unsigned n, unsigned *done, void *over) {
    if (over) unsupported("ReadFile with an OVERLAPPED");
    long r = read((int)fd, p, n);
    if (done) *done = r < 0 ? 0 : (unsigned)r;
    return result(r >= 0);
}
static int k_close(long fd) { return result(!close((int)fd)); }
static long k_create(const wide *w, unsigned access, unsigned share, void *sec, unsigned how, unsigned attr, void *like) {
    static const int make[6] = {0, O_CREAT | O_EXCL, O_CREAT | O_TRUNC, 0, O_CREAT, O_TRUNC};
    char path[4096];
    int rd = (access & 0x80000001u) != 0, wr = (access & 0x40000002u) != 0;
    if (access & ~0xc0000187u && access != 0x40000004u && access != 4) unsupported("access of CreateFileW");
    if (how < 1 || how > 5 || attr & 0x46000000u) unsupported("CreateFileW");
    name_of(path, sizeof path, w);
    int fd = open(path, (rd && wr ? O_RDWR : wr || access & 4 ? O_WRONLY : O_RDONLY) | make[how] | (access & 4 ? O_APPEND : 0), 0666);
    return result(fd >= 0) ? fd : -1;
}
static int k_delete(const wide *w) { char path[4096]; name_of(path, sizeof path, w); return result(!unlink(path)); }
static int k_move(const wide *from, const wide *to, unsigned flags) {
    char a[4096], b[4096];
    name_of(a, sizeof a, from);
    if (!to || flags & ~11u) unsupported("MoveFileExW");
    name_of(b, sizeof b, to);
    if (!(flags & 1) && !access(b, F_OK)) { errno = EEXIST; return result(0); }
    return result(!rename(a, b));
}
static long k_heap(void) { return 1; }
static void *k_alloc(long heap, unsigned flags, size_t n) { return flags & 8 ? calloc(n ? n : 1, 1) : malloc(n ? n : 1); }
static void *k_realloc(long heap, unsigned flags, void *p, size_t n) {
    if (flags & ~1u) unsupported("flags of HeapReAlloc");
    return realloc(p, n ? n : 1);
}
static int k_free(long heap, unsigned flags, void *p) { free(p); return 1; }
static int k_to_wide(unsigned page, unsigned flags, const char *s, int n, wide *out, int cap) {
    if (n < 0) n = (int)strlen(s) + 1;
    for (int i = 0; i < n; i++) if (s[i] & 128) unsupported("text of MultiByteToWideChar");
    if (!cap) return n;
    if (n > cap) { last_error = 122; return 0; }
    for (int i = 0; i < n; i++) out[i] = (wide)s[i];
    return n;
}
static int k_to_bytes(unsigned page, unsigned flags, const wide *s, int n, char *out, int cap, const char *other, int *used) {
    if (n < 0) for (n = 1; s[n - 1]; n++) {}
    for (int i = 0; i < n; i++) if (s[i] > 127) unsupported("text of WideCharToMultiByte");
    if (used) *used = 0;
    if (!cap) return n;
    if (n > cap) { last_error = 122; return 0; }
    for (int i = 0; i < n; i++) out[i] = (char)s[i];
    return n;
}
static unsigned k_get_env(const char *name, char *out, unsigned cap) {
    const char *v = getenv(name);
    if (!v) { last_error = 203; return 0; }
    unsigned n = (unsigned)strlen(v);
    if (n >= cap) return n + 1;
    memcpy(out, v, n + 1);
    return n;
}
static int k_set_env(const char *name, const char *v) { return result(!(v ? setenv(name, v, 1) : unsetenv(name))); }
static long k_load(const char *name) { return 1; }
static int k_unload(long library) { return 1; }
static int k_pid(void) { return getpid(); }
static long nanoseconds(int clock) { struct timespec t; clock_gettime(clock, &t); return t.tv_sec * 1000000000L + t.tv_nsec; }
static long k_ticks(void) { return nanoseconds(CLOCK_MONOTONIC) / 1000000; }
static void k_sleep(unsigned ms) { struct timespec t = {ms / 1000, ms % 1000 * 1000000L}; nanosleep(&t, 0); }
static int k_counter(long *v) { *v = nanoseconds(CLOCK_MONOTONIC); return 1; }
static int k_frequency(long *v) { *v = 1000000000L; return 1; }
static void k_file_time(long *v) { *v = nanoseconds(CLOCK_REALTIME) / 100 + 116444736000000000L; }
static void *k_address(long library, const char *name);

/* the C runtime */
static int c_write(int fd, const void *p, unsigned n) { return (int)write(fd, p, n); }
static int c_read(int fd, void *p, unsigned n) { return (int)read(fd, p, n); }
static int c_open(const wide *w, int f, int mode) {
    char path[4096];
    if (f & ~0x87ab) unsupported("flags of _wopen"); /* _O_NOINHERIT and _O_BINARY change nothing here */
    name_of(path, sizeof path, w);
    return open(path, (f & 3) | (f & 8 ? O_APPEND : 0) | (f & 0x80 ? O_CLOEXEC : 0) | (f & 0x100 ? O_CREAT : 0) |
                          (f & 0x200 ? O_TRUNC : 0) | (f & 0x400 ? O_EXCL : 0), 0666);
}
static int c_handle(long handle, int flags) { return (int)handle; }
static int c_close(int fd) { return close(fd); }
static long c_seek(int fd, long at, int from) { return lseek(fd, at, from); }
static int c_chsize(int fd, long size) { return ftruncate(fd, size) ? errno : 0; }
static int c_commit(int fd) { return fsync(fd) && errno != EINVAL ? -1 : 0; }
static int c_unlink(const char *path) { return unlink(path); }
static int c_isatty(int fd) { return isatty(fd) ? 64 : 0; }
static int c_setmode(int fd, int mode) { if (mode != 0x8000) unsupported("mode of _setmode"); return 0x8000; }
static int c_set_fmode(int mode) { if (mode != 0x8000) unsupported("mode of _set_fmode"); return 0; }
static int c_puts(const char *s) { return write(1, s, strlen(s)) < 0 || write(1, "\n", 1) < 0 ? -1 : 0; }
static int c_putchar(int c) { char b = (char)c; return write(1, &b, 1) == 1 ? (unsigned char)c : -1; }
static int c_fflush(void *f) { if (f) unsupported("fflush of one stream"); return 0; } /* nothing here has a buffer */
static int c_narrow_argv(int mode) { return 0; } /* argc and argv are ready */
static int *c_argc(void) { return &prog_argc; }
static char ***c_argv(void) { return &prog_argv; }
static int *c_errno(void) { return &errno; }
static void *c_handler(void *f) { return 0; } /* there was none before; none is called */
static struct tm *c_local(const long *t) { return localtime(t); }
static struct tm *c_utc(const long *t) { return gmtime(t); }

static const struct { const char *name; void *function; } known[] = {
    {"ExitProcess", k_exit}, {"SetThreadStackGuarantee", k_guarantee}, {"GetLastError", k_get_error}, {"SetLastError", k_set_error},
    {"GetStdHandle", k_std}, {"WriteFile", k_write}, {"ReadFile", k_read}, {"CloseHandle", k_close}, {"CreateFileW", k_create},
    {"DeleteFileW", k_delete}, {"MoveFileExW", k_move}, {"GetProcessHeap", k_heap}, {"HeapAlloc", k_alloc}, {"HeapReAlloc", k_realloc},
    {"HeapFree", k_free}, {"MultiByteToWideChar", k_to_wide}, {"WideCharToMultiByte", k_to_bytes},
    {"GetEnvironmentVariableA", k_get_env}, {"SetEnvironmentVariableA", k_set_env}, {"LoadLibraryA", k_load},
    {"GetProcAddress", k_address}, {"FreeLibrary", k_unload}, {"GetCurrentProcessId", k_pid}, {"GetTickCount64", k_ticks},
    {"Sleep", k_sleep}, {"QueryPerformanceCounter", k_counter}, {"QueryPerformanceFrequency", k_frequency},
    {"GetSystemTimeAsFileTime", k_file_time},
    {"_write", c_write}, {"_read", c_read}, {"_wopen", c_open}, {"_open_osfhandle", c_handle}, {"_close", c_close},
    {"_lseeki64", c_seek}, {"_chsize_s", c_chsize}, {"_commit", c_commit}, {"_isatty", c_isatty}, {"_unlink", c_unlink},
    {"_setmode", c_setmode}, {"_set_fmode", c_set_fmode}, {"puts", c_puts}, {"putchar", c_putchar}, {"fflush", c_fflush},
    {"malloc", malloc}, {"calloc", calloc}, {"realloc", realloc}, {"free", free}, {"exit", k_exit},
    {"_configure_narrow_argv", c_narrow_argv}, {"__p___argc", c_argc}, {"__p___argv", c_argv}, {"_errno", c_errno},
    {"_set_invalid_parameter_handler", c_handler}, {"strlen", strlen}, {"strcmp", strcmp}, {"strncmp", strncmp}, {"memcpy", memcpy},
    {"memmove", memmove}, {"memset", memset}, {"memcmp", memcmp}, {"getenv", getenv}, {"qsort", qsort}, {"_time64", time},
    {"_localtime64", c_local}, {"_gmtime64", c_utc}, {"_mktime64", mktime}};

static void *find(const char *name) {
    for (unsigned i = 0; i < sizeof known / sizeof known[0]; i++)
        if (!strcmp(known[i].name, name)) return known[i].function;
    return 0;
}
static void *k_address(long library, const char *name) {
    void *p = find(name);
    if (!p) unsupported_import(name);
    return p;
}

/* an import that is not there: its name goes to unsupported_import when the program calls it, not before */
static void *stub(const char *name) {
    static unsigned *page;
    static int at = 1024;
    if (at == 1024) page = mmap(0, 4096, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0), at = 0;
    if (page == MAP_FAILED) _exit(98);
    unsigned *t = page + at;
    void *to = (void *)unsupported_import;
    at += 8;
    t[0] = 0x58000080; /* ldr x0, name */
    t[1] = 0x580000b0; /* ldr x16, unsupported_import */
    t[2] = 0xd61f0200; /* br x16 */
    memcpy(t + 4, &name, 8);
    memcpy(t + 6, &to, 8);
    __builtin___clear_cache((char *)t, (char *)(t + 8));
    return t;
}

static void trap(int sig, siginfo_t *info, void *context) {
    unsigned long pc = ((ucontext_t *)context)->uc_mcontext.pc;
    fprintf(stderr, "win_a64_run: system call instruction at image + 0x%lx\n", pc - (unsigned long)base);
    _exit(96);
}

static unsigned u16(const unsigned char *p) { return p[0] | p[1] << 8; }
static unsigned u32(const unsigned char *p) { unsigned v; memcpy(&v, p, 4); return v; }
static unsigned long u64(const unsigned char *p) { unsigned long v; memcpy(&v, p, 8); return v; }
static int refuse(const char *what) { fprintf(stderr, "win_a64_run: %s\n", what); return 98; }

int main(int argc, char **argv) {
    int fd = argc > 1 ? open(argv[1], O_RDONLY) : -1;
    long len = fd < 0 ? -1 : lseek(fd, 0, SEEK_END);
    if (len < 1024) return refuse("no image");
    unsigned char *file = mmap(0, (size_t)len, PROT_READ, MAP_PRIVATE, fd, 0);
    if (file == MAP_FAILED || u16(file) != 0x5a4d || u32(file + 60) > (unsigned long)len - 512) return refuse("no PE image");
    const unsigned char *pe = file + u32(file + 60), *section = pe + 24 + u16(pe + 20);
    unsigned size = u32(pe + 80), headers = u32(pe + 84);
    if (u32(pe) != 0x4550 || u16(pe + 4) != 0xaa64 || u16(pe + 24) != 0x20b) return refuse("no PE32+ image for arm64");
    if (headers > len || headers > size || section + 40 * u16(pe + 6) > file + headers) return refuse("bad headers");
    base = mmap((void *)u64(pe + 48), size, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (base != (unsigned char *)u64(pe + 48)) return refuse("the image base is not free");
    memcpy(base, file, headers);
    for (unsigned i = 0; i < u16(pe + 6); i++, section += 40) {
        unsigned span = u32(section + 8), at = u32(section + 12), n = u32(section + 16), from = u32(section + 20);
        if (n > span) n = span;
        if (at > size || n > size - at || from > len || n > len - from) return refuse("bad section");
        memcpy(base + at, file + from, n);
        if (u32(section + 36) & 0x20000000u) /* code: a system call would be answered by Linux; make it a trap */
            for (unsigned k = 0; k + 4 <= n; k += 4)
                if ((u32(base + at + k) & 0xffe0001fu) == 0xd4000001u) memcpy(base + at + k, "\0\0\x20\xd4", 4); /* brk #0 */
    }
    for (unsigned char *d = base + u32(pe + 144); u32(d + 12); d += 20) {
        unsigned long *slot = (unsigned long *)(base + u32(d + 16));
        const unsigned long *name = (unsigned long *)(base + u32(u32(d) ? d : d + 16));
        for (; *name; name++, slot++) {
            if (*name >> 63) return refuse("import by number");
            void *p = find((char *)base + *name + 2);
            *slot = (unsigned long)(p ? p : stub((char *)base + *name + 2));
        }
    }
    __builtin___clear_cache((char *)base, (char *)base + size);
    struct sigaction act;
    memset(&act, 0, sizeof act);
    act.sa_sigaction = trap;
    act.sa_flags = SA_SIGINFO;
    sigaction(SIGTRAP, &act, 0);
    prog_argc = argc - 1;
    prog_argv = argv + 1;
    exit(((int (*)(void))(base + u32(pe + 40)))());
}
