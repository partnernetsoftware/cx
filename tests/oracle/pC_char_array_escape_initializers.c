// covers: C99-6.7.8 6.4.5
#include <stdio.h>

static const unsigned char exact[4] = "\7\077" "\377" "\xA5";
static const unsigned char inferred[] = "\0007" "\x0F" "b";
static const struct Record { unsigned char bytes[6]; int guard; } record = {
    "\377" "\x80" "Y", 19
};

int main(void) {
    static unsigned char persistent[5] = "\200" "\xFE" "Z";
    unsigned char local[4] = "\000" "\xA1" "\77";
    unsigned char matrix[2][4] = { "\377" "x", "\xAB" "\01" "q" };
    printf("%u %u %u %u %d\n", (unsigned)exact[0], (unsigned)exact[1],
           (unsigned)exact[2], (unsigned)exact[3], (int)sizeof inferred);
    printf("%u %u %u %u %u\n", (unsigned)inferred[0], (unsigned)inferred[1],
           (unsigned)inferred[2], (unsigned)inferred[3], (unsigned)inferred[4]);
    printf("%u %u %u %u %d\n", (unsigned)record.bytes[0], (unsigned)record.bytes[1],
           (unsigned)record.bytes[2], (unsigned)record.bytes[5], record.guard);
    printf("%u %u %u %u %u %u\n", (unsigned)persistent[0], (unsigned)persistent[1],
           (unsigned)persistent[4], (unsigned)local[0], (unsigned)local[1], (unsigned)local[2]);
    printf("%u %u %u %u %u %u\n", (unsigned)matrix[0][0], (unsigned)matrix[0][1],
           (unsigned)matrix[0][3], (unsigned)matrix[1][0], (unsigned)matrix[1][1], (unsigned)matrix[1][2]);
    return 0;
}
