// covers: C99-7.19
/* Writing to a stream that was opened for reading fails at once and sets the error mark; the stream can still be
 * read, moved and closed. */
#include <errno.h>
#include <stdio.h>

int main(void) {
    static const char *name = "pC_write_input_stream.tmp";
    char b[20];
    FILE *f = fopen(name, "wb");
    if (!f) return 1;
    fputs("0123456789", f);
    fclose(f);
    if (!(f = fopen(name, "rb"))) return 1;
    printf("%c", fgetc(f));
    errno = 0;
    printf(" %d", fputc('X', f));
    printf(" %d %d %ld\n", errno == EBADF, ferror(f) != 0, ftell(f));
    clearerr(f);
    errno = 0;
    printf("%d", fputs("XY", f));
    printf(" %d %d\n", errno == EBADF, ferror(f) != 0);
    clearerr(f);
    errno = 0;
    printf("%d", (int)fwrite("XYZ", 1, 3, f));
    printf(" %d %d\n", errno == EBADF, ferror(f) != 0);
    clearerr(f);
    printf("%d %d", ferror(f), fseek(f, 4, SEEK_SET));
    printf(" %s", fgets(b, sizeof b, f));
    printf(" %d\n", fclose(f));
    remove(name);
    return 0;
}
