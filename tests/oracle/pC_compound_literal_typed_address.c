#include <stdio.h>

typedef short Small;
struct View { Small *small; const unsigned char *byte; float *real; int **indirect; };

int main(void) {
    int n = 19;
    double input = -6.75;
    struct View v = { .small = &((Small){ input }), .byte = &(unsigned const char){ 255 },
                      .real = &(float){ 0x1.000003p+0 }, .indirect = &(int *){ &n } };
    *v.small += 3;
    **v.indirect += 4;
    printf("%d %u %d %d %d %d\n", (int)*v.small, (unsigned)*v.byte,
           *v.real == 0x1.000004p+0f, **v.indirect, n, (int)(short){ 27 });
    return 0;
}
