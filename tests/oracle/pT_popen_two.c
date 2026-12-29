// covers: C99-7.19
/* popen: a mode other than "r" and "w" is refused and runs nothing, and a second stream does not keep the pipe
 * of the first one open: "sort" ends when its stream is closed. The program may have closed its standard input and output:
 * the pipe then has their numbers (not on Windows, whose Tape has no dup). */
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void) {
    static const char *const bad[] = {"z", "", "rw", "w+", "rb"};
    for (int i = 0; i < 5; i++) {
        errno = 0;
        FILE *p = popen("echo ran", bad[i]);
        printf("'%s' %d %d\n", bad[i], p == 0, errno == EINVAL);
        if (p) pclose(p);
    }
    fflush(stdout);
    FILE *a = popen("sort", "w"), *b = popen("sort", "w");
    if (!a || !b) return 1;
    fputs("first\n", a);
    int first = pclose(a);
    fputs("second\n", b);
    printf("%d", first);
    printf(" %d\n", pclose(b));
#ifndef _WIN32
    for (int closed = 0; closed < 4; closed++) {
        char line[4][32] = {"", "", "", ""}, copy[40];
        int in = dup(0), out = dup(1), rc[2] = {-2, -2};
        fflush(stdout);
        snprintf(copy, sizeof copy, "cat >&%d", out);
        if (closed & 1) close(0);
        if (closed & 2) close(1);
        a = popen("echo read; echo more", "r");
        if (a) { for (int i = 0; i < 2; i++) if (!fgets(line[i], 32, a)) strcpy(line[i], "none"); rc[0] = pclose(a); }
        b = popen(copy, "w");
        if (b) { fputs("written\n", b); rc[1] = pclose(b); }
        dup2(in, 0); dup2(out, 1); close(in); close(out);
        printf("%d: %.4s %.4s %d %d\n", closed, line[0], line[1], rc[0], rc[1]);
    }
#endif
    return 0;
}
