#include <errno.h>

/* Linux asm-generic numbers for the fixture setup, not the APIs under test. */
enum { RAW_PIPE2 = 59, RAW_READ = 63, RAW_SETITIMER = 103,
       RAW_SIGACTION = 134, RAW_SOCKETPAIR = 199, RAW_CLONE = 220 };

struct kernel_action {
    void *handler;
    unsigned long flags;
    void *restorer;
    unsigned long mask;
};
static volatile int interrupted;
static void alarm_handler(int sig) { interrupted = sig; }

static int try_wait(void) {
    struct kernel_action action;
    action.handler = (void *)alarm_handler;
    action.flags = 0;
    action.restorer = 0;
    action.mask = 0;
    if (__syscall6(RAW_SIGACTION, 14, (long)&action, 0, 8, 0, 0)) return 21;
    int ends[2];
    if (__syscall6(RAW_PIPE2, (long)ends, 0, 0, 0, 0, 0)) return 22;
    long pid = __syscall6(RAW_CLONE, 17, 0, 0, 0, 0, 0);
    if (pid < 0) return 23;
    if (!pid) {
        char ch;
        close(ends[1]);
        if (read(ends[0], &ch, 1) != 0) _exit(99);
        _exit(37);
    }
    close(ends[0]);
    long timer[4];
    timer[0] = 0; timer[1] = 20000;
    timer[2] = 0; timer[3] = 20000;
    if (__syscall6(RAW_SETITIMER, 0, (long)timer, 0, 0, 0, 0)) return 24;
    int status = -1;
    errno = 0;
    if (waitpid(pid, &status, 0) != -1 || errno != EINTR || interrupted != 14 || status != -1) return 25;
    timer[1] = 0; timer[3] = 0;
    if (__syscall6(RAW_SETITIMER, 0, (long)timer, 0, 0, 0, 0)) return 26;
    close(ends[1]);
    long done = waitpid(pid, &status, 0);
    while (done == -1 && errno == EINTR) done = waitpid(pid, &status, 0);
    if (done != pid || status != (37 << 8)) return 27;
    if (waitpid(pid, &status, 0) != -1 || errno != ECHILD) return 28;
    return 0;
}

int main(void) {
    char ch;
    errno = 0;
    if (read(-1, &ch, 1) != -1 || errno != EBADF) return 1;
    errno = 0;
    if (write(-1, &ch, 1) != -1 || errno != EBADF) return 2;
    errno = 0;
    if (close(-1) != -1 || errno != EBADF) return 3;
    errno = 0;
    if (fcntl(-1, 3, 0) != -1 || errno != EBADF) return 4;
    errno = 0;
    if (open("/dev/null/cx-errno", 0) != -1 || errno != ENOTDIR) return 5;
    errno = 0;
    if (openat(-1, "relative-cx-errno", 0, 0) != -1 || errno != EBADF) return 6;
    errno = 123;
    if (__syscall6(RAW_READ, -1, (long)&ch, 1, 0, 0, 0) != -9 || errno != 123) return 7;
    int ends[2];
    if (__syscall6(RAW_PIPE2, (long)ends, 2048, 0, 0, 0, 0)) return 8;
    if (read(ends[0], &ch, 1) != -1 || errno != EAGAIN) return 9;
    errno = 123;
    if (fcntl(ends[0], 3, 0) < 0 || close(ends[1]) || read(ends[0], &ch, 1) != 0 || close(ends[0]) || errno != 123) return 10;
    unsigned long addr[2];
    addr[0] = 0; addr[1] = 0;
    if (connect(-1, addr, sizeof addr) != -1 || errno != EBADF) return 11;
    if (__syscall6(RAW_SOCKETPAIR, 1, 1, 0, (long)ends, 0, 0)) return 12;
    if (recv(ends[0], &ch, 1, 64) != -1 || errno != EAGAIN) return 13;
    ch = 'x';
    if (send(ends[1], &ch, 1, 0) != 1) return 14;
    ch = 0;
    if (recvfrom(ends[0], &ch, 1, 0, 0, 0) != 1 || ch != 'x' || errno != EAGAIN) return 15;
    if (sendto(-1, &ch, 1, 0, 0, 0) != -1 || errno != EBADF) return 16;
    if (close(ends[0]) || close(ends[1])) return 17;
    char cwd[4096];
    if (getcwd(cwd, sizeof cwd) != cwd || cwd[0] != '/') return 18;
    if (getcwd(cwd, 1) != 0 || errno != ERANGE) return 19;
    long huge = 1L << 62;
    if (malloc(huge) != 0 || errno != ENOMEM || calloc(1, huge) != 0 || errno != ENOMEM) return 29;
    char *m = malloc(1);
    if (!m) return 30;
    m[0] = 'z';
    if (realloc(m, huge) != 0 || errno != ENOMEM || m[0] != 'z') return 31;
    free(m);
    int rc = try_wait();
    if (rc != 0) return rc;
    printf("STD_IO_ERRNO PASS target=linux-arm64 waitpid_eintr=1 exit=37\n");
    return 0;
}
