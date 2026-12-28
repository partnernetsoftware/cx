/* Linux packet mode makes each write observable even with one writer. */
#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

int main(void) {
    int fd[2];
    char b[64];
    /* O_DIRECT on a pipe, independently of whether the header exposes it. */
    if (pipe(fd) || fcntl(fd[1], F_SETFL, 16384 | O_NONBLOCK) || fcntl(fd[0], F_SETFL, O_NONBLOCK)) return 1;
    FILE *out = fdopen(fd[1], "w");
    if (!out || fprintf(out, "line=%09d\n", 73) != 15 || fflush(out)) return 2;
    if (read(fd[0], b, sizeof b) != 15 || memcmp(b, "line=000000073\n", 15)) return 3;
    if (fputs("end", out) < 0 || fflush(out) || read(fd[0], b, sizeof b) != 3 || memcmp(b, "end", 3)) return 4;
    if (fclose(out) || close(fd[0])) return 5;
    /* The first string outgrows the local sink; the third outgrows the mapping. */
    static char text[100001], got[100000];
    for (int i = 0; i < 100000; i++) text[i] = 'A' + i % 26;
    FILE *large = tmpfile();
    if (!large || fprintf(large, "<%s:%s:%s>", text, text, text) != 300004 || fseek(large, 0, SEEK_SET)) return 6;
    if (fgetc(large) != '<') return 7;
    for (int i = 0; i < 3; i++) {
        if (fread(got, 1, sizeof got, large) != sizeof got || memcmp(got, text, sizeof got)) return 8;
        if (fgetc(large) != (i == 2 ? '>' : ':')) return 9;
    }
    if (fgetc(large) != EOF || !feof(large) || fclose(large)) return 10;
    puts("one packet per call; long fields in order");
    return 0;
}
