/* execl and execlp: argument lists of every length, a direct call, a call through a pointer, and failure.
 * pick() returns a function pointer, which the default backend refuses. */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

typedef int (*exec_list)(const char *, const char *, ...);

static int (*pick(int path))(const char *, const char *, ...) { return path ? execlp : execl; }

static exec_list table[2] = {execl, execlp};

/* the program may repeat the declaration */
extern int execlp(const char *file, const char *arg, ...);
static exec_list again = execlp;

static int code(int st) { return WIFEXITED(st) ? WEXITSTATUS(st) : -1; }

static int reap(pid_t pid) {
    int st = 0;
    return waitpid(pid, &st, 0) == pid ? code(st) : -2;
}

/* The shell prints $0, the number of its arguments and each of them. */
#define SHOW "printf '%s %d' \"$0\" $#; for a; do printf ' [%s]' \"$a\"; done; echo; exit $#"

int main(void) {
    static const char sh[] = "/bin/sh";
    char *none = 0;
    int i;
    if (!getenv("PATH")) return 9;
    for (i = 0; i < 13; i++) {
        pid_t pid;
        fflush(stdout);
        pid = fork();
        if (pid == 0) {
            char digit[2] = {'7', 0};
            switch (i) {
            case 0: close(0); open("/dev/null", O_RDONLY); execl(sh, "sh", (char *)0); break;
            case 1: execl("/bin/echo", "echo", "one", (char *)0); break;
            case 2: execl(sh, "sh", "-c", SHOW, "n0", (char *)0); break;
            case 3: execl(sh, "sh", "-c", SHOW, "n9", "1", "2", "3", "4", "5", "6", digit, "8", "", (char *)0); break;
            case 4: execlp("sh", "sh", "-c", SHOW, "p9", "1", "2", "3", "4", "5", "6", digit, "8", "nine 9", (char *)0); break;
            case 5: execlp("echo", "echo", (char *)0); break;
            case 6: pick(0)(sh, "sh", "-c", SHOW, "q9", "1", "2", "3", "4", "5", "6", digit, "8", "9", (char *)0); break;
            case 7: pick(1)("sh", "sh", "-c", SHOW, "r2", "a", "b", none); break;
            case 8: again("sh", "sh", "-c", SHOW, "o1", "a", (char *)0); break;
            case 9: (*table[1])(sh, "sh", "-c", SHOW, "t1", "a", (char *)0); break;
            case 10: setenv("CX_EXEC_LIST", "kept", 1); execl(sh, "sh", "-c", "echo $CX_EXEC_LIST; exit 5", none); break;
            case 11: execlp("sh", "sh", "-c", SHOW, "u23", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12",
                            "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", (char *)0); break;
            case 12: table[0](sh, "sh", "-c", SHOW, "s1", "a", (char *)0); break;
            }
            _exit(99);
        }
        if (i == 0) {
            int st = reap(pid);
            printf("no argument %d\n", st);
        } else printf("%d exit %d\n", i, reap(pid));
    }
    errno = 0;
    i = execl("/nonexistent/program", "program", "x", (char *)0);
    printf("execl %d %d\n", i, errno == ENOENT);
    errno = 0;
    i = execl("/", "root", (char *)0);
    printf("directory %d %d\n", i, errno == EACCES);
    errno = 0;
    i = execlp("cx-no-such-program", "program", (char *)0);
    printf("execlp %d %d\n", i, errno == ENOENT);
    errno = 0;
    i = execlp("", "empty", (char *)0);
    printf("empty %d %d\n", i, errno == ENOENT);
    errno = 0;
    i = pick(0)("/nonexistent/program", "program", (char *)0);
    printf("pointer %d %d\n", i, errno == ENOENT);
    printf("size %d\n", (int)sizeof execl(sh, sh, (char *)0));
    return 0;
}
