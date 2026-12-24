/* The size of a packed union with a bit-field under #pragma pack(2): 2, but 4 on Windows, where the bit-field takes a
 * whole int as in the Microsoft ABI. MinGW GCC gives 2 there and differs from that ABI. */
#include <stdio.h>
#pragma pack(2)
typedef union __attribute__((packed)) { int a : 12; signed char b; } U2;
#pragma pack()
int main(void) {
    U2 u;
    u.a = -9;
    printf("%d %d\n", u.a, u.b);
    printf("%d\n", (int)sizeof(U2));
    return 0;
}
