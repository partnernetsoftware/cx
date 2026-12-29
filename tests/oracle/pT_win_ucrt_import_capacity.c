/* One program that reaches more distinct UCRT imports than the Windows tables used to hold: 40 on the
 * default win/x86_64 back end (limit 39 before) and 34 import thunks on Tape (limit 32 before).  Every
 * call checks its result, so an import bound to the wrong slot shows up. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#ifdef _WIN32
extern unsigned GetLastError(void);
extern void Sleep(unsigned);
extern long long _get_osfhandle(int);
extern int _setmode(int, int);
extern int _set_fmode(int);
extern int _open_osfhandle(long long, int);
extern long long _spawnv(int, const char *, const char *const *);
#endif

/* The Tape Windows runtime answers fstat and setenv with ENOSYS; the calls still count as imports. */
static int windows_enosys(void) {
#ifdef _WIN32
    return errno == ENOSYS;
#else
    return 0;
#endif
}

static int heap(void) {
    char *p = malloc(10), *q = calloc(1, 10);
    if (!p || !q) return 0;
    memcpy(p, "abcdefghi", 10);
    p = realloc(p, 2000);
    int ok = p && !strcmp(p, "abcdefghi") && q[9] == 0;
    free(p);
    free(q);
    return ok;
}

static int strings(void) {
    char x[16] = "abc", y[16];
    memcpy(y, x, 4);
    memmove(y + 1, y, 4);
    memset(x, 'z', 2);
    return strlen(y) == 4 && !strcmp(y, "aabc") && !strncmp(x, "zzcQ", 3) && memcmp(x, y, 2) > 0;
}

static int files(void) {
    char cwd[4096], dir[64], b[8] = "";
    struct stat s, t;
    if (!getcwd(cwd, sizeof cwd)) return 0;
    snprintf(dir, sizeof dir, "cx_ucrt_cap_%d", (int)getpid());
    if (mkdir(dir, 0755) || chdir(dir)) return 0;
    int f = open("a", O_RDWR | O_CREAT | O_TRUNC, 0644);
    int ok = f >= 0;
    ok = write(f, "hey", 3) == 3 && ok;
    ok = lseek(f, 1, SEEK_SET) == 1 && ok;
    ok = read(f, b, 3) == 2 && !strcmp(b, "ey") && ok;
    ok = fsync(f) == 0 && ok;
    ok = (fstat(f, &s) == 0 ? s.st_size == 3 : windows_enosys()) && ok;
    ok = close(f) == 0 && ok;
    ok = stat("a", &t) == 0 && t.st_size == 3 && ok;
    ok = rename("a", "b") == 0 && ok;
    ok = access("b", 0) == 0 && ok;
    errno = 0;
    ok = access("a", 0) == -1 && errno == ENOENT && ok;
    ok = unlink("b") == 0 && ok;
    ok = chdir(cwd) == 0 && ok;
    return rmdir(dir) == 0 && ok;
}

static int times(void) {
    if (setenv("TZ", "UTC0", 1) != 0 && !windows_enosys()) return 0;
    time_t t = 86400 * 200, r;
    struct tm g = *gmtime(&t);
    struct tm l = *localtime(&t);
    r = mktime(&l);
    return g.tm_year == 70 && g.tm_yday == 200 && r == t && time(0) > t;
}

static int environment(void) {
    if (getenv("CX_UCRT_CAP")) return 0;
    if (setenv("CX_UCRT_CAP", "v1", 1)) return windows_enosys();
    const char *v = getenv("CX_UCRT_CAP");
    return v && !strcmp(v, "v1");
}

static int windows(void) {
#ifdef _WIN32
    /* binary mode is what the start-up code already set */
    int fmode = _set_fmode(0x8000), mode = _setmode(1, 0x8000);
    errno = 0;
    const char *av[] = {"cx_no_such_program", 0};
    Sleep(0);
    if (_get_osfhandle(1) == -1) return 0;
    return fmode == 0 && mode == 0x8000 && _open_osfhandle(-1, 0) == -1 && _spawnv(0, av[0], av) == -1 &&
           GetLastError() < 65536u;
#else
    return 1;
#endif
}

int main(void) {
    puts("start");
    printf("heap %d\n", heap());
    printf("strings %d\n", strings());
    printf("files %d\n", files());
    printf("times %d\n", times());
    printf("environment %d\n", environment());
    fflush(stdout);
    printf("windows %d\n", windows());
    putchar('.');
    putchar('\n');
    fflush(stdout);
#if defined(_WIN32) && defined(__aarch64__)
    return 0; /* the default win/arm64 table has no _exit; its 34 names never reached the old limit */
#else
    _exit(0);
#endif
}
