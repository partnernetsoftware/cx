// covers: C99-6.2.1 C99-6.8.5.3
#include <stdio.h>

int main(void) {
    int i = 6, out = 0;
    for (int j = i, i = j - 4; i < j; ++i) {
        if (i == 3) continue;
        for (int j = i, i = j - 1; i < j; ++i) out = out * 10 + (i + 1);
        if (i == 4) break;
    }
    printf("%d %d\n", i, out);
    return 0;
}
