// covers: C99-6.8.4.2 6.6
#include <stdint.h>
#include <stdio.h>
static int choose(int64_t n) {
    switch (n) {
        case -4294967291LL: return 1;
        case 5: return 2;
        case 4294967301LL: return 3;
        default: return 4;
    }
}
int main(void) {
    printf("%d %d %d %d\n", choose(-4294967291LL), choose(5), choose(4294967301LL), choose(0));
    return 0;
}
