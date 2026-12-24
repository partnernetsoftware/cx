/* getaddrinfo and freeaddrinfo for numeric hosts and services: no name server is asked. */
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

static int bad;
#define CHECK(c) do { if (!(c)) { bad++; printf("line %d\n", __LINE__); } } while (0)

static int ask(const char *host, const char *service, int family, int type, struct addrinfo **list) {
    struct addrinfo hints;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = family;
    hints.ai_socktype = type;
    hints.ai_flags = AI_NUMERICHOST;
    *list = 0;
    return getaddrinfo(host, service, &hints, list);
}

static void four(const char *host, const char *service, int type, unsigned addr, int port) {
    struct addrinfo *list, *p;
    int n = 0, rc = ask(host, service, AF_INET, type, &list);
    CHECK(rc == 0);
    if (rc) return;
    for (p = list; p; p = p->ai_next) {
        struct sockaddr_in *in = (struct sockaddr_in *)p->ai_addr;
        const unsigned char *a = (const unsigned char *)&in->sin_addr, *q = (const unsigned char *)&in->sin_port;
        n++;
        CHECK(p->ai_family == AF_INET && p->ai_socktype == type && p->ai_addrlen == sizeof *in);
        CHECK(in->sin_family == AF_INET);
        CHECK(((unsigned)a[0] << 24 | a[1] << 16 | a[2] << 8 | a[3]) == addr && (q[0] << 8 | q[1]) == port);
    }
    CHECK(n == 1);
    freeaddrinfo(list);
}

int main(void) {
    struct addrinfo *list;
    int rc;

    four("127.0.0.1", "80", SOCK_STREAM, 0x7f000001u, 80);
    four("255.254.253.252", "65535", SOCK_STREAM, 0xfffefdfcu, 65535);
    four("10.0.0.200", "513", SOCK_DGRAM, 0x0a0000c8u, 513);
    four("1.2.3.4", 0, SOCK_STREAM, 0x01020304u, 0);

    rc = ask("2001:db8::ff01", "443", AF_INET6, SOCK_STREAM, &list);
    CHECK(rc == 0);
    if (!rc) {
        const unsigned char *a = (const unsigned char *)list->ai_addr;
        CHECK(list->ai_family == AF_INET6 && list->ai_addrlen == 28 && !list->ai_next);
        CHECK(a[2] == 1 && a[3] == 187 && a[8] == 0x20 && a[9] == 1 && a[10] == 0x0d && a[11] == 0xb8);
        CHECK(a[12] == 0 && a[22] == 0xff && a[23] == 1);
        freeaddrinfo(list);
    }

    rc = ask("not a number", "80", AF_INET, SOCK_STREAM, &list);
    CHECK(rc == EAI_NONAME && !list);
    printf("addrinfo numeric failed %d\n", bad);
    return bad != 0;
}
