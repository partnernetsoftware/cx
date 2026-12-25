/* popen through pointers, its mode string, and the program's end of the pipe after an exec. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

typedef FILE *(*opener)(const char *, const char *);
static opener open_table[1] = {popen};

/* The default backend refuses a function returning a function pointer; its popen reads for any mode but w. */
static int (*closer(void))(FILE *) { return pclose; }

/* open descriptors marked close-on-exec */
static int marked(void) {
    int fd, n = 0;
    for (fd = 0; fd < 64; fd++) n += fcntl(fd, F_GETFD) == FD_CLOEXEC;
    return n;
}

int main(void) {
    /* macOS has no e, and r+ is a two-way stream there */
#ifdef __linux__
    static const char *const modes[] = {"", "x", "rw", "wr", "rx", "e", "r+"}, *const kept[] = {"r", "re", "w", "ew"};
#else
    static const char *const modes[] = {"", "x"}, *const kept[] = {"r", "w"};
#endif
    char b[16];
    int i;
    FILE *f, *g;
    for (i = 0; i < (int)(sizeof modes / sizeof *modes); i++) {
        errno = 0;
        f = popen("true", modes[i]);
        printf("[%s] %d %d\n", modes[i], f != 0, errno == EINVAL);
        if (f) pclose(f);
    }
    f = open_table[0]("echo pointer; exit 2", "r");
    if (!f || !fgets(b, sizeof b, f)) return 1;
    i = closer()(f);
    printf("%s%d\n", b, WEXITSTATUS(i));

    for (i = 0; i < (int)(sizeof kept / sizeof *kept); i++) {
        int before = marked();
        f = popen("cat </dev/null", kept[i]);
        if (!f) return 2;
        printf("%s %d", kept[i], marked() - before);
        printf(" %d\n", pclose(f));
    }

    /* the second child must not hold the first one's input open */
    fflush(stdout);
    f = popen("cat; exit 4", "w");
    g = popen("cat >/dev/null; exit 5", "w");
    if (!f || !g) return 3;
    fputs("first\n", f);
    i = pclose(f);
    printf("nested %d", WEXITSTATUS(i));
    i = pclose(g);
    printf(" %d\n", WEXITSTATUS(i));

    /* standard input and output closed: the pipe itself takes the numbers the child needs */
    fflush(stdout);
    i = fork();
    if (i == 0) {
        close(0);
        f = popen("echo low; exit 3", "r");
        if (!f || !fgets(b, sizeof b, f)) _exit(20);
        i = pclose(f);
        _exit(b[0] == 'l' && b[2] == 'w' ? WEXITSTATUS(i) : 21);
    }
    waitpid(i, &i, 0);
    printf("closed stdin %d\n", WEXITSTATUS(i));
    i = fork();
    if (i == 0) {
        close(0);
        f = popen("read a; test \"$a\" = in || exit 9; exit 4", "w");
        if (!f) _exit(20);
        fputs("in\n", f);
        i = pclose(f);
        _exit(WEXITSTATUS(i));
    }
    waitpid(i, &i, 0);
    printf("closed stdin write %d\n", WEXITSTATUS(i));
    return 0;
}
