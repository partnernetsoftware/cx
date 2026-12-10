#include <stdio.h>

typedef unsigned Word;
struct Layout { unsigned head; signed delta; Word words[2]; unsigned short tail[2]; };
static unsigned global[2] = {5, 9};

static void fill(unsigned out[64]) {
    out[0] = 0x81234567U;
    out[63] = out[0] >> 28;
}

int main(void) {
    unsigned words[64];
    unsigned single = 11;
    signed delta = -4;
    volatile Word alias[2] = {13, 17};
    unsigned short small[3] = {65000, 5};
    struct Layout s = {19, -21, 0, 0, 0, 0};
    s.words[1] = 23;
    s.tail[1] = 29;
    fill(words);
    printf("%zu %zu %zu %zu %zu\n", sizeof single, sizeof delta, sizeof words, sizeof alias, sizeof small);
    printf("%u %u %u %u %u %u %d %u %u\n", words[0], words[63], alias[1], (unsigned)small[0], (unsigned)small[2], global[1], s.delta, s.words[1], (unsigned)s.tail[1]);
    return 0;
}
