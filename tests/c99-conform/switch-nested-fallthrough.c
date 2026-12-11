// covers: C99-6.8.4.2 C99-6.8.6.2 C99-6.8.6.3
#include <stdio.h>

int main(void) {
    int result = 0;
    for (int i = 0; i < 7; ++i) {
        switch (i % 3) {
        case 1: result += 2; continue;
        default:
            switch (i) {
            case 2: result += 10;
            default: result += 20; break;
            }
            result += 3;
        case 0: result += 5; break;
        }
        result += i;
    }
    printf("%d\n", result);
    return 0;
}
