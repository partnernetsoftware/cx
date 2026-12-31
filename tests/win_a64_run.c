/* Run a program of cx for win/arm64 on Linux arm64 (usually under qemu-aarch64): win_a64_run PROGRAM [ARG...]
 * It moves the image from its preferred base when the image allows that, applies its relocations, gives every section the
 * rights it asks for, and binds its imports to functions here.  The program runs on a stack of the size that the image
 * reserves; a page is added only when the program touches the one next to the last.  After a call of an import the registers
 * that a call may change, and the upper half of a 32-bit result, hold other values: WIN_A64_UPPER, eight hexadecimal digits, is
 * that half, 0xdeadbeef without it.  A result that is wrongly read as 64 bits is negative with its highest bit and positive
 * without, and a program may hide the mistake with one of the two.  It is emulation, not a run on Windows:
 * no loader checks, no unwinding, no exceptions, no thread block, one thread.
 *
 * It has these functions, on bytes and ASCII names only:
 *   kernel32: ExitProcess SetThreadStackGuarantee GetLastError SetLastError GetStdHandle WriteFile ReadFile CloseHandle CreateFileW
 *     DeleteFileW MoveFileExW MoveFileExA GetFileAttributesW GetFileAttributesA GetFileInformationByHandle GetCurrentDirectoryW
 *     FindFirstFileW FindNextFileW FindClose GetProcessHeap HeapAlloc HeapReAlloc HeapFree MultiByteToWideChar WideCharToMultiByte
 *     GetEnvironmentVariableA SetEnvironmentVariableA LoadLibraryA GetProcAddress FreeLibrary GetCurrentProcessId
 *     CreateThread GetExitCodeThread WaitForSingleObject CreateProcessA
 *     GetTickCount GetTickCount64 Sleep QueryPerformanceCounter QueryPerformanceFrequency GetSystemTimeAsFileTime SystemFunction036
 *   C runtime: _write _read _wopen _open_osfhandle _get_osfhandle _close _lseeki64 _chsize_s _commit _isatty _unlink _setmode
 *     _set_fmode puts putchar fflush malloc calloc realloc free exit _configure_narrow_argv __p___argc __p___argv _errno
 *     _set_invalid_parameter_handler _set_app_type strlen strcmp strncmp memcpy memmove memset memcmp getenv qsort _time64 _localtime64
 *     _gmtime64 _mktime64 _wstat64 _waccess _wmkdir _wrmdir _wchmod _wchdir _spawnve _spawnvpe _putenv_s _initterm
 *     _initialize_narrow_environment
 * A call of any other import, or of one of these with a value it does not handle, ends the run with a message.
 *
 * Exit status: the program's; 96 when it reaches a system call instruction, which Windows does not have; 97 for an import
 * or a value that is not supported; 98 for a file it cannot load; 99 when it faults, with the place. */
#define _GNU_SOURCE
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <time.h>
#ifdef CX_LOADER
/* Linux arm64 ucontext: flags, link, stack, signal mask and alignment
 * occupy 176 bytes before the machine context. */
typedef struct {
    unsigned long header[22];
    struct { unsigned long fault_address, regs[31], sp, pc; } uc_mcontext;
} ucontext_t;
#define DT_DIR 4
#define MAP_NORESERVE 0x4000
#define MAP_FIXED_NOREPLACE 0x100000
#define SA_ONSTACK 0x8000000
#else
#include <ucontext.h>
#endif
#include <unistd.h>

typedef unsigned short wide;

static int prog_argc;
static char **prog_argv;
static unsigned last_error;
static unsigned char *base;
static unsigned long image_size;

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
/* Windows has an environment of its own, and the C library has a copy: SetEnvironmentVariableA changes only the first,
 * _putenv_s both.  These are the changes of the first since the start; no value is a removed variable. */
static struct { char *name, *value; } changed[64];
static int changes;
static int change(const char *name, const char *value) {
    int i = 0;
    while (i < changes && strcmp(changed[i].name, name)) i++;
    if (i == 64) { errno = ENOMEM; return 0; }
    if (i == changes) changed[changes++].name = strdup(name);
    changed[i].value = value ? strdup(value) : 0;
    return changed[i].name && (!value || changed[i].value);
}
static unsigned k_get_env(const char *name, char *out, unsigned cap) {
    const char *v = getenv(name);
    for (int i = 0; i < changes; i++) if (!strcmp(changed[i].name, name)) v = changed[i].value;
    if (!v) { last_error = 203; return 0; }
    unsigned n = (unsigned)strlen(v);
    if (n >= cap) return n + 1;
    memcpy(out, v, n + 1);
    return n;
}
static int drive_strings; /* the environment has one whose name begins with "="; a program that PowerShell starts has none */
static int k_set_env(const char *name, const char *v) {
    if (*name == '=') return drive_strings = v != 0, 1;
    return result(change(name, v));
}
static long k_load(const char *name) { return 1; }
static int k_unload(long library) { return 1; }
static int k_pid(void) { return getpid(); }
static long nanoseconds(int clock) { struct timespec t; clock_gettime(clock, &t); return t.tv_sec * 1000000000L + t.tv_nsec; }
static long k_ticks(void) { return nanoseconds(CLOCK_MONOTONIC) / 1000000; }
static unsigned k_ticks32(void) { return (unsigned)k_ticks(); }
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
/* _O_APPEND: a write starts at the end of the file */
static int c_handle(long handle, int flags) {
    if (flags & 8) fcntl((int)handle, F_SETFL, fcntl((int)handle, F_GETFL) | O_APPEND);
    return (int)handle;
}
static int c_close(int fd) { return close(fd); }
static int c_dup2(int from, int to) { return dup2(from, to) < 0 ? -1 : 0; }
static long c_seek(int fd, long at, int from) { return lseek(fd, at, from); }
static int c_chsize(int fd, long size) { return ftruncate(fd, size) ? errno : 0; }
static int c_commit(int fd) { return fsync(fd) && errno != EINVAL ? -1 : 0; }
static int c_unlink(const char *path) { return unlink(path); }
static int c_isatty(int fd) { return isatty(fd) ? 64 : 0; }
static int c_setmode(int fd, int mode) { if (mode != 0x8000) unsupported("mode of _setmode"); return 0x8000; }
static int c_set_app_type(int type) { if (type != 1) unsupported("type of _set_app_type"); return 0; }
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

/* what the function returns: i 32 bits (the upper half of x0 is then anything), p 64 bits, v nothing */
#define I(n, f) {n, f, 'i'}
#define P(n, f) {n, f, 'p'}
#define V(n, f) {n, f, 'v'}
static void put(void *to, int at, unsigned long v, int n) { memcpy((char *)to + at, &v, (size_t)n); }
static int c_wstat(const wide *w, void *to) {
    char path[4096];
    struct stat s;
    name_of(path, sizeof path, w);
    if (stat(path, &s)) return -1;
    memset(to, 0, 56);
    put(to, 6, s.st_mode & 0177777, 2);
    put(to, 8, 1, 2);
    put(to, 24, (unsigned long)s.st_size, 8);
    put(to, 32, (unsigned long)s.st_atime, 8);
    put(to, 40, (unsigned long)s.st_mtime, 8);
    put(to, 48, (unsigned long)s.st_ctime, 8);
    return 0;
}
static int c_wrmdir(const wide *w) { char path[4096]; name_of(path, sizeof path, w); return rmdir(path); }
static long c_os_handle(int fd) { return fcntl(fd, F_GETFD) < 0 ? -1 : fd; }
static int k_information(long fd, void *to) {
    struct stat s;
    if (fstat((int)fd, &s)) return result(0);
    unsigned long written = (unsigned long)s.st_mtime * 10000000 + 116444736000000000ul;
    put(to, 0, S_ISDIR(s.st_mode) ? 16 : 32, 4);
    for (int at = 4; at < 28; at += 8) put(to, at, written, 8);
    put(to, 28, s.st_dev, 4);
    put(to, 32, (unsigned long)s.st_size >> 32, 4);
    put(to, 36, (unsigned long)s.st_size, 4);
    put(to, 40, s.st_nlink, 4);
    put(to, 44, s.st_ino >> 32, 4);
    put(to, 48, s.st_ino, 4);
    return 1;
}
static unsigned k_attributes(const char *name) {
    char path[4096];
    struct stat s;
    int n = 0;
    for (; name[n] && n < 4095; n++) path[n] = (char)(name[n] == '\\' ? '/' : name[n]);
    path[n] = 0;
    if (stat(path, &s)) { result(0); return ~0u; }
    return S_ISDIR(s.st_mode) ? 16 : 128;
}
static unsigned k_attributes_w(const wide *w) { char path[4096]; name_of(path, sizeof path, w); return k_attributes(path); }
static int c_waccess(const wide *w, int mode) { char path[4096]; name_of(path, sizeof path, w); return access(path, mode & 6); }
static int c_wmkdir(const wide *w) { char path[4096]; name_of(path, sizeof path, w); return mkdir(path, 0777); }
static int c_wchmod(const wide *w, int mode) { char path[4096]; name_of(path, sizeof path, w); return chmod(path, mode & 0x80 ? 0755 : 0555); }
static int c_wchdir(const wide *w) { char path[4096]; name_of(path, sizeof path, w); return chdir(path); }
static unsigned k_directory(unsigned cap, wide *out) {
    char path[4096];
    if (!getcwd(path, sizeof path)) return (unsigned)result(0);
    unsigned n = (unsigned)strlen(path);
    if (n >= cap) return n + 1;
    for (unsigned i = 0; i <= n; i++) out[i] = (wide)(unsigned char)path[i];
    return n;
}

static int k_move_a(const char *from, const char *to, unsigned flags) {
    wide a[4096], b[4096];
    int i = 0;
    for (; from[i] && i < 4095; i++) a[i] = (wide)(unsigned char)from[i];
    a[i] = 0;
    if (!to) unsupported("MoveFileExA");
    for (i = 0; to[i] && i < 4095; i++) b[i] = (wide)(unsigned char)to[i];
    b[i] = 0;
    return k_move(a, b, flags);
}
static int k_random(void *p, unsigned n) {
    if (n > 256) return 0;
    int fd = open("/dev/urandom", O_RDONLY);
    if (fd < 0) return 0;
    long got = read(fd, p, n);
    close(fd);
    return got == n;
}

static int found(DIR *d, void *to) {
    struct dirent *e = readdir(d);
    if (!e) { last_error = 18; return 0; }
    memset(to, 0, 592);
    put(to, 0, e->d_type == DT_DIR ? 16 : 128, 4);
    for (int i = 0; e->d_name[i]; i++) put(to, 44 + 2 * i, (unsigned char)e->d_name[i], 2);
    return 1;
}
static long k_find_first(const wide *w, void *to) {
    char path[4096];
    name_of(path, sizeof path, w);
    size_t n = strlen(path);
    if (n < 2 || strcmp(path + n - 2, "/*")) unsupported("pattern of FindFirstFileW");
    path[n - 1] = 0;
    DIR *d = opendir(path);
    if (!d) { last_error = 3; return -1; }
    if (found(d, to)) return (long)d;
    closedir(d);
    return -1;
}
static int k_find_next(long d, void *to) { return found((DIR *)d, to); }
static int k_find_close(long d) { return !closedir((DIR *)d); }


/* the thread runs to its end at once; its handle is the place of its exit code */
static void *k_thread(void *security, unsigned long stack, unsigned (*entry)(void *), void *argument, unsigned flags, unsigned *id) {
    static unsigned code;
    if (security || stack || flags || id) unsupported("CreateThread");
    code = entry(argument);
    return &code;
}
static int k_thread_code(unsigned *thread, unsigned *code) { *code = *thread; return 1; }
static unsigned k_wait(void *thread, unsigned ms) { return 0; }
/* only the start of a program that is not there: the last arguments come on the stack */
static int k_process(const char *path, char *line, void *a, void *b, int inherit, unsigned flags, void *env, const char *dir, unsigned *start, void *made) {
    if (!path || !access(path, F_OK) || !start || *start != 104 || !made) unsupported("CreateProcessA");
    last_error = 2;
    return 0;
}
static void c_initterm(void (**at)(void), void (**end)(void)) { for (; at < end; at++) if (*at) (*at)(); }
static int c_narrow_env(void) { return 0; }

/* The UCRT joins the arguments with one space each and nothing else; the start of the child splits the line at spaces and tabs
 * outside quotes: 2n \ before a quote are n of them, one more makes the quote a character. */
int main(int argc, char **argv);
/* the program may write to the text that getenv gives, so each one is new */
static int c_putenv(const char *name, const char *value) {
    if (!change(name, *value ? value : 0)) return ENOMEM;
    if (!*value) return unsetenv(name);
#ifdef CX_LOADER
    return setenv(name, value, 1);
#else
    char *text = malloc(strlen(name) + strlen(value) + 2);
    return !text || (sprintf(text, "%s=%s", name, value), putenv(text));
#endif
}
static long c_spawnve(int mode, const char *path, char **args, char **env) {
    static char line[32768], text[32768], *to[256];
    size_t n = 0;
    if (mode || !strchr(path, '/')) unsupported("_spawnve");
    if (access(path, R_OK)) return -1;
    /* the UCRT looks for such a string without an end */
    if (env && !drive_strings) { fprintf(stderr, "win_a64_run: _spawnve reads past the environment\n"); _exit(99); }
    for (int i = 0; args[i]; i++) {
        if (n + strlen(args[i]) + 2 > sizeof line) unsupported("length of a command line");
        n += (size_t)sprintf(line + n, "%s%s", i ? " " : "", args[i]);
    }
    fflush(0);
    int pid = fork(), status;
    if (pid) return pid < 0 || waitpid(pid, &status, 0) != pid ? -1 : WIFEXITED(status) ? WEXITSTATUS(status) : 99;
    char *p = line, *o = text;
    int count = 1;
    to[0] = "win_a64_run";
    for (;;) {
        int in = 0;
        while (*p == ' ' || *p == '\t') p++;
        if (!*p) break;
        if (count == 255) unsupported("number of arguments");
        to[count++] = o;
        for (; *p && (in || (*p != ' ' && *p != '\t')); p++) {
            int back = 0;
            while (*p == '\\') back++, p++;
            if (*p != '"') { while (back--) *o++ = '\\'; if (!*p || (!in && (*p == ' ' || *p == '\t'))) break; *o++ = *p; continue; }
            for (int i = 0; i < back / 2; i++) *o++ = '\\';
            if (back & 1) *o++ = '"';
            else in = !in;
        }
        *o++ = 0;
    }
    to[count] = 0;
    if (env) environ = env;
    else for (int i = 0; i < changes; i++) changed[i].value ? setenv(changed[i].name, changed[i].value, 1) : unsetenv(changed[i].name);
    changes = 0;
    munmap(base, image_size);
    last_error = 0;
    exit(main(count, to)); /* loads the image again */
}

static const struct { const char *name; void *function; char kind; } known[] = {
    I("GetTickCount", k_ticks32),
    P("FindFirstFileW", k_find_first), I("FindNextFileW", k_find_next), I("FindClose", k_find_close),
    I("MoveFileExA", k_move_a), I("SystemFunction036", k_random),
    I("GetFileAttributesW", k_attributes_w), I("_waccess", c_waccess), I("_wmkdir", c_wmkdir), I("_wchmod", c_wchmod), I("_wchdir", c_wchdir),
    I("GetCurrentDirectoryW", k_directory),
    I("_wstat64", c_wstat), I("_wrmdir", c_wrmdir), P("_get_osfhandle", c_os_handle), I("GetFileInformationByHandle", k_information),
    I("GetFileAttributesA", k_attributes),
    V("ExitProcess", k_exit), I("SetThreadStackGuarantee", k_guarantee), I("GetLastError", k_get_error), V("SetLastError", k_set_error),
    P("GetStdHandle", k_std), I("WriteFile", k_write), I("ReadFile", k_read), I("CloseHandle", k_close), P("CreateFileW", k_create),
    I("DeleteFileW", k_delete), I("MoveFileExW", k_move), P("GetProcessHeap", k_heap), P("HeapAlloc", k_alloc), P("HeapReAlloc", k_realloc),
    I("HeapFree", k_free), I("MultiByteToWideChar", k_to_wide), I("WideCharToMultiByte", k_to_bytes),
    I("GetEnvironmentVariableA", k_get_env), I("SetEnvironmentVariableA", k_set_env), P("LoadLibraryA", k_load),
    P("GetProcAddress", k_address), I("FreeLibrary", k_unload), I("GetCurrentProcessId", k_pid), P("GetTickCount64", k_ticks),
    V("Sleep", k_sleep), I("QueryPerformanceCounter", k_counter), I("QueryPerformanceFrequency", k_frequency),
    V("GetSystemTimeAsFileTime", k_file_time),
    I("_write", c_write), I("_read", c_read), I("_wopen", c_open), I("_open_osfhandle", c_handle), I("_close", c_close), I("_dup2", c_dup2),
    P("_lseeki64", c_seek), I("_chsize_s", c_chsize), I("_commit", c_commit), I("_isatty", c_isatty), I("_unlink", c_unlink),
    I("_setmode", c_setmode), I("_set_fmode", c_set_fmode), I("puts", c_puts), I("putchar", c_putchar), I("fflush", c_fflush),
    P("malloc", malloc), P("calloc", calloc), P("realloc", realloc), V("free", free), V("exit", k_exit),
    I("_configure_narrow_argv", c_narrow_argv), P("__p___argc", c_argc), P("__p___argv", c_argv), P("_errno", c_errno),
    P("_set_invalid_parameter_handler", c_handler), I("_set_app_type", c_set_app_type), P("strlen", strlen), I("strcmp", strcmp), I("strncmp", strncmp), P("memcpy", memcpy),
    P("memmove", memmove), P("memset", memset), I("memcmp", memcmp), P("getenv", getenv), V("qsort", qsort), P("_time64", time),
    P("CreateThread", k_thread), I("GetExitCodeThread", k_thread_code), I("WaitForSingleObject", k_wait), {"CreateProcessA", k_process, 0},
    V("_initterm", c_initterm), I("_initialize_narrow_environment", c_narrow_env),
    P("_spawnve", c_spawnve), P("_spawnvpe", c_spawnve), I("_putenv_s", c_putenv),
    P("_localtime64", c_local), P("_gmtime64", c_utc), P("_mktime64", mktime)};

static void *guarded(void *f, char kind);
static int refuse(const char *what);
static void *find(const char *name) {
    for (unsigned i = 0; i < sizeof known / sizeof known[0]; i++)
        if (!strcmp(known[i].name, name)) return guarded(known[i].function, known[i].kind);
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

static unsigned long stack_low, stack_done; /* the reserved area; the lowest page that is there */
static void trap(int sig, siginfo_t *info, void *context) {
    ucontext_t *c = context;
    unsigned long pc = c->uc_mcontext.pc, at = (unsigned long)info->si_addr, in = pc - (unsigned long)base;
    if (sig == SIGTRAP && *(unsigned *)pc == 0xd4200000u) {
        fprintf(stderr, "win_a64_run: system call instruction at image + 0x%lx\n", in);
        _exit(96);
    }
    /* Windows adds one page when the program touches the guard page, and no other; code of the host is not the program's */
    if (sig == SIGSEGV && at >= stack_low + 8192 && at < stack_done && (at >= stack_done - 4096 || in >= image_size)) {
        unsigned long low = at & ~4095ul;
        if (!mprotect((void *)low, stack_done - low, PROT_READ | PROT_WRITE)) { stack_done = low; return; }
    }
    fprintf(stderr, "win_a64_run: signal %d at image + 0x%lx (lr image + 0x%lx), address 0x%lx, sp 0x%lx, stack from 0x%lx\n", sig, in,
            c->uc_mcontext.regs[30] - (unsigned long)base, at, c->uc_mcontext.sp, stack_done);
    _exit(99);
}
/* A function of the system may leave any value in the registers that a call may change, and in the upper half of a 32-bit result.
 * One without a kind has arguments on the stack, which the code here would move: it is called as it is. */
static void *guarded(void *f, char kind) {
    if (!kind) return f;
    static unsigned upper;
    if (!upper) {
        const char *v = getenv("WIN_A64_UPPER");
        upper = v ? (unsigned)strtoul(v, 0, 16) : 0xdeadbeefu;
        if (!upper) _exit(refuse("WIN_A64_UPPER is no number, or 0"));
    }
    static unsigned *page;
    static int at = 4096;
    if (at + 48 > 4096) page = mmap(0, 16384, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0), at = 0;
    if (page == MAP_FAILED) _exit(98);
    unsigned *t = page + at, *p = t;
    at += 48;
    *p++ = 0xa9bf7bfd; /* stp x29, x30, [sp, #-16]! */
    unsigned *load = p++;
    *p++ = 0xd63f0200; /* blr x16 */
    if (kind == 'i') *p++ = 0xf2e00000 | upper >> 16 << 5, *p++ = 0xf2c00000 | (upper & 0xffff) << 5; /* movk x0, #high, lsl 48; movk x0, #low, lsl 32 */
    if (kind == 'v') *p++ = 0xd29bd5a0;
    for (unsigned r = 1; r < 18; r++) *p++ = 0xd29bd5a0 | r; /* movz xr, #0xdead */
    for (unsigned r = 0; r < 8; r++) *p++ = 0x4f07e7e0 | r;  /* movi vr.16b, #0xff */
    *p++ = 0xa8c17bfd; /* ldp x29, x30, [sp], #16 */
    *p++ = 0xd65f03c0;
    if ((p - t) & 1) p++;
    *load = 0x58000010 | (unsigned)(p - load) << 5; /* ldr x16, f */
    memcpy(p, &f, 8);
    __builtin___clear_cache((char *)t, (char *)(p + 2));
    return t;
}
static unsigned u16(const unsigned char *p);
static unsigned u32(const unsigned char *p);
/* every section gets the rights that the image asks for */
static void protect(const unsigned char *pe) {
    const unsigned char *s = pe + 24 + u16(pe + 20);
    mprotect(base, u32(pe + 80), PROT_READ);
    for (unsigned i = 0; i < u16(pe + 6); i++, s += 40) {
        unsigned how = u32(s + 36), span = u32(s + 8);
        mprotect(base + u32(s + 12), (span + 4095) & ~4095u,
                 (how >> 30 & 1 ? PROT_READ : 0) | (how >> 31 ? PROT_WRITE : 0) | (how >> 29 & 1 ? PROT_EXEC : 0));
    }
}
/* the program runs on a stack of the size that the image reserves, with the pages that it commits */
static void enter(void *start, unsigned long reserve, unsigned long commit) {
    char *low = mmap(0, reserve, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    if (low == MAP_FAILED) _exit(98);
    stack_low = (unsigned long)low;
    stack_done = stack_low + reserve - ((commit + 4095) & ~4095ul);
    mprotect((void *)stack_done, stack_low + reserve - stack_done, PROT_READ | PROT_WRITE);
#ifdef CX_LOADER
    unsigned *jump = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (jump == MAP_FAILED) _exit(98);
    jump[0] = 0x9100003f; /* mov sp, x1 */
    jump[1] = 0xaa0203f3; /* mov x19, x2 */
    jump[2] = 0xd63f0000; /* blr x0 */
    jump[3] = 0xd61f0260; /* br x19 */
    __builtin___clear_cache((char *)jump, (char *)(jump + 4));
    if (mprotect(jump, 4096, PROT_READ | PROT_EXEC)) _exit(98);
    ((void (*)(void *, unsigned long, void (*)(int)))jump)(start, stack_low + reserve - 64, exit);
#else
    register void *f __asm__("x9") = start;
    register unsigned long top __asm__("x10") = stack_low + reserve - 64;
    register void (*end)(int) __asm__("x19") = exit;
    __asm__ volatile("mov sp, x10\nblr x9\nblr x19\n" : : "r"(f), "r"(top), "r"(end) : "x0", "x30", "memory");
#endif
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
    /* Windows moves an image that allows it, and such an image has to say where its addresses are */
    unsigned long want = u64(pe + 48), moved = u16(pe + 94) & 0x40 ? 0x310000000ul : 0;
    base = mmap((void *)(want + moved), size, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (base != (unsigned char *)(want + moved)) return refuse("the image base is not free");
    image_size = size;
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
    for (unsigned at = u32(pe + 176), end = at + u32(pe + 180); moved && at < end;) { /* the relocation table */
        unsigned page = u32(base + at), n = u32(base + at + 4);
        if (n < 8 || n > end - at) return refuse("bad relocation block");
        for (unsigned k = 8; k < n; k += 2) {
            unsigned r = u16(base + at + k), to = page + (r & 4095);
            if (!(r >> 12)) continue;
            if (r >> 12 != 10 || to > size - 8) return refuse("unknown relocation");
            unsigned long v = u64(base + to) + moved;
            memcpy(base + to, &v, 8);
        }
        at += n;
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
    protect(pe);
    struct sigaction act;
    memset(&act, 0, sizeof act);
    act.sa_sigaction = trap;
    act.sa_flags = SA_SIGINFO | SA_ONSTACK;
    static char other[65536];
    stack_t alt = {other, 0, sizeof other};
    sigaltstack(&alt, 0);
    sigaction(SIGTRAP, &act, 0);
    sigaction(SIGILL, &act, 0);
    sigaction(SIGSEGV, &act, 0);
    sigaction(SIGBUS, &act, 0);
    prog_argc = argc - 1;
    prog_argv = argv + 1;
    enter((void *)(base + u32(pe + 40)), u64(pe + 96), u64(pe + 104));
}
