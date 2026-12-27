/* POSIX: the type of a call that is not evaluated is the declared result type of the function, in sizeof,
 * _Generic, a conditional, arithmetic and a pointer difference.  Nothing here is called. */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef _WIN32 /* Windows has none of them */
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#define INTEGER(e) printf("%d %d %d %d %d %d %s\n", (int)sizeof(e), (int)sizeof((e) + 1), (int)sizeof(-(e)), (int)sizeof(1 ? 0 : (e)), \
    (int)sizeof((0, (e))), _Generic((e) + 1, int: 1, unsigned: 2, long: 3, unsigned long: 4, default: 5), #e);
#define STRING(e) printf("%d %d %d %d %d %s\n", (int)sizeof(e), (int)sizeof(*(e)), (int)sizeof((e) - (e)), (int)sizeof((e)[0] + 1), _Generic((e) + 1, char *: 1, void *: 2, default: 3), #e);
static void see(char *b, int *p) {
    INTEGER(raise(0))
    INTEGER(access("",0))
    INTEGER(chdir(""))
    INTEGER(chmod("",0))
    INTEGER(close(0))
    INTEGER(dup(0))
    INTEGER(dup2(0,0))
    INTEGER(fork())
    INTEGER(fsync(0))
    INTEGER(ftruncate(0,0))
    INTEGER(truncate("",0))
    INTEGER(getpid())
    INTEGER(getppid())
    INTEGER(isatty(0))
    INTEGER(kill(0,0))
    INTEGER(link("",""))
    INTEGER(mkdir("",0))
    INTEGER(open("",0))
    INTEGER(pipe(p))
    INTEGER(rmdir(""))
    INTEGER(symlink("",""))
    INTEGER(unlink(""))
    INTEGER(usleep(0))
    INTEGER(execve("",0,0))
    INTEGER(fcntl(0,0))
    INTEGER(stat("",0))
    INTEGER(fstat(0,0))
    INTEGER(lstat("",0))
    INTEGER(sigaction(0,0,0))
    INTEGER(waitpid(0,0,0))
    INTEGER(setenv("","",0))
    INTEGER(unsetenv(""))
    INTEGER(mkstemp(b))
    INTEGER(read(0,b,1))
    INTEGER(write(0,b,1))
    INTEGER(pread(0,b,1,0))
    INTEGER(pwrite(0,b,1,0))
    INTEGER(lseek(0,0,0))
    INTEGER(readlink("",b,1))
    INTEGER(getuid())
    INTEGER(geteuid())
    INTEGER(getgid())
    INTEGER(getegid())
    INTEGER(umask(0))
    STRING(getcwd(b,1))
    STRING(realpath("",b))
    STRING(strdup(""))
}

#else
#define see(b, p)
#endif
int main(void) {
    see(0, 0);
    return 0;
}
