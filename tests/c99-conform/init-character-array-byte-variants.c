// covers: C99-6.7.8 6.4.5
#include <stdio.h>

static signed char exact[3] = "A\0B";
static unsigned char padded[6] = "\377" "Q";

int main(void) {
    char local[5] = "A\0B";
    printf("%d %d %d %u %d %d %d %d\n", exact[0] == 'A', exact[1], exact[2] == 'B',
           (unsigned)padded[0], padded[1] == 'Q', padded[5], local[2] == 'B', local[4]);
    return 0;
}
