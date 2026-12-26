/* CX_FEATURES: -
 * A static program with threads in its text and functions of its own named dlopen and dlsym: no host library gives it a
 * thread pointer, so the locks do not read one. */
#include <stdio.h>
#include <stdlib.h>
static const char *const name = "pthread_create";
void *dlsym(void *handle, const char *symbol);
void *dlopen(const char *file, int flags) { return flags ? 0 : (void *)file; }
void *dlsym(void *handle, const char *symbol) { return handle ? (void *)symbol : 0; }
static struct { void *(*dlsym)(void *, const char *); } ops = {dlsym};
int main(void) {
    FILE *f = fopen("/dev/null", "w");
    if (!f || fputs(name, f) < 0 || fclose(f)) return 1;
    char *p = malloc(100);
    if (!p || dlsym(dlopen(p, 0), name) != name || ops.dlsym(dlopen(p, 1), name)) return 2;
    free(p);
    puts("C1_LINUX_OWN_LOADER PASS");
    return 0;
}
