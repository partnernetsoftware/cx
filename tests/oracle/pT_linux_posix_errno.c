#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <unistd.h>

#ifndef FIONREAD
#define FIONREAD 0x541b
#endif

static int failed;
static void check(const char *name, int ok) {
    if (!ok) { printf("FAIL %s\n", name); failed++; }
}

#define EXPECT(fn, expr, value, error) do { \
    errno = 0; \
    long result = (long)(expr); \
    int actual = errno; \
    check(fn, result == (value) && actual == (error)); \
} while (0)

static void check_fifo(void) {
    char dir[] = "/tmp/cx-posix-XXXXXX";
    char path[64];
    if (!mkdtemp(dir)) { check("mkdtemp fixture", 0); return; }
    snprintf(path, sizeof path, "%s/fifo", dir);
    struct stat st;
    int made = mkfifo(path, 0600);
    check("mkfifo creates a FIFO", made == 0 && stat(path, &st) == 0 && S_ISFIFO(st.st_mode));
    EXPECT("mkfifo existing", mkfifo(path, 0600), -1, EEXIST);
    check("fifo fixture cleanup", unlink(path) == 0 && rmdir(dir) == 0);
}

static void check_raw(void) {
#ifdef __UNISA__
#if defined(__aarch64__)
    EXPECT("raw close unchanged", __syscall6(57, -1, 0, 0, 0, 0), -EBADF, 0);
#else
    EXPECT("raw close unchanged", __syscall6(3, -1, 0, 0, 0, 0), -EBADF, 0);
#endif
    EXPECT("raw mmap", __mmap(0, 0, 0, 0x22, -1, 0), -EINVAL, 0);
    EXPECT("raw mprotect", __mprotect(1, 4096, 1), -EINVAL, 0);
    EXPECT("raw munmap", __munmap(0, 0), -EINVAL, 0);
#endif
}

int main(void) {
    const char *missing = "/proc/self/fd/-1";
    const char *notdir = "/dev/null/.";
    struct stat st;
    char cwd[4096];
    int fds[2];
    EXPECT("mkdir existing", mkdir(".", 0700), -1, EEXIST);
    EXPECT("unlink missing", unlink(missing), -1, ENOENT);
    EXPECT("stat missing", stat(missing, &st), -1, ENOENT);
    EXPECT("fstat invalid", fstat(-1, &st), -1, EBADF);
    EXPECT("lstat notdir", lstat(notdir, &st), -1, ENOTDIR);
    EXPECT("rename missing", rename(missing, "/proc/self/fd/-2"), -1, ENOENT);
    EXPECT("rmdir notdir", rmdir(notdir), -1, ENOTDIR);
    EXPECT("chdir notdir", chdir(notdir), -1, ENOTDIR);
    EXPECT("chmod missing", chmod(missing, 0700), -1, ENOENT);
    EXPECT("lseek invalid", lseek(-1, 0, SEEK_SET), -1, EBADF);
    EXPECT("dup invalid", dup(-1), -1, EBADF);
    EXPECT("dup2 invalid", dup2(-1, 1), -1, EBADF);
    EXPECT("dup3 invalid", dup3(-1, 1, 0), -1, EBADF);
    int available = 0;
    EXPECT("ioctl invalid fd", ioctl(-1, FIONREAD, &available), -1, EBADF);
    EXPECT("kill invalid signal", kill(getpid(), -1), -1, EINVAL);
    EXPECT("poll empty", poll(0, 0, 0), 0, 0);
    EXPECT("poll positive timeout", poll(0, 0, 1), 0, 0);
    EXPECT("poll invalid buffer", poll(0, 1, 0), -1, EFAULT);
    EXPECT("poll invalid buffer with infinite timeout", poll(0, 1, -1), -1, EFAULT);
    EXPECT("isatty invalid", isatty(-1), 0, EBADF);
    errno = EINVAL;
    char *got = getcwd(cwd, sizeof cwd);
    check("getcwd returns supplied buffer", got == cwd && cwd[0] == '/' && errno == EINVAL);
    errno = 0;
    got = getcwd(cwd, 1);
    check("getcwd short buffer", got == 0 && errno == ERANGE);
    errno = 0;
    got = getcwd(cwd, 0);
    check("getcwd zero size", got == 0 && errno == EINVAL);
    EXPECT("pipe success", pipe(fds), 0, 0);
    EXPECT("isatty pipe", isatty(fds[0]), 0, ENOTTY);
    close(fds[0]); close(fds[1]);
    EXPECT("pipe2 invalid flags", pipe2(fds, -1), -1, EINVAL);
    EXPECT("pipe2 success", pipe2(fds, O_CLOEXEC), 0, 0);
    close(fds[0]); close(fds[1]);
    check_fifo();
    check_raw();
    printf("POSIX_ERRNO failed=%d\n", failed);
    return failed != 0;
}
