// covers: C99-6.5.16.2 6.3.1.3
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    volatile uint8_t u = 250;
    uint16_t w = 65532;
    int first = (u += 9);
    int second = (w += u + 4U);
    int third = (u *= 129U);
    printf("%d %d %d %u %u\n", first, second, third, (unsigned)u, (unsigned)w);
    return 0;
}
