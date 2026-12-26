/* A host library with functions of pthread_atfork. ROLE E is preloaded, L is loaded by the program. */
#include <pthread.h>
#include <signal.h>
#include <stddef.h>
#define JOIN2(a, b) a##b
#define JOIN(a, b) JOIN2(a, b)
/* a name of the C library that a library before it has: it says "one thread" all the time and is not to be believed */
#ifdef BYTE
char __libc_single_threaded = 1;
void E_single(void) { __libc_single_threaded = 1; } /* an older glibc clears this one when a thread starts */
#endif
static char *notes;
static void (*call[3])(void);
extern int __register_atfork(void (*)(void), void (*)(void), void (*)(void), void *);
static void note(int which) {
    sigset_t now;
    if (notes) {
        char *p = notes;
        while (*p) p++;
        sigprocmask(SIG_SETMASK, NULL, &now);
        p[2] = 0;
        p[1] = sigismember(&now, SIGUSR2) ? 'b' : 'u';
        p[0] = NAME;
    }
    if (call[which]) call[which]();
}
static void before(void) { note(0); }
static void parent(void) { note(1); }
static void child(void) { note(2); }
static __attribute__((constructor)) void start(void) { __register_atfork(before, parent, child, 0); }
void JOIN(ROLE, _set)(char *to, void (*b)(void), void (*p)(void), void (*c)(void)) { notes = to; call[0] = b; call[1] = p; call[2] = c; }
