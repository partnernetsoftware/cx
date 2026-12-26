/* CX_FEATURES: -
 * Threads of the host library (pthread_create through dlsym) read one stream, register atexit handlers and change the
 * environment together: every line is read once, every handler runs, and the value that nobody changes stays. */
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#define EACH for (int i = 0; i < 4; i++)
static FILE *f;
static int go, bad, lines, writers, handlers;
static char seen[4096];
static void count(void) { handlers++; }
static void last(void) {
    if (handlers != 28) printf("handlers=%d of 28 ", handlers);
    printf("C1_LINUX_HOST_LOCKS %s\n", bad || handlers != 28 ? "FAIL" : "PASS");
}
static void wrong(void) { __atomic_fetch_add(&bad, 1, 4); }
static void *work(void *p) {
    long id = (long)p;
    char line[64], name[32];
    while (!__atomic_load_n(&go, 2)) {}
    while (fgets(line, sizeof line, f)) {
        int v = strlen(line) == 10 ? atoi(line) - 100000000 : -1;
        if (v < 0 || v > 4095 || __atomic_exchange_n(&seen[v], 1, 4)) wrong();
        else __atomic_fetch_add(&lines, 1, 4);
    }
    for (int i = 0; i < 7; i++) if (atexit(count)) wrong();
    if (id < 2) {
        for (int i = 0; i < 400; i++) {
            snprintf(name, sizeof name, "LOCKS%ld_%d", id, i % 40);
            setenv(name, "x", 1);
            if (i % 40 > 3) unsetenv(name);
        }
        __atomic_fetch_add(&writers, 1, 4);
    } else while (__atomic_load_n(&writers, 2) < 2) {
        char *v = getenv("LOCKS_FIXED");
        if (!v || strcmp(v, "value")) { wrong(); break; }
    }
    return 0;
}
int main(void) {
    int (*create)(unsigned long *, void *, void *(*)(void *), void *) =
        (int (*)(unsigned long *, void *, void *(*)(void *), void *))dlsym(0, "pthread_create");
    int (*join)(unsigned long, void **) = (int (*)(unsigned long, void **))dlsym(0, "pthread_join");
    unsigned long t[4];
    char name[64];
    snprintf(name, sizeof name, "/tmp/c1-host-locks-%d", (int)getpid());
    if (!create || !join || !(f = fopen(name, "w+"))) return 2;
    unlink(name);
    for (int i = 0; i < 4096; i++) fprintf(f, "%d\n", 100000000 + i);
    rewind(f);
    atexit(last);
    setenv("LOCKS_AHEAD", "a", 1);
    setenv("LOCKS_FIXED", "value", 1);
    EACH if (create(&t[i], 0, work, (void *)(long)i)) return 3;
    __atomic_store_n(&go, 1, 3);
    EACH join(t[i], 0);
    if (lines != 4096) { wrong(); printf("lines=%d of 4096 ", lines); }
    return 0;
}
