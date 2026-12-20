/* Arrays in unions: overlaid views of the same bytes, indexed within each view's own bounds. */
#include <stdio.h>
#include <stdint.h>
union View { uint32_t w[2]; uint16_t h[4]; uint8_t b[8]; };
struct Packet { int kind; union View u; };
int main(void) {
    struct Packet p;
    p.kind = 1;
    for (int i = 0; i < 8; i++) p.u.b[i] = (uint8_t)(i + 1);
    unsigned sum = 0;
    for (int i = 0; i < 4; i++) sum += p.u.h[i];
    p.u.w[1] = 0x01020304u;
    printf("%d %u %u %u %u\n", (int)sizeof(union View), sum, p.u.w[0], p.u.b[4], p.u.h[3]);
    return 0;
}
