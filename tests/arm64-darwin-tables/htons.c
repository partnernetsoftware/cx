/* expected: builds on every target and exits 0; htons/ntohs/htonl/ntohl are prelude builtins */
#include <arpa/inet.h>
int main(void) {
    volatile unsigned short s = 0x1234;
    volatile unsigned int l = 0x12345678u;
    return (htons(s) == 0x3412 && ntohs(s) == 0x3412 && htonl(l) == 0x78563412u && ntohl(l) == 0x78563412u) ? 0 : 1;
}
