#include <errno.h>
#include <stdio.h>

/* An append stream starts at the end of the file in the C libraries of Linux and macOS, and at 0 in that of Windows (C99 7.19.3p1
 * leaves it open); each write goes to the end in all of them. A write to a stream for reading and a read from one for
 * writing fail with EBADF. */
#ifdef _WIN32
enum { START = 0 };
#else
enum { START = 10 };
#endif

static const char *name = "win_stream_modes.tmp";

static void fill(void) {
    FILE *f = fopen(name, "wb");
    if (f) { fputs("0123456789", f); fclose(f); }
}

static void append(const char *what, FILE *f) {
    char b[40];
    printf("%s: %d", what, ftell(f) == START);
    fputc('A', f);
    printf(" %ld", ftell(f));
    printf(" %d", fseek(f, 3, SEEK_SET));
    fputs("BC", f);
    printf(" %ld", ftell(f));
    printf(" %d", fclose(f));
    f = fopen(name, "rb");
    printf(" %s\n", f && fgets(b, sizeof b, f) ? b : "none");
    if (f) fclose(f);
}

int main(void) {
    fill();
    FILE *f = fopen(name, "ab");
    if (!f) return 1;
    append("fopen", f);
    fill();
    f = fopen(name, "rb");
    if (!f || !(f = freopen(name, "ab", f))) return 2;
    append("freopen", f);
    f = fopen(name, "rb");
    if (!f) return 3;
    errno = 0;
    printf("write: %d", fputc('X', f));
    printf(" %d %d\n", errno == EBADF, ferror(f) != 0);
    fclose(f);
    f = fopen(name, "wb");
    if (!f) return 4;
    errno = 0;
    printf("read: %d", fgetc(f));
    printf(" %d %d\n", errno == EBADF, ferror(f) != 0);
    fclose(f);
    remove(name);
    return 0;
}
