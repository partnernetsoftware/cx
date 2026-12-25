/* The program owns one of the names dlopen and dlsym and uses the other one of the C library: it is a dynamic image all the
 * same, and errno is that of the library; load-lib.c sets it. KIND 1, 2: an object of the file, before and after the use; 3, 4: an object of
 * another function (tools/check-tape-host-threads.cx). */
#include <errno.h>
#include <stdio.h>
#if KIND == 1
static int dlopen = 5;
#endif
#if KIND & 1
void *dlsym(void *, const char *);
#else
void *dlopen(const char *, int);
#endif
#if KIND == 3
static int own(void) { int dlopen = 5; return dlopen; }
#elif KIND == 4
static int own(void) { int dlsym = 5; return dlsym; }
#endif
int main(int argc, char **argv) {
    errno = 0;
#if KIND & 1
    typedef int *(*location)(void);
    location where = (location)dlsym(0, "__errno_location");
    int *at = where();
    *at = argc + (argv != 0);
#else
    if (!dlopen(argc > 1 ? argv[1] : "", 2)) return 3;
#endif
    int seen = errno;
#if KIND == 1
    printf("names %d %d\n", dlopen, seen);
#elif KIND > 2
    printf("names %d %d\n", own(), seen);
#else
    extern int late(void);
    printf("names %d %d\n", late(), seen);
#endif
    return 0;
}
#if KIND == 2
static int dlsym = 5;
int late(void) { return dlsym; }
#endif
