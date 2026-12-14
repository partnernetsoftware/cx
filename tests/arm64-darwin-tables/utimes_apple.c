/* expected: on Darwin, utimes(2) is declared by the prelude (std/sys/time.cx syt_utimes_os
   calls it on __APPLE__: "Apple keeps the libc utimes import") */
#include <sys/time.h>
int main(void) {
#if defined(__APPLE__)
    struct timeval tv[2];
    tv[0].tv_sec = 0; tv[0].tv_usec = 0; tv[1] = tv[0];
    return utimes("/nonexistent-cx-repro", tv) == -1 ? 0 : 1;
#else
    return 0;
#endif
}
