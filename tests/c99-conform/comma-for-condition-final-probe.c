// covers: C99-6.5.17 C99-6.8
#include <stdio.h>

int main(void) {
    int checks = 0;
    int steps = 0;
    int total = 0;
    for (int i = 0; (checks += 1, i < 4); (i += 1, steps += i)) {
        if (i == 2) continue;
        total += i;
    }
    printf("%d %d %d\n", checks, steps, total);
    return 0;
}
