/* C library functions called through a pointer, the calls that Windows programs get from the UCRT among them.  Every
   file is in the directory given as the first argument.  Prints a line for each wrong result; the exit status counts them. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

typedef ssize_t (*Write)(int, const void *, size_t);
typedef ssize_t (*Read)(int, void *, size_t);
typedef off_t (*Seek)(int, off_t, int);
typedef int (*Open)(const char *, int, ...);
struct calls { int n; Write w; Read r; Seek s; };

static int bad, fd;
static char name[512], other[512], guard[64];
Write file_scope = write;
static Write file_static = write;

static void same(const char *what, long long got, long long want) {
    if (got != want) { printf("%s: %lld, not %lld\n", what, got, want); bad++; }
}
static long long size(void) { return (long long)lseek(fd, 0, SEEK_END); }
static void put(const char *what, Write w) {
    long long before = size();
    same(what, w(fd, "xyz", 3), 3);
    same(what, size() - before, 3);
}
static void get(const char *what, Read r) {
    memset(guard, '#', 64);
    lseek(fd, 1, SEEK_SET);
    same(what, r(fd, guard + 16, 5), 5);
    for (int i = 0; i < 64; i++) same(what, guard[i], i >= 16 && i < 21 ? "yzxyz"[i - 16] : '#');
}
static void seek(const char *what, Seek s) {
    lseek(fd, 2, SEEK_SET);
    same(what, s(fd, 3, SEEK_CUR), 5);
    same(what, s(fd, -1, SEEK_END), size() - 1);
    same(what, s(fd, 1, SEEK_SET), 1);
}
static double mixed(double a, int b, double c, long long d, float e) { return a + b * 10 + c * 100 + d * 1000 + e * 10000; }

int main(int argc, char **argv) {
    struct calls c;
    Write list[2];
    struct stat st, st2;
    if (argc != 2) return 100;
    snprintf(name, sizeof name, "%s/import-1.bin", argv[1]);
    snprintf(other, sizeof other, "%s/import-2.bin", argv[1]);

    Open o = open;
    fd = o(name, O_RDWR | O_CREAT | O_TRUNC, 0600);
    same("open", fd >= 0, 1);
    close(fd);
    fd = o(name, O_RDWR); /* 0600 above: the file can be written */
    same("open again", fd >= 0, 1);

    Write w = write;
    Read r = read;
    Seek s = lseek;
    static Write local_static;
    local_static = write;
    c.n = 1; c.w = write; c.r = read; c.s = lseek;
    list[0] = write; list[1] = file_scope;
    put("write by name", write);
    put("write local", w);
    put("write file scope", file_scope);
    put("write file static", file_static);
    put("write local static", local_static);
    put("write member", c.w);
    put("write array", list[argc - 1]);
    put("write choice", argc > 1 ? write : 0);
    same("write local call", w(fd, "12", 2), 2);
    same("write member call", c.w(fd, "1234", 4), 4);
    same("write array call", list[0](fd, "1", 1), 1);
    same("write file scope call", file_scope(fd, "123", 3), 3);
    same("bytes written", size(), 34);
    get("read", r);
    get("read member", c.r);
    get("read argument", read);
    seek("lseek", s);
    seek("lseek member", c.s);
    seek("lseek argument", lseek);
    same("equal", w == write && file_scope == write && file_static == w && c.w == w && list[0] == list[1] && r == read && s == lseek && o == open, 1);
    same("not equal", (void *)w == (void *)r, 0);

    int (*sync)(int) = fsync;
    int (*shut)(int) = close;
    int (*about)(int, struct stat *) = fstat;
    same("fstat", about(fd, &st), 0);
    same("st_size", st.st_size, 34);
    same("fsync", sync(fd), 0);
    same("close", shut(fd), 0);
    int (*path_about)(const char *, struct stat *) = stat;
    same("stat", path_about(name, &st2), 0);
    same("stat size", st2.st_size, 34);
    int (*reach)(const char *, int) = access;
    same("access", reach(name, 0), 0);
    same("access none", reach(other, 0), -1);
    int (*mode)(const char *, mode_t) = chmod;
    same("chmod", mode(name, 0400), 0);
    same("read only", access(name, 2), -1);
    same("chmod back", mode(name, 0600), 0);
    int (*move)(const char *, const char *) = rename;
    int (*drop)(const char *) = unlink;
    same("rename", move(name, other), 0);
    same("renamed", access(other, 0) == 0 && access(name, 0) == -1, 1);
    same("unlink", drop(other), 0);
    int (*make)(const char *, mode_t) = mkdir;
    int (*gone)(const char *) = rmdir;
    int (*enter)(const char *) = chdir;
    char *(*where)(char *, size_t) = getcwd;
    char here[512], there[512];
    same("getcwd", where(here, sizeof here) == here && getcwd(there, sizeof there) && !strcmp(here, there), 1);
    same("getcwd short", where(there, 2) == 0, 1);
    same("mkdir", make(name, 0700), 0);
    same("chdir", enter(name), 0);
    same("moved", where(there, sizeof there) && strcmp(here, there) != 0, 1);
    same("chdir back", enter(here), 0);
    same("rmdir", gone(name), 0);
    same("getpid", (long long)getpid(), (long long)(0, getpid)());

#if !defined(__aarch64__) /* the default arm64 back end refuses the address of these */
    void *(*get_memory)(size_t) = malloc;
    void *(*get_zero)(size_t, size_t) = calloc;
    void *(*change)(void *, size_t) = realloc;
    void (*release)(void *) = free;
    char *p = get_memory(10), *q = get_zero(100, 7);
    memcpy(p, "123456789", 10);
    p = change(p, 100000);
    same("realloc", strcmp(p, "123456789"), 0);
    same("calloc", q[0] + q[699], 0);
    release(p);
    release(q);
    double (*power)(double, double) = pow;
    same("pow", power(2, 10) == 1024.0, 1);
#endif
    char *(*env)(const char *) = getenv;
    same("getenv", env("PATH") == getenv("PATH"), 1);
    time_t (*now)(time_t *) = time;
    time_t t = time(0), t2;
    same("time", now(&t2) - t < 3 && t2 >= t, 1);
    double (*scale)(double, int) = ldexp;
    double (*number)(const char *, char **) = strtod;
    long (*integer)(const char *, char **, int) = strtol;
    same("ldexp and strtod", scale(1.5, 3) == 12.0 && number("2.5", 0) == 2.5, 1);
    same("strtol", integer("-7f", 0, 16), -127);
    double (*mix)(double, int, double, long long, float) = mixed;
    same("double and int", mix(1, 2, 3, 4, 5) == 54321.0, 1);
    size_t (*block)(const void *, size_t, size_t, FILE *) = fwrite;
    size_t (*block_in)(void *, size_t, size_t, FILE *) = fread;
    FILE *f = fopen(name, "wb+");
    same("fwrite", (long long)block("abcdef", 2, 3, f), 3);
    rewind(f);
    memset(guard, '#', 64);
    same("fread", (long long)block_in(guard + 16, 1, 4, f), 4);
    same("fread bytes", guard[15] == '#' && !memcmp(guard + 16, "abcd#", 5), 1);
    fclose(f);
    remove(name);
    if (!bad) puts("import pointers: 0 wrong");
    return bad;
}
