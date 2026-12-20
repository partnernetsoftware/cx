/* 33-op family oracle for Darwin #pragma cx import "libSystem" <sym>.
 * On Darwin (osx/x86_64 & osx/arm64), declares 33 representative libSystem
 * operations via #pragma cx import "libSystem" (including per-arch x86_64
 * $INODE64 bindings, 0..4 fixed args, 4 variadic calls, errno via __error(),
 * and an unused nonexistent import that must not enter the Mach-O bind table).
 * On non-Darwin targets, pragmas remain inert and the program prints skip.
 */
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <sys/stat.h>

#pragma cx import "libSystem" getpid
#pragma cx import "libSystem" getppid
#pragma cx import "libSystem" getuid
#pragma cx import "libSystem" geteuid
#pragma cx import "libSystem" getgid
#pragma cx import "libSystem" getegid
#pragma cx import "libSystem" clock
#pragma cx import "libSystem" __error
#pragma cx import "libSystem" close
#pragma cx import "libSystem" dup
#pragma cx import "libSystem" dup2
#pragma cx import "libSystem" isatty
#pragma cx import "libSystem" fsync
#pragma cx import "libSystem" rmdir
#pragma cx import "libSystem" unlink
#pragma cx import "libSystem" chdir
#pragma cx import "libSystem" access
#pragma cx import "libSystem" chmod
#pragma cx import "libSystem" mkdir
#pragma cx import "libSystem" pipe
#pragma cx import "libSystem" umask
#pragma cx import "libSystem" read
#pragma cx import "libSystem" write
#pragma cx import "libSystem" lseek
#pragma cx import "libSystem" ftruncate
#pragma cx import "libSystem" poll
#pragma cx import "libSystem" stat x86_64="stat$INODE64" arm64="stat"
#pragma cx import "libSystem" fstat x86_64="fstat$INODE64" arm64="fstat"
#pragma cx import "libSystem" readlink
#pragma cx import "libSystem" open
#pragma cx import "libSystem" fcntl
#pragma cx import "libSystem" ioctl
#pragma cx import "libSystem" openat
#pragma cx import "libSystem" unlinkat
#pragma cx import "libSystem" cx_unused_nonexistent_libsystem_sym

#ifdef __APPLE__
int getpid(void);
int getppid(void);
unsigned int getuid(void);
unsigned int geteuid(void);
unsigned int getgid(void);
unsigned int getegid(void);
unsigned long clock(void);
int *__error(void);
int close(int fd);
int dup(int fd);
int dup2(int oldfd, int newfd);
int isatty(int fd);
int fsync(int fd);
int rmdir(const char *path);
int unlink(const char *path);
int chdir(const char *path);
int access(const char *path, int mode);
int chmod(const char *path, unsigned short mode);
int mkdir(const char *path, unsigned short mode);
int pipe(int fds[2]);
unsigned short umask(unsigned short cmask);
long read(int fd, void *buf, unsigned long n);
long write(int fd, const void *buf, unsigned long n);
long lseek(int fd, long off, int whence);
int ftruncate(int fd, long len);
int poll(void *fds, unsigned int nfds, int timeout);
int stat(const char *path, struct stat *st);
int fstat(int fd, struct stat *st);
long readlink(const char *path, char *buf, unsigned long n);
int open(const char *path, int oflag, ...);
int fcntl(int fd, int cmd, ...);
int ioctl(int fd, unsigned long req, ...);
int openat(int fd, const char *path, int oflag, ...);
int unlinkat(int fd, const char *path, int flag);
int cx_unused_nonexistent_libsystem_sym(void);
#endif

int main(void) {
#ifndef __APPLE__
    printf("DARWIN_IMPORT_FAMILY skip-non-darwin\n");
    return 0;
#else
    int ok = 1;
    if (getpid() <= 0 || getppid() < 0) ok = 0;
    unsigned int u = getuid() + geteuid() + getgid() + getegid();
    (void)u;
    (void)clock();
    int pfd[2];
    if (pipe(pfd) != 0) return 1;
    if (write(pfd[1], "hi", 2) != 2) ok = 0;
    char buf[8];
    if (read(pfd[0], buf, 2) != 2 || buf[0] != 'h' || buf[1] != 'i') ok = 0;
    int d = dup(pfd[0]);
    if (d < 0 || dup2(pfd[0], d) != d) ok = 0;
    (void)isatty(pfd[0]);
    int fl = fcntl(pfd[0], 3); /* F_GETFL */
    if (fl < 0) ok = 0;
    if (poll(0, 0, 0) != 0) ok = 0;
    close(d); close(pfd[0]); close(pfd[1]);
    struct stat st;
    if (stat(".", &st) != 0 || !S_ISDIR(st.st_mode)) ok = 0;
    int dfd = open(".", 0);
    if (dfd < 0) ok = 0;
    else {
        struct stat st2;
        if (fstat(dfd, &st2) != 0 || st2.st_ino != st.st_ino) ok = 0;
        int sub = openat(dfd, ".", 0);
        if (sub < 0) ok = 0; else close(sub);
        close(dfd);
    }
    if (access(".", 0) != 0) ok = 0;
    if (chdir(".") != 0) ok = 0;
    unsigned short om = umask(022);
    umask(om);
    /* Error + errno via __error() */
    *__error() = 0;
    if (unlink("/nonexistent_cx_import_test_path") != -1 || *__error() != 2) ok = 0;
    *__error() = 0;
    if (rmdir("/nonexistent_cx_import_test_path") != -1 || *__error() != 2) ok = 0;
    *__error() = 0;
    if (chmod("/nonexistent_cx_import_test_path", 0644) != -1 || *__error() != 2) ok = 0;
    *__error() = 0;
    if (mkdir("/nonexistent_cx_import_test_path/sub", 0755) != -1 || *__error() != 2) ok = 0;
    *__error() = 0;
    if (readlink("/nonexistent_cx_import_test_path", buf, sizeof buf) != -1 || *__error() != 2) ok = 0;
    *__error() = 0;
    if (lseek(-1, 0, 0) != -1 || *__error() != 9) ok = 0;
    *__error() = 0;
    if (ftruncate(-1, 0) != -1 || *__error() != 9) ok = 0;
    *__error() = 0;
    if (fsync(-1) != -1 || *__error() != 9) ok = 0;
    *__error() = 0;
    if (ioctl(-1, 0, 0) != -1 || *__error() != 9 || errno != 9) ok = 0;
    errno = 0;
    if (rename("/nonexistent_cx_import_a", "/nonexistent_cx_import_b") != -1 || errno != 2 || *__error() != 2) ok = 0;
    errno = 0;
    if (unlinkat(-2, "/nonexistent_cx_import_test_path", 0) != -1 || errno != 2 || *__error() != 2) ok = 0;
    printf("DARWIN_IMPORT_FAMILY ok=%d ops=35\n", ok);
    return ok ? 0 : 1;
#endif
}
