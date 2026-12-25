/* The program names only the loader; the library that it loads starts the threads that call back.
 * tools/check-tape-host-threads.cx builds load-lib.c and gives its path. */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
void *dlopen(const char *, int);
void *dlsym(void *, const char *);
static long back(long v) {
    char big[4096], *p = malloc(16 + v % 700), *q;
    if (!p) return -1;
    errno = (int)(v % 100);
    memset(big, (int)(v & 63), sizeof big);
    snprintf(p, 16, "%ld", v);
    q = malloc(40 + v % 90);
    strcpy(q, p);
    long r = big[4095] == (v & 63) && errno == v % 100 ? atol(q) : -1;
    free(p);
    free(q);
    return r;
}
int main(int argc, char **argv) {
    void *lib = argc > 1 ? dlopen(argv[1], 2) : 0;
    long (*work)(long (*)(long)) = lib ? (long (*)(long (*)(long)))dlsym(lib, "work") : 0;
    if (!work) return 2;
    printf("load wrong=%ld\n", work(back));
    return 0;
}
