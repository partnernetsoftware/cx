/* Native win/x86_64 and win/arm64: what a program started with TZ set sees of it.
 * Prints one line:
 *   getenv=V win32=V hour=HH fstat=D
 * V is TZ from getenv and from GetEnvironmentVariableA ("-" when absent), HH the local hour of
 * 1000000000 (2001-09-09 01:46:40 UTC), D the seconds between fstat's st_mtime of a file written
 * now and time(), 0 when they are less than two minutes apart, "none" when fstat is not there
 * (ENOSYS: --via-tape on Windows), "error" when the file could not be written or asked.  D never
 * changes the exit status. */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

extern void *LoadLibraryA(const char *);
extern void *GetProcAddress(void *, const char *);
typedef unsigned int (__attribute__((ms_abi)) *getenv_fn)(const char *, char *, unsigned int);

int main(void) {
    const char *name = "win-tz-probe.tmp", *e = getenv("TZ");
    char crt[64], win[64] = "-", hour[8] = "?";
    time_t t = 1000000000;
    struct stat st;
    void *k = LoadLibraryA("kernel32.dll");
    getenv_fn f = k ? (getenv_fn)GetProcAddress(k, "GetEnvironmentVariableA") : 0;
    struct tm *tm;
    long d = 0;
    int fd;
    const char *no = 0;
    snprintf(crt, sizeof crt, "%s", e ? e : "-");
    if (!f) return 2;
    if (f("TZ", win, sizeof win) >= sizeof win) return 3;
    if (!win[0]) strcpy(win, "-");
    tm = localtime(&t);
    if (!tm) return 4;
    snprintf(hour, sizeof hour, "%02d", tm->tm_hour);
    fd = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    errno = 0;
    if (fd < 0 || write(fd, "x", 1) != 1) no = "error";
    else if (fstat(fd, &st)) no = errno == ENOSYS ? "none" : "error";
    else d = (long)(st.st_mtime - time(0));
    if (fd >= 0) {
        close(fd);
        unlink(name);
    }
    if (d > -120 && d < 120) d = 0;
    printf("getenv=%s win32=%s hour=%s fstat=", crt, win, hour);
    if (no) puts(no); else printf("%ld\n", d);
    return 0;
}
