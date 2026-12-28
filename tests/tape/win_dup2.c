#include <errno.h>
#include <unistd.h>

/* A handle that is not open is an error of the call. The C library of Windows ends a program for it unless a handler for
 * invalid parameters is set. */
int main(void) {
    if (dup2(1, 1) != 1) return 1;
    errno = 0;
    if (dup2(-1, -1) != -1) return 2;
    return errno == EBADF ? 0 : 3;
}
