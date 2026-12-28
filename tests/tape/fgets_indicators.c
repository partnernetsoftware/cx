/* Linux: EAGAIN after a prefix, and EOF after a previous write error. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void) {
    int fd[2];
    char b[16];
    if (pipe(fd) || fcntl(fd[0], F_SETFL, O_NONBLOCK)) return 1;
    FILE *in = fdopen(fd[0], "r");
    if (!in || write(fd[1], "part", 4) != 4) return 2;
    if (fgets(b, sizeof b, in) != b || strcmp(b, "part") || errno != EAGAIN || !ferror(in) || feof(in)) return 3;
    if (fgets(b, sizeof b, in) || !ferror(in)) return 4;
    clearerr(in);
    if (write(fd[1], "ab", 2) != 2 || close(fd[1])) return 5;
    if (fputc('x', in) != EOF || !ferror(in)) return 6;
    if (fgets(b, sizeof b, in) != b || strcmp(b, "ab") || !ferror(in) || !feof(in)) return 7;
    if (fgets(b, sizeof b, in) || fclose(in)) return 8;
    puts("partial lines keep indicators");
    return 0;
}
