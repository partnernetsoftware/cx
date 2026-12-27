/* C99 7.19.5.3 and 7.19.5.4: standard output and standard input opened again for reading and writing. */
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void) {
    char name[64], text[16] = {0}, all[200];
    int fd = dup(1), at = 0;
    snprintf(name, sizeof name, "cx_stream_update_%d.txt", getpid());
    if (freopen(name, "w+", stdout) != stdout) return 1;
    printf("ab%d", 12);
    fputs("cd", stdout);
    rewind(stdout);
    int c = fgetc(stdout), b = ungetc('q', stdout), e = ftell(stdout) == 0;
    b = b == 'q' && fgetc(stdout) == 'q';
    int n = (int)fread(text, 1, 5, stdout);
    c += b << 8 | e << 9;
    at += snprintf(all + at, sizeof all - at, "%x %d %s %d\n", c, n, text, ferror(stdout) != 0);
    clearerr(stdout);
    fseek(stdout, 0, SEEK_END);
    putchar('!');
    fprintf(stdout, "%s", "?");
    fflush(stdout);
    if (freopen(name, "r+", stdin) != stdin) return 2;
    c = getchar();
    fseek(stdin, 1, SEEK_SET);
    n = fputc('X', stdin);
    int k = fprintf(stdin, "%d", 77), m = fputs("Y", stdin) >= 0;
    clearerr(stdin);
    fseek(stdin, 0, SEEK_SET);
    memset(text, 0, sizeof text);
    fgets(text, sizeof text, stdin);
    at += snprintf(all + at, sizeof all - at, "%c %d %d %d %s %d\n", c, n, k, m, text, ferror(stdin) != 0);
    if (freopen(name, "r", stdin) != stdin) return 3;
    n = fputc('Z', stdin);
    k = ferror(stdin) != 0;
    clearerr(stdin);
    m = fprintf(stdin, "%d", 7) < 0;
    at += snprintf(all + at, sizeof all - at, "%d %d %d %d\n", n, k, m, ferror(stdin) != 0);
    fflush(stdout);
    remove(name);
    dup2(fd, 1);
    write(1, all, at);
    return 0;
}
