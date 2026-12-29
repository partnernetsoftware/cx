/* The library of load.c, built by the C compiler of the target: it starts the threads. */
#include <pthread.h>
#include <errno.h>
static long (*call)(long);
static __attribute__((constructor)) void start(void) { errno = 2; } /* names.c looks for it */
extern void E_single(void) __attribute__((weak));
extern int E_guard(int) __attribute__((weak));
static void *worker(void *arg) {
    long bad = 0, id = (long)arg;
    for (long i = 0; i < 6000; i++) bad += call(id * 100000 + i) != id * 100000 + i;
    return (void *)bad;
}
long work(long (*cb)(long)) {
    pthread_t t[4];
    long bad = 0;
    call = cb;
    for (long i = 0; i < 4; i++) if (pthread_create(&t[i], 0, worker, (void *)i)) return -1;
    if (E_single) E_single();
    for (int i = 0; i < 4; i++) { void *r; pthread_join(t[i], &r); bad += (long)r; }
    /* After the stress run, even a serial callback must not read the preloaded byte. */
    if (E_single) {
        if (!E_guard || E_guard(1)) return -1;
        long result = call(42);
        if (E_guard(0)) return -1;
        bad += result != 42;
    }
    return bad;
}
