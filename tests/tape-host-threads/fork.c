/* fork, popen and system of a program that loads host libraries (tools/check-tape-host-threads.cx): argv[2] is fork-lib.c
 * as L, the same library as E is preloaded. */
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

typedef unsigned long word;
typedef void (*set_fn)(char *, void (*)(void), void (*)(void), void (*)(void));
static int (*t_create)(word *, const void *, void *(*)(void *), void *);
static int (*t_join)(word, void **);
static set_fn set_e, set_l;
static char notes[4096];
static int wrong, calls, stop;

static int large(int id) {
    volatile unsigned char big[20000];
    for (int i = 0; i < 20000; i += 101) big[i] = (unsigned char)(id + i);
    char *p = malloc(40 + id), *q = malloc(200000);
    if (!p || !q) return 1;
    memset(p, id, 40 + id); memset(q, id, 200000);
    int bad = p[39] != (char)id || q[199999] != (char)id;
    for (int i = 0; i < 20000; i += 101) bad |= big[i] != (unsigned char)(id + i);
    free(q); free(p);
    return bad;
}
/* A child that waits for a lock of its parent never ends. After 3 s the program ends with 124, as from timeout, and the
 * check leaves out the cases after this one. */
static int wait_ok(int pid) {
    int st = -1, got = 0;
    for (int i = 0; i < 3000 && (got = waitpid(pid, &st, WNOHANG)) != pid; i++) {
        if (got < 0 && errno != EINTR) return -1;
        usleep(1000);
    }
    if (got == pid) return st;
    kill(pid, SIGKILL);
    printf("a child of fork waits\n");
    fflush(stdout);
    _exit(124);
}
static void again(void) { calls++; wrong += large(3); }

static void *order(void *arg) {
    char *text = notes;
    set_e(text, 0, 0, 0); set_l(text, 0, 0, 0);
    int pid = fork();
    if (!pid) _exit(strcmp(text, "LuEbEbLu") ? 1 : 0);
    int st = wait_ok(pid);
    printf("order parent=%s child=%d\n", text, st);
    return arg;
}
static void *back(void *arg) {
    set_e(0, again, again, again); set_l(0, again, again, again);
    int pid = fork();
    if (!pid) _exit(wrong || calls != 4 || large(5));
    int st = wait_ok(pid), n = calls;
    calls = 0;
    pid = fork();
    if (!pid) _exit(wrong || calls != 4 || large(6));
    st |= wait_ok(pid);
    printf("back child=%d calls=%d,%d wrong=%d\n", st, n, calls, wrong + large(4));
    return arg;
}

/* B waits in write with the lock of the stream; the child of fork prints to that stream before our own child function ran */
static FILE *pipe_end;
static int entered;
static void *writer(void *arg) {
    static char block[200000];
    memset(block, 'b', sizeof block);
    __atomic_store_n(&entered, 1, __ATOMIC_SEQ_CST);
    fwrite(block, 1, sizeof block, pipe_end);
    fflush(pipe_end);
    return arg;
}
static void in_child(void) { calls = ferror(pipe_end) + 1; wrong += large(2); }
static int stream(void) {
    int p[2];
    word t;
    if (pipe(p)) return 9;
    pipe_end = fdopen(p[1], "w");
    if (t_create(&t, 0, writer, 0)) return 9;
    while (!__atomic_load_n(&entered, __ATOMIC_ACQUIRE)) {}
    usleep(200000);
    set_e(0, 0, 0, in_child);
    int pid = fork();
    if (!pid) _exit(calls != 1 || wrong);
    int st = wait_ok(pid);
    static char sink[65536];
    long got = 0, n;
    while (got < 200000 && (n = read(p[0], sink, sizeof sink)) > 0) got += n;
    t_join(t, 0);
    printf("stream child=%d got=%ld\n", st, got);
    return 0;
}

static void *load(void *arg) {
    int id = (int)(long)arg, i = 0;
    char name[16];
    snprintf(name, sizeof name, "LOAD%d", id);
    while (!__atomic_load_n(&stop, __ATOMIC_ACQUIRE)) {
        if (large(id)) __atomic_add_fetch(&wrong, 1, __ATOMIC_SEQ_CST);
        setenv(name, i++ & 1 ? "one" : "a longer value", 1);
        if (!getenv(name)) __atomic_add_fetch(&wrong, 1, __ATOMIC_SEQ_CST);
    }
    return 0;
}
static int many(int kind) {
    word t[3];
    int bad = 0;
    for (long i = 0; i < 3; i++) if (t_create(&t[i], 0, load, (void *)(i + 1))) return 9;
    for (int i = 0; i < 50; i++) {
        if (kind == 0) { int pid = fork(); if (!pid) _exit(large(9)); bad += wait_ok(pid) != 0; }
        else if (kind == 1) {
            char line[32] = "";
            FILE *f = popen("echo yes", "r");
            if (!f || !fgets(line, sizeof line, f) || strcmp(line, "yes\n")) bad++;
            if (!f || pclose(f)) bad++;
        } else bad += system("exit 3") != 3 << 8;
    }
    __atomic_store_n(&stop, 1, __ATOMIC_SEQ_CST);
    for (int i = 0; i < 3; i++) t_join(t[i], 0);
    printf("%s bad=%d wrong=%d notes=%s\n", kind == 0 ? "load" : kind == 1 ? "popen" : "system", bad, wrong, notes);
    return 0;
}

/* the byte that says "one thread" changes while a call has the lock: the lock is given back all the same */
static int byte(void) {
    void *libc = dlopen("libc.so.6", 6);
    char *single = (char *)dlsym(libc, "__libc_single_threaded"), sink[4096];
    int p[2];
    long got = 0, n;
    word t;
    if (!single || single == (char *)dlsym(0, "__libc_single_threaded") || pipe(p)) return 9;
    pipe_end = fdopen(p[1], "w");
    if (t_create(&t, 0, writer, 0)) return 9;
    *single = 0;
    while (!__atomic_load_n(&entered, __ATOMIC_ACQUIRE)) {}
    usleep(200000);
    *single = 1;
    void *q = malloc(100); /* no lock now; the next one takes it again */
    while (got < 200000 && (n = read(p[0], sink, sizeof sink)) > 0) got += n;
    t_join(t, 0);
    *single = 0;
    free(q);
    if (t_create(&t, 0, writer, 0)) return 9;
    for (got = 0; got < 200000 && (n = read(p[0], sink, sizeof sink)) > 0; ) got += n;
    fputc('x', pipe_end);
    t_join(t, 0);
    printf("byte got=%ld wrong=%d\n", got, large(7));
    return 0;
}

int main(int argc, char **argv) {
    if (argc != 3) return 2;
    unsetenv("LD_PRELOAD"); /* not for the shell of popen */
    void *l = dlopen(argv[2], 2);
    if (!l) { fprintf(stderr, "%s\n", dlerror()); return 3; }
    t_create = (int (*)(word *, const void *, void *(*)(void *), void *))dlsym(0, "pthread_create");
    t_join = (int (*)(word, void **))dlsym(0, "pthread_join");
    set_e = (set_fn)dlsym(0, "E_set");
    set_l = (set_fn)dlsym(l, "L_set");
    if (!set_e || !set_l) return 4;
    const char *what = argv[1];
    word t;
    if (!strcmp(what, "order")) { if (t_create(&t, 0, order, 0)) return 9; t_join(t, 0); return 0; }
    if (!strcmp(what, "back")) { if (t_create(&t, 0, back, 0)) return 9; t_join(t, 0); return 0; }
    if (!strcmp(what, "stream")) return stream();
    if (!strcmp(what, "byte")) return byte();
    if (!strcmp(what, "load")) return many(0);
    set_e(notes, 0, 0, 0);
    if (!strcmp(what, "popen")) return many(1);
    if (!strcmp(what, "system")) return many(2);
    return 2;
}
