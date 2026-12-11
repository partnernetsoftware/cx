// covers: CX-S-3
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
static int run(char *const *av) {
    int st = 0;
    pid_t p = fork();
    if (p == 0) { execv(av[0], av); _exit(127); }
    if (p < 0) return -1;
    if (waitpid(p, &st, 0) != p) return -2;
    return WIFEXITED(st) ? WEXITSTATUS(st) : 128;
}
int main(void) {
    char *t[2]; char *s[4];
    t[0] = "/bin/true"; t[1] = 0;
    s[0] = "/bin/sh"; s[1] = "-c"; s[2] = "exit 3"; s[3] = 0;
    printf("true=%d three=%d\n", run(t), run(s));
    return 0;
}
