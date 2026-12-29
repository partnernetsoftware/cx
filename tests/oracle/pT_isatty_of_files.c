/* oracle: a file on disk and a closed descriptor are no terminals. */
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

#define NAME "cx_isatty_of_files.tmp"

int main(void) {
    int fd = open(NAME, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (fd < 0) return 1;
    int file = isatty(fd);
    close(fd);
    int closed = isatty(fd);
    unlink(NAME);
    printf("%d %d\n", file, closed);
    printf("%s\n", isatty(fd) ? "terminal" : "no terminal");
    return 0;
}
