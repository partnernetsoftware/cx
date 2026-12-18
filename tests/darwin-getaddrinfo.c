/* macOS getaddrinfo through libSystem: names, services and error strings, not only numeric hosts.
 * Hermetic cases use names every macOS /etc/hosts carries (localhost, broadcasthost), so no
 * network is needed. Output is compared with the same file built by the system clang:
 *   xcrun --sdk macosx clang tests/darwin-getaddrinfo.c -o ref && ./ref > want
 *   cx [--via-tape] tests/darwin-getaddrinfo.c -o got && ./got > have && diff want have
 * `net` as the only argument runs only the network case: api.github.com must resolve to at least
 * one AF_INET or AF_INET6 address. This is the original failure (numeric-only resolution returned
 * EAI_NONAME for every name). Exit 0 PASS, 1 FAIL. A run where the system clang build of this file
 * cannot resolve the name either is NETWORK, decided by the CI step, and never counts as PASS. */
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

static int failures;

/* Addresses are printed sorted so the order libSystem returns them in does not matter. */
static void show(const char *tag, const char *node, const char *serv, int family, int flags) {
    struct addrinfo hints, *res = 0;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = family;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = flags;
    int rc = getaddrinfo(node, serv, &hints, &res);
    printf("%s rc=%d", tag, rc);
    if (rc) { printf(" err=%s\n", gai_strerror(rc)); return; }
    char lines[16][64];
    int n = 0;
    for (struct addrinfo *p = res; p && n < 16; p = p->ai_next) {
        char host[46] = "?";
        int port = -1;
        if (p->ai_family == AF_INET) {
            struct sockaddr_in *a = (struct sockaddr_in *)p->ai_addr;
            inet_ntop(AF_INET, &a->sin_addr, host, sizeof host);
            port = ntohs(a->sin_port);
        } else if (p->ai_family == AF_INET6) {
            struct sockaddr_in6 *a = (struct sockaddr_in6 *)p->ai_addr;
            inet_ntop(AF_INET6, &a->sin6_addr, host, sizeof host);
            port = ntohs(a->sin6_port);
        }
        snprintf(lines[n++], sizeof lines[0], "%d/%s/%d/%d/%u", p->ai_family, host, port,
                 p->ai_protocol, (unsigned)p->ai_addrlen);
    }
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (strcmp(lines[j], lines[i]) < 0) {
                char t[64];
                memcpy(t, lines[i], sizeof t); memcpy(lines[i], lines[j], sizeof t); memcpy(lines[j], t, sizeof t);
            }
    for (int i = 0; i < n; i++) printf(" %s", lines[i]);
    printf("\n");
    freeaddrinfo(res);
}

static int net_case(void) {
    struct addrinfo hints, *res = 0;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    int rc = getaddrinfo("api.github.com", "443", &hints, &res);
    int v4 = 0, v6 = 0;
    for (struct addrinfo *p = rc ? 0 : res; p; p = p->ai_next) {
        if (p->ai_family == AF_INET && p->ai_addrlen == sizeof(struct sockaddr_in) &&
            ntohs(((struct sockaddr_in *)p->ai_addr)->sin_port) == 443) v4++;
        if (p->ai_family == AF_INET6 && p->ai_addrlen == sizeof(struct sockaddr_in6) &&
            ntohs(((struct sockaddr_in6 *)p->ai_addr)->sin6_port) == 443) v6++;
    }
    if (!rc) freeaddrinfo(res);
    int ok = !rc && v4 + v6 > 0;
    printf("DARWIN_GETADDRINFO_NET %s name=api.github.com rc=%d err=%s inet=%d inet6=%d\n",
           ok ? "PASS" : "FAIL", rc, rc ? gai_strerror(rc) : "-", v4, v6);
    return ok ? 0 : 1;
}

int main(int argc, char **argv) {
    if (argc == 2 && !strcmp(argv[1], "net")) return net_case();
    /* Host names from /etc/hosts: numeric-only resolution fails these. */
    show("hosts-broadcast-v4", "broadcasthost", "443", AF_INET, 0);
    show("hosts-localhost-v4", "localhost", "80", AF_INET, 0);
    show("hosts-localhost-v6", "localhost", "80", AF_INET6, 0);
    show("hosts-localhost-any", "localhost", "80", AF_UNSPEC, 0);
    /* Service names. */
    show("service-https", "127.0.0.1", "https", AF_INET, 0);
    show("service-http-null-host", 0, "http", AF_INET, 0);
    /* Numeric forms keep working. */
    show("numeric-v4", "10.1.2.3", "8080", AF_INET, 0);
    show("numeric-v6", "::1", "53", AF_INET6, 0);
    show("numeric-v4-mapped", "::ffff:192.0.2.1", "1", AF_INET6, 0);
    /* AI_NUMERICHOST refuses a name; family mismatch fails. */
    show("numerichost-name", "broadcasthost", "443", AF_INET, AI_NUMERICHOST);
    show("family-mismatch", "10.1.2.3", "1", AF_INET6, AI_NUMERICHOST);
    show("bad-service", "127.0.0.1", "no-such-service-cx", AF_INET, 0);
    /* Self-check independent of the reference: broadcasthost is 255.255.255.255. */
    struct addrinfo hints, *res = 0;
    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_INET;
    if (getaddrinfo("broadcasthost", 0, &hints, &res) != 0 || !res ||
        ((struct sockaddr_in *)res->ai_addr)->sin_addr.s_addr != 0xffffffffu) failures++;
    if (res) freeaddrinfo(res);
    printf("DARWIN_GETADDRINFO %s failures=%d\n", failures ? "FAIL" : "PASS", failures);
    return failures != 0;
}
