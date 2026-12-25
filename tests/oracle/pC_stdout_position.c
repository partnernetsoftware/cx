// covers: C99-7.19
/* stdout on a file: ftell counts the characters that are still in the buffer, and fseek and rewind write them
 * out first, so that the text after them goes to the new place. The file takes the descriptor of stdout, so the
 * results go to stderr. */
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#ifndef O_BINARY
#define O_BINARY 0      /* on Windows: fseek to 2 has no meaning in a text stream */
#endif

int main(void) {
    static const char *name = "pC_stdout_position.tmp";
    long at[8];
    int rc[3];
    fflush(stdout);
    close(1);
    int fd = open(name, O_RDWR | O_CREAT | O_TRUNC | O_BINARY, 0644); /* the lowest free descriptor */
    if (fd != 1) return 1;
    at[0] = ftell(stdout);
    printf("12345");
    at[1] = ftell(stdout);
    putchar('6');
    puts("78");
    at[2] = ftell(stdout);
    rc[0] = fseek(stdout, 2, SEEK_SET);
    at[3] = ftell(stdout);
    fputs("AB", stdout);
    at[4] = ftell(stdout);
    rc[1] = fseek(stdout, 1, SEEK_CUR);
    fputc('C', stdout);
    at[5] = ftell(stdout);
    rc[2] = fseek(stdout, 0, SEEK_END);
    at[6] = ftell(stdout);
    for (int i = 0; i < 700; i++) printf("%09d\n", i);     /* more than one buffer */
    at[7] = ftell(stdout);
    rewind(stdout);
    printf("Z");
    fflush(stdout);
    char b[32];
    lseek(fd, 0, SEEK_SET);
    int n = (int)read(fd, b, 31);
    b[n < 0 ? 0 : n] = 0;
    for (int i = 0; i < 8; i++) fprintf(stderr, "%ld ", at[i]);
    fprintf(stderr, "%d %d %d\n[%s]\n", rc[0], rc[1], rc[2], b);
    fprintf(stderr, "%ld bytes\n", (long)lseek(fd, 0, SEEK_END));
    close(fd);
    unlink(name);
    return 0;
}
