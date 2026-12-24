/* The constants of access, mmap and the IPv4 addresses: value, type, constant expressions and real calls.
 * cx knows them without a header. A definition of the program's own wins. */
#ifndef __cx__
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <unistd.h>
#endif
#include <stdio.h>
#include <string.h>

enum { ACCESS_ALL = F_OK | R_OK << 6 | W_OK << 3 | X_OK, SHARED_FIXED = MAP_SHARED | MAP_FIXED };
static const unsigned int hosts[] = {INADDR_ANY, INADDR_LOOPBACK, INADDR_BROADCAST, INADDR_NONE};
static char sized[R_OK + W_OK + X_OK];

static const char *access_name(int mode) {
    switch (mode) {
    case F_OK: return "exists";
    case X_OK: return "execute";
    case W_OK: return "write";
    case R_OK: return "read";
    }
    return "?";
}

static long long own(void);

int main(void) {
    int i;
    for (i = 0; i < 5; i++) printf("%d %s\n", i, access_name(i));
    printf("%d %d %d\n", ACCESS_ALL, SHARED_FIXED, (int)sizeof sized);
    printf("%d %d %d %d\n", MAP_SHARED, MAP_PRIVATE, MAP_FIXED, MAP_ANON == MAP_ANONYMOUS);
    for (i = 0; i < 4; i++) printf("%u %x\n", hosts[i], hosts[i]);

    /* in_addr_t is unsigned */
    printf("%d %d %d %d\n", (int)sizeof(INADDR_ANY), INADDR_ANY - 1 > 0, INADDR_LOOPBACK > -1, INADDR_NONE == -1);
    printf("%lld %lld\n", (long long)INADDR_BROADCAST, (long long)-INADDR_LOOPBACK);
    printf("%llu %d\n", (unsigned long long)INADDR_NONE + 1, INADDR_BROADCAST / 2 == 0x7fffffff);
    printf("%d %d\n", _Generic(INADDR_LOOPBACK, unsigned int: 1, default: 0), _Generic(MAP_FIXED, int: 1, default: 0));
    printf("%lld\n", own());

    printf("access %d %d %d\n", access("/", F_OK), access("/", R_OK | X_OK), access("/cx-no-such-file", F_OK));
    return 0;
}

#undef MAP_FIXED
#undef F_OK
#undef R_OK
#undef INADDR_LOOPBACK
static long long own(void) {
    enum { MAP_FIXED = 77 };
    int F_OK = 5;
    unsigned char INADDR_LOOPBACK = 200;
    long long R_OK[2] = {8, 9};
    F_OK += 2;
    return MAP_FIXED * 1000000LL + F_OK * 100000 + INADDR_LOOPBACK * 100 + R_OK[1];
}
