#include <stddef.h>
#include <stdio.h>

/* Regression for v0.5.129 P0:
 * Struct array member extents with enum constants, constant expressions,
 * nested structs, and C99 flexible array members (sizeof + offsetof).
 */

enum {
    E_HDR = 16,
    E_BODY = 32,
    E_TOTAL = E_HDR + E_BODY
};

typedef enum {
    E_ZERO = 0,
    E_NEG = -4,
    E_POS = 4
} E_signed_t;

struct S1 {
    long long a;
    unsigned char buf[E_BODY];
    int tail;
};

struct S2 {
    short tag;
    unsigned char hdr[E_HDR];
    unsigned char all[E_TOTAL];
    long long end;
};

struct Flex {
    long long len;
    unsigned char data[];
};

int main(void) {
    printf("%lu %lu %lu %lu\n",
           (unsigned long)sizeof(struct S1),
           (unsigned long)offsetof(struct S1, buf),
           (unsigned long)offsetof(struct S1, tail),
           (unsigned long)sizeof(struct S2));
    printf("%lu %lu %lu %lu %lu %d %d %d\n",
           (unsigned long)offsetof(struct S2, hdr),
           (unsigned long)offsetof(struct S2, all),
           (unsigned long)offsetof(struct S2, end),
           (unsigned long)sizeof(struct Flex),
           (unsigned long)offsetof(struct Flex, data),
           (int)E_ZERO, (int)E_NEG, (int)E_POS);
    return 0;
}
