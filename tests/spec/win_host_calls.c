/* Windows host calls that the command-line driver (src/cx_cli_host.cx) makes: stat with the UCRT record, directory listing, a
   prototype inside a block, a process started suspended. Run by tools/check-win-host-calls.cx. */
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static int fail(const char *what, long v) {
    printf("WIN_HOST_CALLS FAIL %s v=%ld errno=%d\n", what, v, errno);
    return 1;
}

static long long ticks(void) {
    int QueryPerformanceCounter(void *count);
    int QueryPerformanceFrequency(void *freq);
    long long freq = 0, count = 0;
    if (!QueryPerformanceFrequency((void *)&freq) || freq <= 0 || !QueryPerformanceCounter((void *)&count)) return -1;
    return count;
}

/* fstat through the C runtime: the file open at FD, then no file at all. */
static int open_file(const char *path) {
    struct stat st;
    int fd = open(path, O_RDONLY);
    if (fd < 0) return fail("open", fd);
    memset(&st, 0, sizeof st);
    if (fstat(fd, &st) || st.st_size != 13 || (st.st_mode & S_IFMT) != S_IFREG) return fail("fstat", (long)st.st_size);
    close(fd);
    errno = 0;
    if (fstat(fd, &st) != -1 || errno != EBADF) return fail("fstat of a closed file", 0);
    return 0;
}

static int started(const char *self) {
    unsigned int ResumeThread(void *thread);
    unsigned int WaitForSingleObject(void *process, unsigned int ms);
    int GetExitCodeProcess(void *process, unsigned int *code);
    int CloseHandle(void *h);
    int __cxrt_win_spawn_suspend(char *cmd, void *si, void *pi);
    char cmd[1200];
    unsigned long long si[13];
    void *pi[3];
    unsigned int code = 0;
    memset(si, 0, sizeof si);
    memset(pi, 0, sizeof pi);
    si[0] = sizeof si;
    snprintf(cmd, sizeof cmd, "\"%s\" child", self);
    if (!__cxrt_win_spawn_suspend(cmd, si, pi)) return -1;
    unsigned int before = WaitForSingleObject(pi[0], 200); /* 258: it must not run yet */
    ResumeThread(pi[1]);
    unsigned int after = WaitForSingleObject(pi[0], 10000);
    GetExitCodeProcess(pi[0], &code);
    CloseHandle(pi[1]);
    CloseHandle(pi[0]);
    return before == 258u && after == 0 ? (int)code : -2;
}

int main(int argc, char **argv) {
    if (argc == 2 && !strcmp(argv[1], "child")) return 23;
    if (argc != 3) return 2;
    /* argv[1] a directory holding only the 13-byte file argv[2] */
    char path[1200];
    struct stat st;
    snprintf(path, sizeof path, "%s/%s", argv[1], argv[2]);
    if (sizeof st != 56) return fail("record", (long)sizeof st);
    memset(&st, 0, sizeof st);
    if (stat(path, &st) || st.st_size != 13 || (st.st_mode & S_IFMT) != S_IFREG) return fail("file", (long)st.st_size);
    if (st.st_mtime < 1600000000) return fail("mtime", (long)st.st_mtime);
    if (open_file(path)) return 1;
    if (stat(argv[1], &st) || !S_ISDIR(st.st_mode)) return fail("dir", (long)st.st_mode);
    snprintf(path, sizeof path, "%s/missing", argv[1]);
    errno = 0;
    if (stat(path, &st) != -1 || errno != ENOENT) return fail("missing", 0);
    void *d = opendir(argv[1]);
    if (!d) return fail("opendir", 0);
    struct dirent *e;
    int seen = 0, other = 0;
    while ((e = readdir(d))) {
        if (!strcmp(e->d_name, argv[2])) seen++;
        else if (strcmp(e->d_name, ".") && strcmp(e->d_name, "..")) other++;
    }
    closedir(d);
    if (seen != 1 || other) return fail("readdir", seen * 100 + other);
    errno = 0;
    if (opendir(path) || errno != ENOENT) return fail("opendir missing", 0);
    long long t = ticks();
    if (t < 0 || ticks() < t) return fail("ticks", 0);
    int rc = started(argv[0]);
    if (rc != 23) return fail("suspended child", rc);
    puts("WIN_HOST_CALLS PASS");
    return 0;
}
