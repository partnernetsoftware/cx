#include <stdio.h>

enum {
    E_HI = 7,
    E_LO = 42,
    E_PACKED = (E_HI * 65536 + E_LO),
    E_SHIFT = (1 << 16) + 85,
    E_SUM = E_PACKED + E_SHIFT
};

int main(void) {
    printf("%d %d %d\n", (int)E_PACKED, (int)E_SHIFT, (int)E_SUM);
    return 0;
}
