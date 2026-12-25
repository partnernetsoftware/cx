// covers: C99-7.19
/* fdopen obeys its mode: with "a" the stream appends, and a mode that the descriptor does not allow is refused.
 * Append of the descriptor shows in the size after a write at the start: 11 for a file of 10. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

static const char *name = "pC_fdopen_mode.tmp";

static void fill(void) {
    FILE *f = fopen(name, "wb");
    if (f) { fputs("0123456789", f); fclose(f); }
}

static void show(void) {
    char b[80];
    FILE *f = fopen(name, "rb");
    size_t n = f ? fread(b, 1, 79, f) : 0;
    b[n] = 0;
    printf("  file '%s'\n", b);
    if (f) fclose(f);
}

static void writes(const char *what, FILE *f) {
    printf("%s: %ld", what, ftell(f));
    fputc('A', f);
    printf(" %ld", ftell(f));
    fprintf(f, "%d", 42);
    printf(" %ld", ftell(f));
    printf(" %d", fseek(f, 3, SEEK_SET));
    printf(" %ld", ftell(f));
    fputs("BC", f);
    printf(" %ld", ftell(f));
    fseek(f, -1, SEEK_CUR);
    fwrite("DEF", 1, 3, f);
    printf(" %ld", ftell(f));
    printf(" %d\n", fclose(f));
    show();
}

int main(void) {
    static const char *const modes[] = {"r", "w", "a", "r+", "w+", "a+", "q", ""};
    static const int access[] = {O_RDONLY, O_WRONLY, O_RDWR};
    FILE *f;
    fill();
    int fd = open(name, O_WRONLY);
    if ((f = fdopen(fd, "ab")) != 0) writes("fdopen", f);
    fill();
    fd = open(name, O_RDWR);
    lseek(fd, 4, SEEK_SET);
    if ((f = fdopen(fd, "wb")) != 0) writes("fdopen w", f);
    for (int i = 0; i < 3; i++) for (int m = 0; m < 8; m++) {
        fill();
        fd = open(name, access[i]);
        errno = 0;
        f = fdopen(fd, modes[m]);
        printf("%d '%s': %d %d", i, modes[m], f != 0, f ? 0 : errno == EINVAL);
        lseek(fd, 0, SEEK_SET);
        printf(" %d", (int)write(fd, "Z", 1));
        printf(" %ld\n", (long)lseek(fd, 0, SEEK_END));
        if (f) fclose(f);
        else close(fd);
    }
    errno = 0;
    f = fdopen(-1, "r");
    printf("%d %d\n", f == 0, errno == EBADF);
    errno = 0;
    f = fdopen(50, "w");
    printf("%d %d\n", f == 0, errno == EBADF);
    remove(name);
    return 0;
}
