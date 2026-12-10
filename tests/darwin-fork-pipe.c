#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int pfd[2];
    if (pipe(pfd) != 0) { fprintf(stderr, "FAIL pipe\n"); return 1; }
    if (write(pfd[1], "ok", 2) != 2) { fprintf(stderr, "FAIL write\n"); return 2; }
    char buf[4];
    if (read(pfd[0], buf, 2) != 2 || buf[0] != 'o' || buf[1] != 'k') {
        fprintf(stderr, "FAIL read\n"); return 3;
    }
    close(pfd[0]);
    close(pfd[1]);
    int pid = fork();
    if (pid < 0) { fprintf(stderr, "FAIL fork\n"); return 4; }
    if (pid == 0) _exit(7);
    int st = 0;
    if (waitpid(pid, &st, 0) != pid) { fprintf(stderr, "FAIL waitpid\n"); return 5; }
    int code = (st >> 8) & 0xff;
    if (code != 7) { fprintf(stderr, "FAIL exit_code=%d\n", code); return 6; }
    printf("DARWIN_FORK_PIPE PASS\n");
    return 0;
}
