/* CX_FEATURES: -
 * A static program that names pthread_create has the locks of a program with threads, but no thread pointer to know a
 * thread by. A child looks for its program in the environment under the lock. */
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
static const char *const name = "pthread_create";
int main(void) {
    FILE *f = fopen("/dev/null", "w");
    if (!f || fputs(name, f) < 0 || fputs(name, f) < 0 || fclose(f)) return 1;
    int status = -1;
    pid_t child = fork();
    if (!child) {
        char *args[] = {"true", 0};
        execvp(args[0], args);
        _exit(9);
    }
    if (child < 0 || waitpid(child, &status, 0) != child || status) return 2;
    puts("C1_LINUX_HOST_NAME PASS");
    return 0;
}
