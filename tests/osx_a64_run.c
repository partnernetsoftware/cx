/* Run a program of cx for osx/arm64 on Linux arm64 (usually under qemu-aarch64): osx_a64_run PROGRAM [ARG...]
 * Maps the segments, binds ___error, _fcntl and _openat, turns every svc #0x80 into a trap and answers the few system calls the checks
 * need.  It shows what the generated code does with registers and stack; it is no substitute for macOS.
 * Exit status: the program's; 97 for a system call or import it does not have, 98 for a file it cannot load. */
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

enum { UC_REGS = 184, UC_PC = 440, UC_PSTATE = 448 }; /* struct ucontext of Linux arm64 */

static int *error_location(void) { return &errno; }

static int open_flags(int f) {
    int r = f & 3;
    if (f & 4) r |= O_NONBLOCK;
    if (f & 8) r |= O_APPEND;
    if (f & 0x200) r |= O_CREAT;
    if (f & 0x400) r |= O_TRUNC;
    if (f & 0x800) r |= O_EXCL;
    if (f & 0x1000000) r |= O_CLOEXEC;
    return r;
}

static long file_control(int fd, int cmd, long arg) {
    if (cmd != 50) return fcntl(fd, cmd, (int)arg);
    char link[40]; /* F_GETPATH */
    snprintf(link, sizeof link, "/proc/self/fd/%d", fd);
    long n = readlink(link, (char *)arg, 1023);
    if (n < 0) return -1;
    ((char *)arg)[n] = 0;
    return 0;
}

static void on_svc(int sig, siginfo_t *info, void *context) {
    char *uc = (char *)context;
    long *x = (long *)(uc + UC_REGS);
    long r;
    switch (x[16]) {
    case 1: _exit((int)x[0]);
    case 3: r = read((int)x[0], (void *)x[1], (size_t)x[2]); break;
    case 4: r = write((int)x[0], (void *)x[1], (size_t)x[2]); break;
    case 5: r = open((const char *)x[0], open_flags((int)x[1]), (int)x[2]); break;
    case 6: r = close((int)x[0]); break;
    case 10: r = unlink((const char *)x[0]); break;
    case 20: r = getpid(); break;
    case 54: r = -1; errno = 25; break; /* no terminal */
    case 59: r = execve((const char *)x[0], (char **)x[1], (char **)x[2]); break;
    case 73: r = munmap((void *)x[0], (size_t)x[1]); break;
    case 90: r = dup2((int)x[0], (int)x[1]); break;
    case 92: r = file_control((int)x[0], (int)x[1], x[2]); break;
    case 128: r = rename((const char *)x[0], (const char *)x[1]); break;
    case 339: { /* only the mode, at its place in struct stat of macOS */
        struct stat st;
        r = fstat((int)x[0], &st);
        if (!r) *(unsigned short *)(x[1] + 4) = (unsigned short)st.st_mode;
        break;
    }
    case 197: r = (long)mmap((void *)x[0], (size_t)x[1], (int)x[2], (int)(x[3] & 0x13) | (x[3] & 0x1000 ? MAP_ANONYMOUS : 0), (int)x[4], x[5]); break;
    case 199: r = lseek((int)x[0], x[1], (int)x[2]); break;
    default:
        fprintf(stderr, "osx_a64_run: system call %ld\n", x[16]);
        _exit(97);
    }
    long *state = (long *)(uc + UC_PSTATE);
    if (r == -1) { x[0] = errno; *state |= 1L << 29; } /* the carry flag marks a failure */
    else { x[0] = r; *state &= ~(1L << 29); }
    *(long *)(uc + UC_PC) += 4;
}

static long lib_fcntl(long fd, long cmd, long arg) { return file_control((int)fd, (int)cmd, arg); }
static long lib_openat(long dir, long path, long flags, long mode) {
    return openat((int)dir == -2 ? AT_FDCWD : (int)dir, (const char *)path, open_flags((int)flags), (int)mode);
}
/* An entry of a variadic libSystem function: argument register REG from the stack, then a jump to FN. */
static void *variadic_entry(int reg, long fn) {
    unsigned *w = (unsigned *)mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    w[0] = 0xf94003e0u | (unsigned)reg; /* ldr xREG, [sp] */
    w[1] = 0x58000070u; /* ldr x16, .+12 */
    w[2] = 0xd61f0200u; /* br x16 */
    w[4] = (unsigned)fn; w[5] = (unsigned)(fn >> 32);
    mprotect(w, 4096, PROT_READ | PROT_EXEC);
    return w;
}

static unsigned word(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24; }
static unsigned long wide(const unsigned char *p) { return word(p) | (unsigned long)word(p + 4) << 32; }
static unsigned long uleb(const unsigned char **p) {
    unsigned long v = 0;
    int shift = 0;
    do { v |= (unsigned long)(**p & 127) << shift; shift += 7; } while (*(*p)++ & 128);
    return v;
}

int main(int argc, char **argv, char **envp) {
    int fd = argc > 1 ? open(argv[1], O_RDONLY) : -1;
    long size = fd < 0 ? 0 : lseek(fd, 0, SEEK_END);
    if (size < 32) return 98;
    unsigned char *file = (unsigned char *)mmap(0, (size_t)size, PROT_READ, MAP_PRIVATE, fd, 0);
    if (file == (unsigned char *)MAP_FAILED || word(file) != 0xfeedfacfu) return 98;
    unsigned long seg[8], len[8], entry = 0, base = 0;
    int prot[8], nseg = 0;
    const unsigned char *bind = 0, *end = 0, *cmd = file + 32;
    for (unsigned n = word(file + 16); n--; cmd += word(cmd + 4)) {
        if (word(cmd) == 0x19) { /* LC_SEGMENT_64 */
            if (nseg == 8) return 98;
            unsigned long at = wide(cmd + 24), bytes = wide(cmd + 32);
            seg[nseg] = at; len[nseg] = bytes; prot[nseg++] = (int)word(cmd + 60);
            if (!at) continue; /* __PAGEZERO */
            if (!base) base = at;
            /* 0x10: MAP_FIXED */
            if (mmap((void *)at, bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | 0x10, -1, 0) != (void *)at) return 98;
            memcpy((void *)at, file + wide(cmd + 40), wide(cmd + 48));
            if (at == base)
                for (unsigned *w = (unsigned *)at; w < (unsigned *)(at + bytes); w++)
                    if (*w == 0xd4001001u) *w = 0xd4200000u; /* svc #0x80 -> brk #0 */
        }
        if (word(cmd) == 0x80000022u) { bind = file + word(cmd + 16); end = bind + word(cmd + 20); } /* LC_DYLD_INFO_ONLY */
        if (word(cmd) == 0x80000028u) entry = wide(cmd + 8); /* LC_MAIN */
    }
    const char *name = "";
    unsigned long slot = 0;
    while (bind < end) {
        int op = *bind++;
        if ((op & 0xf0) == 0x40) { name = (const char *)bind; bind += strlen(name) + 1; }
        else if ((op & 0xf0) == 0x70) slot = seg[op & 15] + uleb(&bind);
        else if ((op & 0xf0) == 0x80) slot += uleb(&bind);
        else if ((op & 0xf0) == 0x90) {
            void *fn = !strcmp(name, "___error") ? (void *)error_location : !strcmp(name, "_fcntl") ? variadic_entry(2, (long)lib_fcntl) :
                       !strcmp(name, "_openat") ? variadic_entry(3, (long)lib_openat) : 0;
            if (!fn) { fprintf(stderr, "osx_a64_run: import %s\n", name); return 97; }
            *(void **)slot = fn;
            slot += 8;
        }
    }
    for (int i = 0; i < nseg; i++)
        if (seg[i]) mprotect((void *)seg[i], len[i], prot[i]);
    struct sigaction act;
    memset(&act, 0, sizeof act);
    act.sa_sigaction = on_svc;
    act.sa_flags = SA_SIGINFO | SA_NODEFER;
    if (sigaction(SIGTRAP, &act, 0)) return 98;
    char *apple[1];
    apple[0] = 0;
    exit(((int (*)(int, char **, char **, char **))(base + entry))(argc - 1, argv + 1, envp, apple));
}
