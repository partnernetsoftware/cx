/* KI-154-N6, N7: a program may define _errno, _read, _write and _close for itself.
 * The library's read, write, close and errno must not reach them.  Exit 0 on success. */
#include <stdio.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>

static int hits;
int *_errno(void) { static int x = 999; hits++; return &x; }
int _read(int fd, void *b, unsigned n) { (void)fd; (void)b; (void)n; hits++; return 0; }
int _write(int fd, const void *b, unsigned n) { (void)fd; (void)b; (void)n; hits++; return 0; }
int _close(int fd) { (void)fd; hits++; return 0; }

int main(void) {
    char b[8];
    if (fopen("no/such/file", "r") || errno != ENOENT) return 1;
    if (read(9999, b, 1) != -1 || errno != EBADF) return 2;
    errno = 0;
    if (write(9999, "x", 1) != -1 || errno != EBADF) return 3;
    errno = 0;
    if (close(9999) != -1 || errno != EBADF) return 4;
    if (unlink("no/such/file") != -1 || errno != ENOENT) return 5;

    int fd = open("own-names.tmp", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0 || write(fd, "ab", 2) != 2 || close(fd) != 0) return 6;
    fd = open("own-names.tmp", O_RDONLY);
    if (fd < 0 || read(fd, b, 8) != 2 || b[1] != 'b' || close(fd) != 0) return 7;
    if (unlink("own-names.tmp") != 0) return 8;

    if (hits != 0) return 9;
    if (_close(1) != 0 || hits != 1) return 10;
    return 0;
}
