/* Data placed in the code section keeps its values, size and address identity.
 * check-wx-segments proves the placement itself. */
#include <stdio.h>
#if defined(__APPLE__) && defined(__clang__)
#define CODE_SECTION "__TEXT,__const"
#else
#define CODE_SECTION ".text"
#endif
__attribute__((section(CODE_SECTION))) static const unsigned int words[] = { 0x0b010000u, 0x0b020000u, 0xd65f03c0u };
__attribute__((section(CODE_SECTION))) static const unsigned char bytes[] = { 1, 2, 3, 4, 5, 6, 7 };
static const unsigned int suffix[] __attribute__((section(CODE_SECTION))) = { 7, 8 };
__attribute__((section(CODE_SECTION))) static const short halves[5] = { -1, 20, -300 };
__attribute__((section(CODE_SECTION))) static const unsigned char big[600] = { 11, 12 };
static const unsigned int *alias = words;
static int plain[3] = { 4, 5, 6 };
static int zero[4];
static const unsigned int *first(void) { return words; }
int main(void) {
    int i, sum = 0;
    for (i = 0; i < (int)sizeof bytes; i++) sum = sum * 3 + bytes[i];
    printf("%x %x %x %d\n", words[0], words[1], words[2], (int)sizeof words);
    printf("%d %d\n", sum, (int)sizeof bytes);
    printf("%u %u %d %d %d %d\n", suffix[0], suffix[1], halves[0], halves[1], halves[2], halves[4]);
    printf("%d %d %d %d\n", big[0], big[1], big[2], big[599]);
    printf("%d %x %d\n", alias == first(), alias[1], (int)(&words[2] - alias));
    plain[1] += 10; zero[2] = 9;
    printf("%d %d %d\n", plain[1], zero[2], zero[3]);
    return 0;
}
