/* errno in a program that loads the host library is that of the library, one per thread (tools/check-tape-host-threads.cx). */
#include <dlfcn.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef unsigned long word;
typedef int *(*location)(void);
static location where;
static int *host(void) { return where(); }
static int go, wrong;
static void meet(int n) { __atomic_add_fetch(&go, 1, __ATOMIC_SEQ_CST); while (__atomic_load_n(&go, __ATOMIC_ACQUIRE) < n) {} }

static void *own(void *arg) {
    int id = (int)(long)arg;
    if (errno) __atomic_add_fetch(&wrong, 1, __ATOMIC_SEQ_CST); /* a new thread starts with 0 */
    errno = 1000 + id;
    meet(4);
    for (int i = 0; i < 2000; i++) {
        if (errno != 1000 + id || *host() != 1000 + id) __atomic_add_fetch(&wrong, 1, __ATOMIC_SEQ_CST);
        if (id & 1 ? close(-1) != -1 || errno != EBADF : chdir("") != -1 || errno != ENOENT) __atomic_add_fetch(&wrong, 1, __ATOMIC_SEQ_CST);
        errno = 1000 + id;
    }
    return 0;
}

/* the runtime writes four bytes: what lies behind errno in the thread block stays */
static int around(void) {
    int bad = 0, *at = host();
    int next = at[1];
    char *end;
    at[1] = 0x12345678;
    errno = 0;
    if (strtol("99999999999999999999", &end, 10) != LONG_MAX || *at != ERANGE) bad |= 1;
    errno = 0;
    if (strtod("1e999", &end) < 1e300 || *at != ERANGE) bad |= 2;
    errno = 0;
    if (write(-1, "x", 1) != -1 || *at != EBADF) bad |= 4;
    if (at[1] != 0x12345678) bad |= 8;
    at[1] = next;
    *at = ENOENT;
    if (errno != ENOENT) bad |= 16;
    return bad;
}

int main(void) {
    int (*t_create)(word *, const void *, void *(*)(void *), void *) = (int (*)(word *, const void *, void *(*)(void *), void *))dlsym(0, "pthread_create");
    int (*t_join)(word, void **) = (int (*)(word, void **))dlsym(0, "pthread_join");
    word t[4];
    where = (location)dlsym(0, "__errno_location");
    int bad = around();
    errno = 77;
    for (long i = 0; i < 4; i++) if (t_create(&t[i], 0, own, (void *)i)) return 9;
    for (int i = 0; i < 4; i++) t_join(t[i], 0);
    printf("errno wrong=%d around=%d main=%d\n", wrong, bad, errno);
    return 0;
}
