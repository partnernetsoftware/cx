/* inet_pton and inet_ntop take the AF_* values of the target: every family that there is, one that is not, and errno. */
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>

static void to_text(const char *what, int family, const void *address) {
    char text[64] = "unchanged";
    errno = 0;
    const char *got = inet_ntop(family, address, text, sizeof text);
    printf("%s %d '%s' %d\n", what, got == text, text, errno == EAFNOSUPPORT);
}

static void to_address(const char *what, int family, const char *text) {
    unsigned char to[16];
    memset(to, 0x55, sizeof to);
    errno = 0;
    int got = inet_pton(family, text, to);
    printf("%s '%s' %d %d", what, text, got, errno == EAFNOSUPPORT);
    for (int i = 0; i < 16 && got == 1; i++) printf(" %02x", to[i]); /* what a refused text leaves is not specified */
    puts("");
}

int main(void) {
    static const char *const text[] = {"1.2.3.4", "::1", "2001:db8::ff00:42:8329", "::ffff:10.0.0.1", "1.2.3", "1::2::3", ""};
    int (*parse)(int, const char *, void *) = inet_pton;
    unsigned char back[16];
    for (unsigned i = 0; i < sizeof text / sizeof *text; i++) {
        to_address("4", AF_INET, text[i]);
        to_address("6", AF_INET6, text[i]);
        to_address("none", 12345, text[i]);
        to_address("unspecified", AF_UNSPEC, text[i]);
    }
    if (parse(AF_INET6, "fe80::1", back) != 1) { puts("fe80::1 is not taken"); return 1; }
    to_text("6", AF_INET6, back);
    to_text("4", AF_INET, back);
    to_text("none", 12345, back);
    return 0;
}
