// covers: C99-6.4.4.2
#include <stdio.h>

static const float value[] = { 0x1.8p+1f, -0X1.8P+1F, 0x.8p+1f, 0X8.P-3F };

int main(void) {
    double sum = value[0] + value[1] + value[2] + value[3];
    printf("%.2f %.2f %.2f %.2f %.2f %zu\n", value[0], value[1], value[2], value[3], sum,
           sizeof(0x1.8p+1f) + sizeof(0x1.8p+1));
    return 0;
}
