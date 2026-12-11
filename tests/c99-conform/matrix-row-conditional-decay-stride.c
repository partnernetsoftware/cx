// covers: C99-6.5.15 C99-6.5.6
#include <stdio.h>

static int evaluate(int choose) {
    int a[2][3] = {{1, 2, 3}, {4, 5, 6}};
    int b[2][3] = {{2, 4, 8}, {16, 32, 64}};
    int (*p)[3] = choose ? a : b;
    return (*(p + 1))[2] - (*p)[1];
}

int main(void) {
    printf("%d %d\n", evaluate(1), evaluate(0));
    return 0;
}
