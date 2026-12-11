// covers: C99-6.7.8
#include <stdio.h>

union Slot { unsigned value; unsigned char bytes[4]; };
static union Slot slots[] = { [4].bytes[2] = 23, [1].value = 31u };

int main(void) {
    printf("%zu %u %u %u %u %u\n", sizeof slots / sizeof slots[0], slots[0].value,
           slots[1].value, slots[2].value, (unsigned)slots[4].bytes[1],
           (unsigned)slots[4].bytes[2]);
    return 0;
}
