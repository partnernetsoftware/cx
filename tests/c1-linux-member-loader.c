/* CX_FEATURES: -
 * A member and a variable named dlsym are no use of the loader: the program is static and its threads have no pointer. */
#include <stdio.h>
static const char *const name = "pthread_create";
static int same(const char *s) { return s == name; }
int main(void) {
    struct { int (*dlsym)(const char *); } ops = {same};
    int (*dlopen)(const char *) = same;
    FILE *f = fopen("/dev/null", "w");
    if (!f || fputs(name, f) < 0 || fclose(f)) return 1;
    if (!ops.dlsym(name) || dlopen("x")) return 2;
    puts("C1_LINUX_MEMBER_LOADER PASS");
    return 0;
}
