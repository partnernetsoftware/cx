#include <stdio.h>
#ifdef _WIN32
int main(void) {
    printf("win_skip_posix_execl\n");
    return 0;
}
#else
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    int st = 0;
    fflush(stdout);
    pid_t p1 = fork();
    if (p1 == 0) {
        execl("/bin/echo", "echo",
              "a1", "a2", "a3", "a4", "a5", "a6", "a7", "a8", "a9", "a10",
              (char *)0);
        _exit(127);
    }
    if (p1 < 0 || waitpid(p1, &st, 0) != p1 || !WIFEXITED(st) || WEXITSTATUS(st) != 0)
        return 1;

    fflush(stdout);
    pid_t p2 = fork();
    if (p2 == 0) {
        execlp("echo", "echo",
               "p1", "p2", "p3", "p4", "p5", "p6", "p7", "p8", "p9", "p10",
               (char *)0);
        _exit(127);
    }
    if (p2 < 0 || waitpid(p2, &st, 0) != p2 || !WIFEXITED(st) || WEXITSTATUS(st) != 0)
        return 2;

    printf("execl_varargs_ok\n");
    return 0;
}
#endif
