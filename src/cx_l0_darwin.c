#pragma cx module cx_l0_darwin
#pragma cx export mac_self
#pragma cx export mac_lock
#pragma cx export mac_clone
#pragma cx export mac_random
#pragma cx export mac_dir
#pragma cx export mac_access
#pragma cx export mac_chmod
#pragma cx export mac_link
#pragma cx export mac_limit
#pragma cx export mac_stack
#pragma cx export mac_fault
#include <stdint.h>
#include <signal.h>
#pragma cx import "libSystem" _NSGetExecutablePath
#pragma cx import "libSystem" flock
#pragma cx import "libSystem" fork
#pragma cx import "libSystem" arc4random_buf
#pragma cx import "libSystem" __getdirentries64
#pragma cx import "libSystem" faccessat
#pragma cx import "libSystem" fchmodat
#pragma cx import "libSystem" readlinkat
#pragma cx import "libSystem" getrlimit
#pragma cx import "libSystem" setrlimit
#pragma cx import "libSystem" pthread_self
#pragma cx import "libSystem" pthread_get_stackaddr_np
#pragma cx import "libSystem" pthread_get_stacksize_np
#pragma cx import "libSystem" pthread_kill
#pragma cx import "libSystem" pthread_sigmask
int _NSGetExecutablePath(char *, unsigned *);
int flock(int, int);
int fork(void);
void arc4random_buf(void *, unsigned long);
long __getdirentries64(int, void *, unsigned long, long *);
int faccessat(int, const char *, int, int);
int fchmodat(int, const char *, unsigned short, int);
long readlinkat(int, const char *, char *, unsigned long);
int getrlimit(int, void *);
int setrlimit(int, const void *);
void *pthread_self(void);
void *pthread_get_stackaddr_np(void *);
unsigned long pthread_get_stacksize_np(void *);
int pthread_kill(void *, int);
int pthread_sigmask(int, const unsigned *, unsigned *);

uintptr_t mac_stack(uint64_t *size) {
    void *thread = pthread_self();
    *size = pthread_get_stacksize_np(thread);
    return (uintptr_t)pthread_get_stackaddr_np(thread);
}
int mac_self(char *out, unsigned *cap) { return _NSGetExecutablePath(out, cap); }
int mac_lock(int fd, int how) { return flock(fd, how); }
int mac_clone(void) { return fork(); }
/* out receives n bytes. */
void mac_random(void *out, unsigned long n) { arc4random_buf(out, n); }
/* p has n bytes; off is a non-null position result. */
long mac_dir(int fd, void *p, unsigned long n, long *off) { return __getdirentries64(fd, p, n, off); }
/* path is a non-null terminated name. */
int mac_access(int fd, const char *path, int mode) { return faccessat(fd, path, mode, 0); }
/* path is a non-null terminated name. */
int mac_chmod(int fd, const char *path, int mode) { return fchmodat(fd, path, mode, 0); }
long mac_link(int fd, const char *path, char *buf, unsigned long cap) { return readlinkat(fd, path, buf, cap); }
/* Each non-null argument holds two 64-bit limits. */
int mac_limit(int res, const void *next, void *old) {
    if (old && getrlimit(res, old)) return -1;
    return next ? setrlimit(res, next) : 0;
}
int mac_fault(void) {
    unsigned mask = 0, bit = 1u << (SIGFPE - 1);
    struct sigaction action = {0};
    int rc = pthread_sigmask(SIG_BLOCK, 0, &mask);
    if (rc) return rc;
    if (sigaction(SIGFPE, 0, &action)) return -1;
    if ((mask & bit) || action.sa_handler == SIG_IGN) {
        struct sigaction reset = {0};
        reset.sa_handler = SIG_DFL;
        if (sigaction(SIGFPE, &reset, 0)) return -1;
        rc = pthread_sigmask(SIG_UNBLOCK, &bit, 0);
        if (rc) return rc;
    }
    return pthread_kill(pthread_self(), SIGFPE);
}
