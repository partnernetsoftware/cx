// covers: C99-6.3.1.1 C99-6.5.3.3 C99-6.5.10
#include <stdint.h>
#include <stdio.h>

int main(void) {
    volatile uint8_t a = 0x81;
    volatile uint16_t b = 0x8180;
    int x = ~a, y = ~b;
    uint8_t n = (uint8_t)(~a | 0x10);
    uint16_t m = (uint16_t)(~b ^ 0x100);
    printf("%d %d %d %d %d %d\n", x, y, (int)(~a & 0x1ff),
           (int)(~b & 0x1ffff), (int)n, (int)m);
    return 0;
}
