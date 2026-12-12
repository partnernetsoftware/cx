// covers: CX-S-3
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>
#include <string.h>

/* Resolve the command name through PATH before calling the exact-path execv
 * probe. Do not depend on the target's execvp implementation. */
static void exec_from_path(char *const *av) {
    char out[4096];
    size_t cap = sizeof out;
    const char *dir = getenv("PATH");
    while (dir) {
        const char *end = strchr(dir, ':');
        size_t n = end ? (size_t)(end - dir) : strlen(dir);
        if (n < cap) {
            int len = n ? snprintf(out, cap, "%.*s/%s", (int)n, dir, av[0]) :
                snprintf(out, cap, "./%s", av[0]);
            if (len >= 0 && (size_t)len < cap) execv(out, av);
        }
        dir = end ? end + 1 : 0;
    }
}
static int run(char *const *av) {
    int st = 0;
    pid_t p = fork();
    if (p == 0 && av[0][0] != '/') { exec_from_path(av); _exit(127); }
    if (p == 0) { execv(av[0], av); _exit(127); }
    if (p < 0) return -1;
    if (waitpid(p, &st, 0) != p) return -2;
    return WIFEXITED(st) ? WEXITSTATUS(st) : 128;
}
int main(void) {
    char *t[2]; char *s[4];
    t[0] = "/bin/true"; t[1] = 0;
    /* Keep only the command name; run resolves it through PATH in the child. */
    t[0] = strrchr(t[0], '/') + 1;
    s[0] = "/bin/sh"; s[1] = "-c"; s[2] = "exit 3"; s[3] = 0;
    printf("true=%d three=%d\n", run(t), run(s));
    return 0;
}
