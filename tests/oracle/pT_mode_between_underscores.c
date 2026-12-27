/* GNU C: the mode of a number where the word mode stands nowhere without its underscores. */
#include <stdio.h>

float __attribute__((__mode__(__DF__))) third;

int main(void) {
    third = 1.0 / 3;
    printf("%d %.12f\n", (int)sizeof third, third);
    return 0;
}
