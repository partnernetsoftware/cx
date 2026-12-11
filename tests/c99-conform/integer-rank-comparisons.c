// covers: C99-6.3.1.8 6.5.8 6.5.9
#include <stdio.h>
int main(void) {
    long long negative = -1;
    unsigned int high = 0xffffffffU;
    int narrow = -1;
    unsigned long long wide = 1;
    printf("%d %d %d %d %d\n", negative < high, high > negative,
           narrow == high, narrow < high, negative > wide);
    return 0;
}
