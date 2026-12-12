#include <stdio.h>

int main(void) {
    volatile int value = -1;
    char c = value;
    int promoted = c;
    printf("negative=%d promoted=%d plus_one=%d\n", c < 0, promoted, c + 1);
    return 0;
}
