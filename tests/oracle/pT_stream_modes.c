/* C99 7.19.5.4 to 7.19.5.6: freopen, setvbuf and setbuf.  What an unbuffered stream reads or writes is seen through a second
 * descriptor of the same open file. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

static char name[2][256];
static int at; /* the descriptor of the stream under test */

static long size_of(const char *path) {
    FILE *f = fopen(path, "rb");
    long n = -1;
    if (f) {
        fseek(f, 0, SEEK_END);
        n = ftell(f);
        fclose(f);
    }
    return n;
}

static void put(const char *path, const char *text) {
    FILE *f = fopen(path, "wb");
    if (!f) {
        fprintf(stderr, "fopen wb failed: %s\n", path);
        exit(1);
    }
    fputs(text, f);
    fclose(f);
}

static void show(const char *path) {
    char b[64];
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "fopen rb failed: %s\n", path);
        exit(1);
    }
    size_t n = fread(b, 1, sizeof b - 1, f);
    b[n] = 0;
    fprintf(stderr, "[%s]\n", b);
    fclose(f);
}

/* the next character, and where the file is then */
static void next(FILE *f) {
    int c = fgetc(f);
    fprintf(stderr, " %c %ld", c, (long)lseek(at, 0, SEEK_CUR));
}

int main(void) {
    static char own[BUFSIZ];
    char line[32];
    int fd = dup(1), pid = getpid();
    FILE *f, *g;
    const char *tmp = getenv("TMPDIR");
    if (!tmp || !tmp[0]) tmp = "/tmp";
    dup2(1, 2); /* the results go to standard output through the unbuffered stream */
    snprintf(name[0], sizeof name[0], "%s/cx_modes_a_%d.txt", tmp, pid);
    snprintf(name[1], sizeof name[1], "%s/cx_modes_b_%d.txt", tmp, pid);
    put(name[0], "first\nsecond\nthird\n");
    put(name[1], "0123456789");

    /* a stream of the program: the same pointer, the new file, the old status gone */
    f = fopen(name[0], "r");
    while (fgetc(f) != EOF) {}
    fprintf(stderr, "%d ", feof(f) != 0);
    g = freopen(name[1], "r", f);
    fprintf(stderr, "%d %d", g == f, feof(f));
    fprintf(stderr, " %c\n", fgetc(f));
    ungetc('x', f);
    g = freopen(name[0], "a", f);
    fprintf(stderr, "%d %ld", g == f, ftell(f));
    fprintf(stderr, " %d\n", fputs("tail\n", f) >= 0);
    fclose(f);
    show(name[0]);

    /* no such file: null, and errno says why */
    f = fopen(name[1], "r");
    errno = 0;
    g = freopen("cx_modes_none/x", "r", f);
    fprintf(stderr, "%d %d\n", g == 0, errno == ENOENT);

    /* input without a buffer reads what is asked for; with one it reads ahead */
    f = fdopen(at = open(name[1], O_RDONLY), "r");
    fprintf(stderr, "%d", setvbuf(f, 0, _IONBF, 0));
    next(f);
    ungetc('y', f);
    fprintf(stderr, " %c", fgetc(f));
    next(f);
    clearerr(f);
    next(f);
    fprintf(stderr, "\n");
    fclose(f);
    f = fdopen(at = open(name[1], O_RDONLY), "r");
    setbuf(f, 0);
    fprintf(stderr, "%s", fgets(line, 4, f));
    fprintf(stderr, " %ld\n", lseek(at, 0, SEEK_CUR));
    fclose(f);
    f = fdopen(at = open(name[1], O_RDONLY), "r");
    setbuf(f, own);
    next(f);
    fprintf(stderr, "\n");
    fclose(f);
    fprintf(stderr, "%d\n", setvbuf(stdin, 0, 77, 0) != 0);

    /* standard input, and standard output in its three modes */
    fprintf(stderr, "%d", freopen(name[0], "r", stdin) == stdin);
    fprintf(stderr, " %d", scanf("%31s", line));
    fprintf(stderr, " %s %d", line, getchar());
    fprintf(stderr, " %ld\n", (long)lseek(0, 0, SEEK_CUR) > 0);
    g = freopen(name[1], "w", stdout);
    fprintf(stderr, "%d", g == stdout);
    fprintf(stderr, " %d", setvbuf(stdout, own, _IOFBF, sizeof own));
    printf("ab\ncd");
    fprintf(stderr, " %ld", size_of(name[1]));
    fflush(stdout);
    fprintf(stderr, " %ld", size_of(name[1]));
    fclose(stdout);
    fprintf(stderr, "\n");
    dup2(fd, 1);
    remove(name[0]);
    remove(name[1]);
    return 0;
}
