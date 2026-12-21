/* Input that a stream has read ahead from a pipe, a socket or a FIFO cannot be put back, so ftell, fseek,
 * fflush and a write must leave it readable, and closing the stream must not leave it to a later one.
 * Linux only. The numbers returned name the case that failed. */
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

#ifdef __aarch64__
enum { NR_SOCKETPAIR = 199, NR_SHUTDOWN = 210, NR_MKNODAT = 33 };
#else
enum { NR_SOCKETPAIR = 53, NR_SHUTDOWN = 48, NR_MKNODAT = 259 };
#endif

static int cannot_seek(FILE *f) {
    int whence[3] = { SEEK_SET, SEEK_CUR, SEEK_END };
    errno = 0;
    if (ftell(f) != -1 || errno != ESPIPE) return 0;
    for (int i = 0; i < 3; i++) {
        errno = 0;
        if (fseek(f, 0, whence[i]) != -1 || errno != ESPIPE) return 0;
    }
    return 1;
}

static int at_end(FILE *f) { return fgetc(f) == EOF && feof(f) && !ferror(f); }

static int is_line(FILE *f, const char *want) {
    char b[32];
    return fgets(b, sizeof b, f) && !strcmp(b, want);
}

static int pipe_with(const char *text) {
    int p[2], n = (int)strlen(text);
    if (pipe(p) || write(p[1], text, n) != n) return -1;
    close(p[1]);
    return p[0];
}

static int check_pipe(void) {
    char rest[16];
    FILE *f = fdopen(pipe_with("0123456789"), "r");
    if (!f || fgetc(f) != '0' || !cannot_seek(f)) return 10;
    if (ungetc('x', f) != 'x' || !cannot_seek(f) || fflush(f) || fgetc(f) != 'x') return 11;
    if (fread(rest, 1, sizeof rest, f) != 9 || memcmp(rest, "123456789", 9) || !at_end(f)) return 12;
    return fclose(f) ? 13 : 0;
}

static int vput(FILE *f, const char *format, ...) {
    va_list ap;
    int n;
    va_start(ap, format);
    n = vfprintf(f, format, ap);
    va_end(ap);
    return n;
}

/* NO_PUTC: for a compiler that refuses putc by name. */
static int put_ok(FILE *f, int by) {
    if (by == 0) return fputs("ok\n", f) >= 0;
    if (by == 1) return fprintf(f, "%s\n", "ok") == 3;
    if (by == 2) return vput(f, "%s\n", "ok") == 3;
    if (by == 3) return fwrite("ok\n", 1, 3, f) == 3;
#ifndef NO_PUTC
    if (by == 5) return putc('o', f) == 'o' && putc('k', f) == 'k' && putc('\n', f) == '\n';
#endif
    return fputc('o', f) == 'o' && fputc('k', f) == 'k' && fputc('\n', f) == '\n';
}

/* The other side sends two lines and says that it will send no more, but still reads. BY names the function
 * that writes the first line, as in put_ok. HOW: 0 writes at once, 1 after ftell and fseek, 2 after fflush,
 * 3 through a stream of its own, as C asks for, 4 after ungetc. */
static int check_socket(int how, int by) {
    char reply[16];
    int s[2];
    FILE *in, *out;
    if (__syscall6(NR_SOCKETPAIR, 1, 1, 0, (long)s, 0, 0) || write(s[1], "one\ntwo\n", 8) != 8) return 20;
    if (__syscall6(NR_SHUTDOWN, s[1], 1, 0, 0, 0, 0)) return 21;
    in = fdopen(s[0], how == 3 ? "r" : "r+");
    out = how == 3 ? fdopen(dup(s[0]), "w") : in;
    if (!in || !out || !is_line(in, "one\n")) return 22;
    if (how == 1 && !cannot_seek(in)) return 23;
    if (how == 2 && fflush(in)) return 24;
    if (how == 4 && ungetc('x', in) != 'x') return 31;
    if (!put_ok(out, by) || fwrite("go\n", 1, 3, out) != 3 || fflush(out)) return 25;
    if (!is_line(in, how == 4 ? "xtwo\n" : "two\n")) return 26;
    if (!at_end(in)) return 27;
    if (fclose(in) || (out != in && fclose(out))) return 28;
    if (read(s[1], reply, sizeof reply) != 6 || memcmp(reply, "ok\ngo\n", 6)) return 29;
    if (read(s[1], reply, sizeof reply) != 0) return 30;
    close(s[1]);
    return 0;
}

/* The other side stays open: a lost line shows as a read that never ends, which the caller limits. */
static int check_open_peer(void) {
    int s[2];
    FILE *f;
    if (__syscall6(NR_SOCKETPAIR, 1, 1, 0, (long)s, 0, 0) || write(s[1], "one\ntwo\n", 8) != 8) return 40;
    f = fdopen(s[0], "r+");
    if (!f || !is_line(f, "one\n") || fputc('k', f) != 'k' || !is_line(f, "two\n")) return 41;
    fclose(f);
    close(s[1]);
    return 0;
}

static int check_fifo(const char *path) {
    char rest[16];
    int fd;
    FILE *f;
    unlink(path);
    if (__syscall6(NR_MKNODAT, -100, (long)path, 0010600, 0, 0, 0)) return 50;
    fd = open(path, O_RDWR);
    unlink(path);
    if (fd < 0 || write(fd, "abcdefghij", 10) != 10) return 51;
    f = fdopen(fd, "r+");
    if (!f || fgetc(f) != 'a' || !cannot_seek(f)) return 52;
    if (fread(rest, 1, 9, f) != 9 || memcmp(rest, "bcdefghij", 9)) return 53;
    return fclose(f) ? 54 : 0;
}

/* Unread input goes with its stream: the next one gets the same descriptor, and stdin the same buffer. */
static int check_reuse(void) {
    int fd = pipe_with("STALE"), again;
    FILE *f = fdopen(fd, "r");
    if (!f || fgetc(f) != 'S' || fclose(f)) return 60;
    again = pipe_with("FRESH");
    if (again != fd) return 61;
    f = fdopen(again, "r");
    if (!f || fgetc(f) != 'F' || fclose(f)) return 62;
    fd = pipe_with("STALE");
    if (dup2(fd, 0) != 0 || getchar() != 'S' || ungetc('x', stdin) != 'x' || fclose(stdin)) return 63;
    close(fd);
    fd = pipe_with("FRESH");
    if (fd != 0 && dup2(fd, 0) != 0) return 64;
    return getchar() != 'F' ? 65 : 0;
}

/* A regular file can go back: a write lands where the program stopped reading, and after fclose another
 * holder of the same open file reads on from there. */
static int check_file(const char *path) {
    char b[16];
    int fd = open(path, O_RDWR | O_CREAT | O_TRUNC, 0600), same = dup(fd);
    FILE *f = fdopen(fd, "r+");
    unlink(path);
    if (!f || same < 0 || write(same, "one\ntwo\nsix\n", 12) != 12 || lseek(same, 0, 0)) return 70;
    if (!is_line(f, "one\n") || fputs("TWO\n", f) < 0 || fflush(f) || !is_line(f, "six\n")) return 71;
    if (fseek(f, 0, SEEK_SET) || !is_line(f, "one\n") || fclose(f)) return 72;
    if (read(same, b, sizeof b) != 8 || memcmp(b, "TWO\nsix\n", 8)) return 73;
    close(same);
    return 0;
}

int main(int argc, char **argv) {
#ifdef NO_PUTC
    int writers = 5;
#else
    int writers = 6;
#endif
    char path[512];
    int ran = 5, rc = check_pipe();
    for (int how = 0; !rc && how < 5; how++)
        for (int by = 0; !rc && by < writers; by++, ran++)
            if ((rc = check_socket(how, by))) rc += how * 100 + by * 1000;
    snprintf(path, sizeof path, "%s.fifo", argv[0]);
    if (!rc) rc = check_open_peer();
    if (!rc) rc = check_fifo(path);
    if (!rc) rc = check_file(path);
    if (!rc) rc = check_reuse();
    if (rc) fprintf(stderr, "STDIO_NONSEEKABLE FAIL case=%d\n", rc);
    else printf("STDIO_NONSEEKABLE PASS cases=%d\n", ran);
    return rc != 0;
}
