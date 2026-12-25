// covers: C99-7.19
/* fflush of a stream that reads (POSIX): the descriptor goes back to the position of the stream, so the next
 * reader of the same open file continues where the stream stopped. Characters read ahead are not lost. */
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

int main(void) {
    static const char *name = "pT_fflush_input.tmp";
    char b[16];
    FILE *f = fopen(name, "wb");
    if (!f) return 1;
    for (int i = 0; i < 3000; i++) fprintf(f, "%04d", i);
    fclose(f);
    int in = open(name, O_RDONLY);
    close(in);
    f = fopen(name, "rb");                              /* gets the same descriptor, the lowest free one */
    if (in < 0 || !f) return 1;
    for (int i = 0; i < 10; i++) fgetc(f);
    printf("%d", fflush(f));
    printf(" %ld\n", (long)lseek(in, 0, SEEK_CUR));
    printf("%d", (int)read(in, b, 4));
    b[4] = 0;
    printf(" %s", b);
    printf(" %d", fseek(f, (long)lseek(in, 0, SEEK_CUR), SEEK_SET)); /* POSIX: needed after the other reader */
    printf(" %ld", ftell(f));
    printf(" %c\n", fgetc(f));
    fclose(f);

    close(0);                                           /* the same with stdin, as for a child process */
    int fd = open(name, O_RDONLY);
    if (fd != 0) return 1;
    for (int i = 0; i < 6; i++) getchar();
    printf("%d", fflush(stdin));
    printf(" %ld", (long)lseek(fd, 0, SEEK_CUR));
    printf(" %c\n", getchar());
    close(fd);
    remove(name);
    return 0;
}
