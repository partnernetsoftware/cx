/* popen and pclose: both directions, the wait status, several streams open together, and failure. */
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static int code(int st) {
    return st == -1 ? -1 : WIFEXITED(st) ? WEXITSTATUS(st) : WIFSIGNALED(st) ? 1000 + WTERMSIG(st) : -2;
}

static void lines(FILE *f) {
    char b[32];
    while (fgets(b, sizeof b, f)) printf("<%.*s>\n", (int)strcspn(b, "\n"), b);
}

int main(void) {
    static const int codes[] = {0, 1, 7, 127, 255};
    char b[64];
    FILE *f, *g;
    int i;
    long long sum = 0;

    f = popen("echo one; echo 'two  words'; printf tail", "r");
    if (!f) return 1;
    lines(f);
    printf("eof %d error %d\n", feof(f) != 0, ferror(f) != 0);
    printf("read %d\n", pclose(f));

    for (i = 0; i < 5; i++) {
        snprintf(b, sizeof b, "exit %d", codes[i]);
        f = popen(b, i & 1 ? "r" : "w");
        printf("%s: %d\n", b, f ? code(pclose(f)) : -9);
    }
    f = popen("kill -9 $$", "r");
    printf("signal %d\n", f ? code(pclose(f)) : -9);
    f = popen("/nonexistent/program 2>/dev/null", "r");
    printf("no program %d\n", f ? code(pclose(f)) : -9);

    fflush(stdout);
    f = popen("while read a b; do echo \"$b-$a\"; done; exit 3", "w");
    if (!f) return 2;
    fprintf(f, "%d %s\n", 1, "x");
    fputs("2 y\n", f);
    printf("write %d\n", code(pclose(f)));

    /* 200000 bytes: more than the pipe and the stream hold */
    f = popen("i=0; while [ $i -lt 4000 ]; do echo 0123456789012345678901234567890123456789012345678; i=$((i+1)); done", "r");
    if (!f) return 3;
    while ((i = fgetc(f)) != EOF) sum += i;
    i = pclose(f);
    printf("large %lld %d\n", sum, i);

    /* Each status belongs to its stream. */
    fflush(stdout);
    f = popen("cat; exit 4", "w");
    g = popen("cat >/dev/null; exit 5", "w");
    if (!f || !g) return 4;
    fputs("first\n", f);
    i = code(pclose(g));
    printf("nested %d", code(pclose(f)));
    printf(" %d\n", i);
    f = popen("exit 6", "r");
    g = popen("echo second; exit 8", "r");
    if (!f || !g) return 5;
    lines(g);
    printf("order %d", code(pclose(f)));
    printf(" %d\n", code(pclose(g)));

    i = waitpid(-1, &i, 0);
    printf("child left %d %d\n", i, errno == ECHILD);
    return 0;
}
