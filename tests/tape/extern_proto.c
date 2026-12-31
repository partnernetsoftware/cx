/* A program may declare a libc function itself instead of including its header. Every family of
 * runtime function must then link and behave as it does through the header, on its own name, through
 * a pointer, from a static table and from a block-scope declaration, and a definition later in the
 * file must still win. Returns 0, or the line of the first check that failed. */
typedef unsigned long usize;
extern int *__errno_location(void);
#if defined(__UNISA__)
#include <errno.h>
#else
#define errno (*__errno_location())
#endif

int open(const char *, int, ...);
int openat(int, const char *, int, ...);
int close(int);
long read(int, void *, usize);
long write(int, const void *, usize);
long pread(int, void *, usize, long);
long pwrite(int, const void *, usize, long);
long lseek(int, long, int);
int ftruncate(int, long);
int fsync(int);
int dup(int);
int dup2(int, int);
int dup3(int, int, int);
int fcntl(int, int, ...);
int ioctl(int, unsigned long, ...);
int isatty(int);
int pipe(int *);
int pipe2(int *, int);
int mkdir(const char *, unsigned);
int rmdir(const char *);
int chmod(const char *, unsigned);
int access(const char *, int);
int mkfifo(const char *, unsigned);
int rename(const char *, const char *);
int symlink(const char *, const char *);
long readlink(const char *, char *, usize);
int unlink(const char *);
int unlinkat(int, const char *, int);
int remove(const char *);
int chdir(const char *);
char *getcwd(char *, usize);
char *realpath(const char *, char *);
int mkstemp(char *);
char *mkdtemp(char *);

int getpid(void);
int getppid(void);
unsigned getuid(void);
unsigned geteuid(void);
int kill(int, int);
int setpgid(int, int);
int fork(void);
int waitpid(int, int *, int);
int execve(const char *, char *const *, char *const *);
void _exit(int);

int socket(int, int, int);
int listen(int, int);
int shutdown(int, int);
int connect(int, const void *, unsigned);
long send(int, const void *, usize, int);
long recv(int, void *, usize, int);
long sendto(int, const void *, usize, int, const void *, unsigned);
int setsockopt(int, int, int, const void *, unsigned);
unsigned short htons(unsigned short);

void *mmap(void *, usize, int, int, int, long);
int mprotect(void *, usize, int);
int munmap(void *, usize);
void *malloc(usize);
void *calloc(usize, usize);
void *realloc(void *, usize);
void free(void *);
char *getenv(const char *);
int setenv(const char *, const char *, int);
int unsetenv(const char *);
char *strdup(const char *);
char *strchr(const char *, int);
int strcmp(const char *, const char *);
int memcmp(const void *, const void *, usize);
int atoi(const char *);
void qsort(void *, usize, usize, int (*)(const void *, const void *));

double sqrt(double);
float sqrtf(float);
double floor(double);
double fabs(double);
double sin(double);
double pow(double, double);
double ldexp(double, int);
double atan2(double, double);

int fstatat();            /* no prototype */
int poll(void *, unsigned long, int);

double cos(double);       /* defined below: these must not reach the runtime */
long getsockname(int);

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)
#define FAILS(call, e) do { errno = 0; if ((call) != -1 || errno != (e)) return __LINE__; } while (0)

static int down(const void *a, const void *b) { return *(const int *)b - *(const int *)a; }

static int files(void) {
    char dir[64] = "/tmp/extern_proto_XXXXXX", home[512], buf[512], tmp[] = "tXXXXXX";
    int fd, copy;
    CHECK(getcwd(home, sizeof home) == home && mkdtemp(dir) == dir && !chdir(dir));
    fd = open("a", 0102, 0640);
    CHECK(fd >= 0 && write(fd, "abcdefgh", 8) == 8 && lseek(fd, 2, 0) == 2);
    CHECK(read(fd, buf, 3) == 3 && !memcmp(buf, "cde", 3));
    CHECK(pwrite(fd, "XY", 2, 6) == 2 && pread(fd, buf, 8, 4) == 4 && !memcmp(buf, "efXY", 4));
    CHECK(lseek(fd, 0, 1) == 5 && !ftruncate(fd, 3) && lseek(fd, 0, 2) == 3 && !fsync(fd));
    copy = dup(fd);
    CHECK(copy > fd && dup2(fd, copy) == copy && dup3(fd, copy, 0) == copy && !close(copy));
    CHECK(fcntl(fd, 1) == 0 && !fcntl(fd, 2, 1) && fcntl(fd, 1) == 1 && !isatty(fd) && !close(fd));
    FAILS(close(fd), 9);
    FAILS(ioctl(-1, 0x5401, buf), 9);
    CHECK((fd = openat(-100, "a", 0)) >= 0 && read(fd, buf, 9) == 3 && !close(fd));
    CHECK(!chmod("a", 0400) && !access("a", 4) && !chmod("a", 0600));
    CHECK(!mkdir("d", 0700) && !rename("a", "d/b") && !symlink("d/b", "l"));
    CHECK(readlink("l", buf, sizeof buf) == 3 && !memcmp(buf, "d/b", 3));
    CHECK(realpath("l", buf) == buf && !strcmp(strchr(buf, 0) - 4, "/d/b"));
    FAILS(rmdir("d"), 39);
    FAILS(unlink("none"), 2);
    CHECK(!mkfifo("p", 0600));
    CHECK(!unlinkat(-100, "p", 0));
    CHECK(!unlink("l"));
    CHECK(!remove("d/b"));
    CHECK(!rmdir("d"));
    CHECK((fd = mkstemp(tmp)) >= 0 && !close(fd) && !unlink(tmp));
    CHECK(fstatat(-1, "x", buf, 0) == -1 && errno == 9);
    CHECK(!chdir(home) && !rmdir(dir));
    return 0;
}

static int processes(void) {
    int st = 0, pid, p[2], self = getpid();
    char c = 0;
    char *av[] = { "sh", "-c", "exit 7", 0 }, *none[] = { 0 };
    CHECK(self > 1 && getppid() > 0 && getuid() == geteuid() && !kill(self, 0));
    FAILS(kill(self, 999), 22);
    FAILS(setpgid(-1, -1), 22);
    CHECK(!pipe(p) && poll(0, 0, 0) == 0);
    pid = fork();
    if (!pid) { c = getppid() == self ? 'y' : 'n'; write(p[1], &c, 1); _exit(300); }
    CHECK(pid > 0 && waitpid(pid, &st, 0) == pid && st == (300 & 255) << 8);
    CHECK(read(p[0], &c, 1) == 1 && c == 'y' && !close(p[0]) && !close(p[1]));
    pid = fork();
    if (!pid) { execve("/bin/sh", av, none); _exit(1); }
    CHECK(pid > 0 && waitpid(pid, &st, 0) == pid && st == 7 << 8);
    FAILS(waitpid(pid, &st, 0), 10);
    FAILS(execve("", av, none), 2);
    return 0;
}

static int sockets(void) {
    int one = 1, p[2], s = socket(1, 1, 0);
    char b[4];
    CHECK(s >= 0 && !setsockopt(s, 1, 2, &one, sizeof one) && !close(s) && htons(0x1234) == 0x3412);
    CHECK(!pipe2(p, 02000000) && fcntl(p[0], 1) == 1);
    FAILS(send(p[1], "x", 1, 0), 88);
    FAILS(recv(p[0], b, 1, 0), 88);
    FAILS(sendto(p[1], "x", 1, 0, 0, 0), 88);
    FAILS(listen(p[0], 1), 88);
    FAILS(shutdown(p[0], 2), 88);
    FAILS(connect(-1, b, 4), 9);
    CHECK(!close(p[0]) && !close(p[1]));
    return 0;
}

static int memory(void) {
    int v[] = { 3, 9, 4 };
    char *m = mmap(0, 4096, 3, 0x22, -1, 0), *s;
    int *z = calloc(4, sizeof *z);
    CHECK((long)m > 0 && !m[7] && (m[7] = 5) == 5 && !mprotect(m, 4096, 1) && m[7] == 5 && !munmap(m, 4096));
    errno = 0;
    CHECK((long)mmap(0, 0, 3, 0x22, -1, 0) == -1 && errno == 22);
    CHECK(z && !z[3] && (z = realloc(z, 4096)) && !z[2]);
    free(z);
    CHECK((s = malloc(8)) != 0);
    free(s);
    s = strdup("key=val");
    CHECK(s && !strcmp(strchr(s, '=') + 1, "val"));
    free(s);
    CHECK(!setenv("EXTERN_PROTO", "42", 1) && atoi(getenv("EXTERN_PROTO")) == 42);
    CHECK(!unsetenv("EXTERN_PROTO") && !getenv("EXTERN_PROTO"));
    qsort(v, 3, sizeof *v, down);
    CHECK(v[0] == 9 && v[1] == 4 && v[2] == 3);
    return 0;
}

static int numbers(void) {
    double (*root)(double) = sqrt;
    CHECK(sqrt(2.25) == 1.5 && sqrtf(6.25f) == 2.5f && floor(-1.5) == -2.0 && fabs(-3.0) == 3.0);
    CHECK(sin(0.0) == 0.0 && pow(2.0, 10.0) == 1024.0 && ldexp(3.0, 4) == 48.0 && atan2(0.0, 1.0) == 0.0);
    CHECK(sqrt(4) == 2.0 && root(81.0) == 9.0);
    return 0;
}

static long (*const table[])(int, void *, usize) = { read };
static int (*closer)(int) = close;

static int pointers(void) {
    extern unsigned getgid(void);
    extern unsigned getegid(void);
    int p[2], (*maker)(int *) = pipe;
    int (*opener)(const char *, int, ...) = open;
    long (*putter)(int, const void *, usize) = write;
    char b[2];
    CHECK(!maker(p) && putter(p[1], "ok", 2) == 2 && table[0](p[0], b, 2) == 2 && b[1] == 'k');
    CHECK(!closer(p[0]) && !closer(p[1]) && getgid() == getegid());
    FAILS(closer(p[0]), 9);
    FAILS(opener("extern_proto_none", 0), 2);
    return 0;
}

int main(void) {
    int r;
    volatile double zero = 0; /* the reference compiler folds a constant cos */
    if ((r = files()) || (r = processes()) || (r = sockets()) || (r = memory()) ||
        (r = numbers()) || (r = pointers())) return r;
    CHECK(cos(zero) == 7.0 && getsockname(5) == 12);
    return 0;
}

double cos(double x) { return x + 7.0; }
long getsockname(int fd) { return fd + 7; }
