#include <errno.h>
#include <stdio.h>
#include <unistd.h>

static int (*stream_fd)(FILE *) = fileno;

int main(int argc, char **argv) {
    if (argc != 2) return 1;
    if (fileno(stdin) != 0 || stream_fd(stdout) != 1 || stream_fd(stderr) != 2) return 2;
    FILE *f = fopen(argv[1], "w+b");
    if (!f) return 3;
    int fd = stream_fd(f);
    if (fd < 3 || fileno(f) != fd || write(fd, "cx", 2) != 2) return 4;
    if (fseek(f, 0, SEEK_SET) || fgetc(f) != 'c' || fgetc(f) != 'x') return 5;
    if (fclose(f)) return 6;
    errno = 0;
    if (write(fd, "!", 1) != -1 || errno != EBADF) return 7;
    return 0;
}
