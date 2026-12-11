#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#ifndef F_SETFL
#define F_SETFL 4
#endif

int main(int argc, char **argv) {
    if (argc == 3) {
        FILE *file = fopen(argv[1], "w");
        if (!file || fwrite("pending", 1, 7, file) != 7) return 15;
        if (argv[2][0] == 'e') exit(17);
        if (argv[2][0] == 'i') _Exit(17);
        return 17;
    }
    int fd[2];
    if (signal(SIGPIPE, SIG_IGN) == SIG_ERR || pipe(fd) != 0) return 1;
    int reused = fd[1];
    if (close(fd[0]) != 0) return 2;
    FILE *out = fdopen(fd[1], "w");
    if (!out || fwrite("x", 1, 1, out) != 1 || ferror(out)) return 3;
    if (fflush(out) != EOF || errno != EPIPE || !ferror(out)) return 4;
    clearerr(out);
    if (ferror(out) || fwrite("y", 1, 1, out) != 1) return 5;
    if (fclose(out) != EOF || errno != EPIPE) return 6;
    if (pipe(fd) != 0 || fd[1] != reused) return 7;
    if (fcntl(fd[0], F_SETFL, O_NONBLOCK) != 0) return 8;
    out = fdopen(fd[1], "w");
    if (!out || ferror(out) || fwrite("o", 1, 1, out) != 1 || fprintf(out, "%s", "k") != 1) return 9;
    char text[3] = {0, 0, 0};
    if (read(fd[0], text, 2) != -1 || errno != EAGAIN) return 10;
    if (fflush(0) != 0 || read(fd[0], text, 2) != 2 || text[0] != 'o' || text[1] != 'k') return 11;
    if (fwrite("z", 1, 1, out) != 1 || fclose(out) != 0) return 12;
    if (read(fd[0], text, 2) != 1 || text[0] != 'z' || read(fd[0], text, 2) != 0) return 13;
    if (close(fd[0]) != 0) return 14;
    puts("ARM64_FILE_STREAM_PASS");
    return 0;
}
