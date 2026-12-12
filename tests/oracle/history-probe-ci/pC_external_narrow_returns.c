/* Same dirty return bits and observations as ../external-narrow-returns.
 * The separate stub replaces runtime-generated Linux machine code. */
#include <stdio.h>

void *history_return_entry(void);

typedef unsigned long long Bits;
typedef signed int (*ReturnSI)(Bits);
typedef unsigned int (*ReturnUI)(Bits);
typedef signed short (*ReturnSS)(Bits);
typedef unsigned short (*ReturnUS)(Bits);
typedef signed char (*ReturnSC)(Bits);
typedef unsigned char (*ReturnUC)(Bits);

#define WIDTH_MASK(width) ((1ULL << (width)) - 1ULL)
#define DIRTY(width, value) ((0x5931cdef55018100ULL & ~WIDTH_MASK(width)) | ((Bits)(value) & WIDTH_MASK(width)))

#define PROBE(tag, Fn, width, expected, slot) do { \
    Fn call = (Fn)entry; \
    int compare = call(DIRTY(width, expected)) == (expected); \
    long long arithmetic = call(DIRTY(width, expected)) + 97LL; \
    long long *address = &center[call(DIRTY(width, slot))]; \
    int subscript = address == &center[slot] && *address == 71 + (slot); \
    printf("%s %d %lld %d\n", tag, compare, arithmetic, subscript); \
    if (!compare || arithmetic != (expected) + 97LL || !subscript) failures++; \
} while (0)

int main(void) {
    void *entry = history_return_entry();
    if (!entry) return 90;
    long long array[7] = {68, 69, 70, 71, 72, 73, 74};
    long long *center = &array[3];
    int failures = 0;
    PROBE("signed int", ReturnSI, 32, -7, -3);
    PROBE("unsigned int", ReturnUI, 32, 0x80000007U, 3);
    PROBE("signed short", ReturnSS, 16, -9, -2);
    PROBE("unsigned short", ReturnUS, 16, 0x8009U, 2);
    PROBE("signed char", ReturnSC, 8, -11, -1);
    PROBE("unsigned char", ReturnUC, 8, 0x8bU, 1);
    return failures;
}
