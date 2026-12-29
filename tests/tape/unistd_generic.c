#include <stdio.h>
#include <unistd.h>
#define IS(expr, type) _Generic((expr), type: 1, default: 0)
int main(void) {
    printf("%d %d %d %d\n", IS(chdir, int (*)(const char *)), IS(_exit, void (*)(int)),
           IS(&chdir, int (*)(const char *)), IS(&close, int (*)(int)));
    printf("%d %d %d %d\n", IS(chdir, int (*)(char *)), IS(_exit, int (*)(int)),
           IS(read, long (*)(int, void *, unsigned long)), IS(write, long (*)(int, const void *, unsigned long)));
    printf("%d %d %d\n", IS(getpid, int (*)(void)), IS(access, int (*)(const char *, int)), IS(unlink, int (*)(const char *)));
    printf("%d %d\n", IS(close, int (*)(int)), close(-1) < 0);
    __typeof__(chdir) *p = &chdir;
    printf("%d\n", p == chdir);
    { int chdir = 9; printf("%d %d\n", IS(chdir, int), chdir); }
    return 0;
}
