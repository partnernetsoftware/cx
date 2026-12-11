// covers: C99-6.8
#include <stdio.h>
int main(void) {
    int i = 42, sum = 0, outer_steps = 0, inner_steps = 0;
    for (int i = 0; i < 4; ++i, ++outer_steps) {
        if (i == 1) continue;
        for (int j = i; j < 6; ++j, ++inner_steps) {
            if (j == 2) continue;
            if (j == 4) break;
            sum += 10 * i + j;
        }
        if (i == 3) break;
    }
    printf("%d %d %d %d\n", i, sum, outer_steps, inner_steps);
    return 0;
}
