/* A second candidate, not an oracle. Exercise the same calls through cx's
 * declarations and variadic formatter as well as the native import slots. */
#define _DARWIN_C_SOURCE 1
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <dirent.h>
#include <unistd.h>
#include <time.h>
#ifdef __APPLE__
#define __cx_errno_ptr __error
#else
#define __cx_errno_ptr __errno_location
#endif
/* Spell out the LP64 type in unnamed prototype arguments. */
#define size_t unsigned long
#define P9(key, ret, args) extern ret (key) args;
#define P9_DATA(key, type) static type p9_##key(void) { return key; }
#include "imports.h"
#undef size_t
_Static_assert(sizeof(struct timespec) == 16 && __builtin_offsetof(struct timespec, tv_nsec) == 8, "timespec");
_Static_assert(CLOCK_REALTIME == 0 && sizeof(clockid_t) == 4 && sizeof(long) == 8, "clock ABI");

#ifdef P9_BINDINGS
/* nm of this object captures the SDK's exact linkage names (including
 * assembler labels). Function-like fortified macros do not expand here. */
#undef P9
#undef P9_DATA
#define P9(key, ret, args) (void *)&key,
#define P9_DATA(key, type) (void *)&key,
void *bindings[] = {
#include "imports.h"
};
#else
static int print_string(const char *fmt, const char *s) {
    char text[64];
    int n = snprintf(text, sizeof text, fmt, s);
    if (n < 0 || (size_t)n >= sizeof text) return -1;
    return fwrite(text, 1, n, p9_stdout()) == (size_t)n ? n : -1;
}
#define printf print_string
int main(void) {
    const char *mode = getenv("P9_CASE");
    if (!mode) return 1;
    if (!strcmp(mode, "hello")) return puts("hello") < 0;
    if (!strcmp(mode, "pipe")) {
        if (printf("%s", "A") != 1 || puts("B") < 0 || fwrite("C", 1, 1, stdout) != 1) return 2;
        return printf("%s", "D") == 1 ? 0 : 3;
    }
    if (!strcmp(mode, "exit") || !strcmp(mode, "return")) {
        if (printf("%s", "tail") != 4) return 4;
        if (*mode == 'e') exit(23);
        return 23;
    }
    if (strcmp(mode, "probe") || getenv("P9_ABSENT")) return 5;
    FILE *f = fopen("sample.txt", "rb");
    if (!f) return 6;
    char bytes[16];
    if (fread(bytes, 1, sizeof bytes, f) != 7 || memcmp(bytes, "sample\n", 7)) return 7;
    if (!feof(f) || ferror(f) || fread(bytes, 1, 1, f) || fclose(f)) return 8;
    DIR *d = opendir(".");
    if (!d) return 9;
    int seen = 0;
    for (;;) {
        errno = 0;
        if (!readdir(d)) break;
        seen = 1;
    }
    if (errno || !seen || closedir(d)) return 10;
    struct timespec ts;
    if (clock_gettime(CLOCK_REALTIME, &ts) || ts.tv_sec <= 0 || ts.tv_nsec < 0 || ts.tv_nsec >= 1000000000) return 11;
    char *p = calloc(4, 2), *q = malloc(8);
    if (!p || !q || p[0] || p[7]) return 12;
    memcpy(q, "sample\n", 8);
    p = realloc(p, 32);
    if (!p || p[7]) return 13;
    memcpy(p, q, 8);
    free(q);
    int ok = !memcmp(p, "sample\n", 8);
    free(p);
    return ok && puts("short eof dir-end clock env heap") >= 0 ? 0 : 14;
}
#endif
