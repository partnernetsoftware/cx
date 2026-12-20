#include <stdio.h>

static int a[2];

int main(void) {
    int n = 3, m = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) a[i] = j;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i < 2) a[i] += j;
    printf("%d %d\n", a[0], a[1]);
    return 0;
}
