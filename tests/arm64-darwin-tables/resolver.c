/* expected: the resolver calls std/sys/net.cx makes link on every POSIX target.
   Build with -D CX_FN=1..5 to test one function at a time. */
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
int main(void) {
    unsigned char ip[16];
    char txt[64];
    struct addrinfo *res = 0;
#if CX_FN == 1
    return getaddrinfo("127.0.0.1", "80", 0, &res) == 0 ? 0 : 1;
#elif CX_FN == 2
    freeaddrinfo(res); return 0;
#elif CX_FN == 3
    return gai_strerror(-2) ? 0 : 1;  /* EAI_NONAME on Linux; the name itself is tested in consts_arm64.c */
#elif CX_FN == 4
    return inet_pton(AF_INET, "127.0.0.1", ip) == 1 ? 0 : 1;
#else
    ip[0] = 127; ip[1] = 0; ip[2] = 0; ip[3] = 1;
    return inet_ntop(AF_INET, ip, txt, sizeof txt) ? 0 : 1;
#endif
}
