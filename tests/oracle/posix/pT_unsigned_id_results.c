/* A user or group number is unsigned: comparison, division and conversion of the call itself, not of a stored copy. */
#include <stdio.h>
#ifndef _WIN32
#include <unistd.h>
#endif

#define ID(call) do { \
    unsigned id = call; \
    double wide = call, wider = -(call) - 1; \
    long both = call - 1 - (long)id, under = call - id - 1; \
    printf("%d%d%d%d%d%d%d%d\n", -1 < call, call > -1, (call - id - 1) / 2 == 2147483647u, (call - id - 1) >> 31 == 1, \
        wide == id, wider == -id - 1, both == -1, under == 4294967295L); \
    printf("%d%d\n", (1 ? -1 : call) > 0, (0 ? -1 : call) - id - 1 > 0); \
} while (0)

int main(void) {
#ifndef _WIN32 /* Windows has no such number */
    ID(getuid());
    ID(geteuid());
    ID(getgid());
    ID(getegid());
#endif
    return 0;
}
