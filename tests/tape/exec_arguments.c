/* execv, execve and execvp: this program replaces itself step by step, and each step compares the arguments and the
 * environment that it got.  Windows has one command line for all arguments, so those with spaces, quotes and
 * backslashes and the empty one are the test there.  A file that is not there gives -1 and ENOENT.  With the argument "code"
 * the last step exits with 37, which is then the exit code of the first. */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static char *const texts[] = {"plain", "two words", "", " ", "say \"hi\"", "\"", "back\\slash", "end\\", "two words\\", "two words\\\\",
    "a\\\"b", "a \\\\\" b", "tab\tin", "C:\\Program Files\\x y\\", "\\\\server\\a b", "-x=\"1 2\"", "", "last"};
enum { TEXTS = sizeof texts / sizeof *texts };

int main(int argc, char **argv) {
    int step = argc > 2 ? argv[1][0] - '0' : 0, fail = 0;
    char *mode = argc > 2 ? argv[2] : argc > 1 ? argv[1] : "print", number[2] = {(char)('1' + step), 0};
    if (step) {
        if (argc != TEXTS + 3) { fail++; printf("step %d: %d arguments\n", step, argc); }
        for (int i = 0; i < TEXTS && i + 3 < argc; i++)
            if (strcmp(argv[i + 3], texts[i])) { fail++; printf("step %d argument %d: [%s] for [%s]\n", step, i, argv[i + 3], texts[i]); }
        const char *old = getenv("CX_EXEC_OLD"), *new = getenv("CX_EXEC_NEW");
        int given = step > 1; /* the second step has the environment of execve, and passes it on */
        if (!old != given || !new == given || (new && strcmp(new, "a b=\"c\""))) { fail++; printf("step %d: environment %s %s\n", step, old ? old : "-", new ? new : "-"); }
    } else if (setenv("CX_EXEC_OLD", "1", 1)) fail++;
    printf("step %d %s\n", step, fail ? "FAIL" : "ok");
    fflush(stdout);
    if (fail) return 1;
    if (step == 4) return strcmp(mode, "code") ? 0 : 37;

    char *av[TEXTS + 4] = {argv[0], number, mode}, *env[] = {"CX_EXEC_NEW=a b=\"c\"", 0};
    for (int i = 0; i < TEXTS; i++) av[i + 3] = texts[i];
    errno = 0;
    if (execv("./no-such-program", av) != -1 || errno != ENOENT) { puts("execv of no file"); return 1; }
    errno = 0;
    if (execve("./no-such-program", av, env) != -1 || errno != ENOENT) { puts("execve of no file"); return 1; }
    fflush(stdout);
    if (step == 0) execv(argv[0], av);
    if (step == 1) execve(argv[0], av, env);
    if (step == 2) execvp(argv[0], av);
    if (step == 3) execve(argv[0], av, env);
    perror("exec");
    return 1;
}
