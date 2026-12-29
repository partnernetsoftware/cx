/* fork, fcntl and pipe do not exist on Windows. Code for another system compiles with Tape, and a call that runs gets -1
 * with ENOSYS. Built and run by tools/check-win-host-calls.cx. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

static int bad(const char *name, int result) {
    int error = errno;
    errno = EACCES; /* for the next call to replace */
    if (result == -1 && error == ENOSYS) return 0;
    printf("WIN_ABSENT_CALLS FAIL %s=%d errno=%d\n", name, result, error);
    return 1;
}

int main(void) {
    int ends[2] = {-7, -8}, failed = 0;
    errno = EACCES;
    failed |= bad("fork", (int)fork());
    failed |= bad("fcntl F_DUPFD", fcntl(1, F_DUPFD, 10));
    failed |= bad("fcntl F_GETFD", fcntl(1, F_GETFD));
    failed |= bad("fcntl F_SETFD", fcntl(1, F_SETFD, FD_CLOEXEC));
    failed |= bad("fcntl F_GETFL", fcntl(1, F_GETFL));
    failed |= bad("fcntl F_SETFL", fcntl(1, F_SETFL, O_NONBLOCK));
    failed |= bad("pipe", pipe(ends));
    if (ends[0] != -7 || ends[1] != -8) { printf("WIN_ABSENT_CALLS FAIL pipe wrote %d %d\n", ends[0], ends[1]); failed = 1; }
    return failed;
}
