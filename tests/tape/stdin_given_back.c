/* The end of a program gives back what it has read ahead of a file on descriptor 0, as with glibc: the next program that
 * has the same input starts at the first byte this one has not taken. Run by tools/check-tape-stdio-rbuf.cx. The child is
 * the program that ends, the parent looks where the descriptor is. */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

enum { SIZE = 20000 };

static void last(void) { getchar(); }

static int part(int way) {
    char text[64];
    int n;
    switch (way) {
    case 0: return 0;
    case 1: getchar(); getchar(); return 0;
    case 2: getchar(); getchar(); getchar(); exit(0);
    case 3: return !fgets(text, sizeof text, stdin);
    case 4: return scanf("%d", &n) != 1;
    case 5: getchar(); ungetc('x', stdin); return 0;
    case 6: return fread(text, 1, 50, stdin) != 50;
    case 7: for (n = 0; n < 9000; n++) getchar(); return 0;
    case 8: while (getchar() != EOF) { } return 0;
    case 9: atexit(last); getchar(); return 0;
    case 10: getchar(); fflush(stdout); _exit(0); /* no end of a stream here */
    }
    return 1;
}

int main(int argc, char **argv) {
    static const long at[] = {0, 2, 3, 10, 9, 0, 50, 9000, SIZE, 2, 8192};
    int bad = 0, cases = sizeof at / sizeof at[0];
    int fd = argc > 1 ? open(argv[1], O_RDWR | O_CREAT | O_TRUNC, 0600) : -1;
    if (fd < 0) return 2;
    for (int i = 0; i < SIZE / 10; i++)
        if (write(fd, "123456789\n", 10) != 10) return 2;
    if (dup2(fd, 0) != 0) return 2;
    for (int way = 0; way < cases; way++) {
        int status = 1;
        if (lseek(0, 0, SEEK_SET) != 0) return 2;
        pid_t child = fork();
        if (child == 0) return part(way);
        if (child < 0 || waitpid(child, &status, 0) != child) return 2;
        long now = (long)lseek(0, 0, SEEK_CUR);
        if (status == 0 && (now == at[way] || way == 10)) continue;
        bad++;
        printf("STDIN_GIVEN_BACK FAIL way=%d status=%d at=%ld want=%ld\n", way, status, now, at[way]);
    }
    unlink(argv[1]);
    printf("STDIN_GIVEN_BACK %s cases=%d\n", bad ? "FAIL" : "PASS", cases);
    return bad != 0;
}
