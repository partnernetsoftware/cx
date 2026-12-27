/* oracle: htons and ntohs return uint16_t, which promotes to int; htonl and
 * ntohl return uint32_t, which stays unsigned. */
#include <stdio.h>
#include <arpa/inet.h>

static void wide(long long v) { printf("%lld\n", v); }

int main(void) {
    volatile unsigned short one = 1, ff = 0xffff;
    volatile unsigned int word = 1;
    int minus = -1;
    /* 16-bit results: signed arithmetic */
    wide(-htons(one));
    wide(-ntohs(one));
    wide(~htons(ff));
    wide(ntohs(one) - 300);
    printf("%d %d\n", htons(one) - 300 < 0, minus < ntohs(one));
    printf("%d %d\n", (htons(one) - 300) / 2, (ntohs(one) - 300) >> 1);
    printf("%.0f\n", (double)(htons(one) - 300));
    wide(one ? htons(one) - 257 : 0);
    printf("%d %d\n", htons(ff), ntohs(ff) + 1);
    /* 32-bit results: unsigned arithmetic */
    wide(-htonl(word));
    wide(ntohl(word) - 16777217);
    printf("%d %d\n", htonl(word) - 16777217 > 0, minus < ntohl(word));
    printf("%.0f\n", (double)(-htonl(word)));
    return 0;
}
