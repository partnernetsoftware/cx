#include <errno.h>
#include <stdio.h>
#include <unistd.h>

int main(void) {
    int fd[2];
    int saved = dup(1);
    if (saved < 0 || pipe(fd) != 0 || fflush(stdout) != 0) return 2;
    if (dup2(fd[0], 1) != 1 || putchar('x') != 'x') return 3;
    errno = 0;
    int failed = fflush(stdout);
    int err = errno;
    int marked = ferror(stdout) != 0;
    if (dup2(saved, 1) != 1) return 4;
    close(saved);
    close(fd[0]);
    close(fd[1]);
    int recovered = putchar('y') == 'y' && fflush(0) == 0;
    int sticky = ferror(stdout) != 0;
    clearerr(stdout);
    int cleared = ferror(stdout) == 0;
    printf(" flush=%d errno=%d marked=%d sticky=%d cleared=%d recovered=%d\n",
           failed, err, marked, sticky, cleared, recovered);
    return !(failed == EOF && err == EBADF && marked && sticky && cleared && recovered);
}
