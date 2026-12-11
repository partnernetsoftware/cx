// covers: C99-6.2.1 6.8.5.3
#include <stdio.h>
int main(void) {
    int i = 25, sum = 0;
    for (int i = 0; i < 3; i++) {
        sum += i;
        { int i = 8; sum += i; }
    }
    printf("%d %d\n", i, sum);
    return 0;
}
