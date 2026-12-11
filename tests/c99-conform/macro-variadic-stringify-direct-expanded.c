// covers: C99-6.10.3
#include <stdio.h>

#define ITEMS A, B
#define A 19
#define B 23
#define RAW(...) #__VA_ARGS__
#define RESCAN(...) RAW(__VA_ARGS__)

int main(void) {
    printf("[%s] [%s] [%s]\n", RAW(ITEMS), RESCAN(ITEMS), RESCAN((A, B), 29));
    return 0;
}
