/* A program's own function called like a system call or a status macro is the one called, before and after its definition. */
#include <stdio.h>

static int WEXITSTATUS(int);
static int WIFEXITED(int);
static int WIFSIGNALED(int);
static int WTERMSIG(int);
static int assert(int);
static int chown(int, int, int);
static int fchdir(int);
static int fchmod(int, int);
static int fchown(int, int, int);
static int fdatasync(int);
static int faccessat(int, int);
static int fchmodat(int);
static int linkat(int, int);
static int readlinkat(int);
static int symlinkat(int);
static int fstatfs(int, int);
static int lchown(int);
static int pread(int, int, int, int);
static int pwrite(int, int, int, int);
static int truncate(int, int);
static double umask(double);
static int utime(int, int);
static int utimensat(int);

static void show(void) {
    printf("%d %d %d %d %d\n", WEXITSTATUS(300), WIFEXITED(5), WIFSIGNALED(6), WTERMSIG(300), assert(0));
    printf("%d %d %d %d %d\n", chown(1, 2, 3), fchdir(4), fchmod(5, 6), fchown(7, 8, 9), fdatasync(10));
    printf("%d %d %d %d\n", fstatfs(1, 2), lchown(3), pread(1, 2, 3, 4), pwrite(5, 6, 7, 8));
    printf("%d %.2f %d %d\n", truncate(9, 8), umask(0.5), utime(1, 2), utimensat(3));
    printf("%d %d %d %d %d\n", faccessat(1, 2), fchmodat(3), linkat(4, 5), readlinkat(6), symlinkat(7));
}

int main(void) {
    show();
    return assert(1) == 11 ? 0 : 1;
}

static int WEXITSTATUS(int a) { return a + 1; }
static int WIFEXITED(int a) { return a + 2; }
static int WIFSIGNALED(int a) { return a + 3; }
static int WTERMSIG(int a) { return a + 4; }
static int assert(int a) { return a + 10; }
static int chown(int a, int b, int c) { return a * 100 + b * 10 + c; }
static int fchdir(int a) { return a + 20; }
static int fchmod(int a, int b) { return a * 10 + b; }
static int fchown(int a, int b, int c) { return a * 100 + b * 10 + c; }
static int fdatasync(int a) { return a + 30; }
static int fstatfs(int a, int b) { return a * 10 + b; }
static int lchown(int a) { return a + 40; }
static int pread(int a, int b, int c, int d) { return a * 1000 + b * 100 + c * 10 + d; }
static int pwrite(int a, int b, int c, int d) { return a * 1000 + b * 100 + c * 10 + d; }
static int truncate(int a, int b) { return a * 10 + b; }
static double umask(double a) { return a * 3; }
static int utime(int a, int b) { return a * 10 + b; }
static int utimensat(int a) { return a + 50; }
static int faccessat(int a, int b) { return a * 10 + b; }
static int fchmodat(int a) { return a + 60; }
static int linkat(int a, int b) { return a * 10 + b; }
static int readlinkat(int a) { return a + 70; }
static int symlinkat(int a) { return a + 80; }
