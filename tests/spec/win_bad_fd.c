#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char **argv) {
    const int invalid = 12345;
    char byte = 'x';
    long rc;
    if (argc < 2 || argc > 3) return 2;
    errno = 0;
    switch (argv[1][0]) {
    case 'c': rc = close(invalid); break;
    case 'd': {
        int fd = open(argc == 3 ? argv[2] : "win-bad-fd.tmp", O_WRONLY | O_CREAT | O_TRUNC, 0600);
        if (fd < 0 || close(fd) != 0) return 3;
        errno = 0;
        rc = close(fd);
        break;
    }
    case 'r': rc = read(invalid, &byte, 1); break;
    case 'w': rc = write(invalid, &byte, 1); break;
    case 's': rc = lseek(invalid, 0, SEEK_SET); break;
    default: return 2;
    }
    if (rc != -1 || errno != EBADF) {
        printf("WIN_BAD_FD case=%c rc=%ld errno=%d FAIL\n", argv[1][0], rc, errno);
        return 1;
    }
    printf("WIN_BAD_FD case=%c rc=-1 errno=EBADF PASS\n", argv[1][0]);
    return 0;
}
