/* Regression test (X154): user globals named like built-in constants must not be shadowed on x86_64. */
#include <stdio.h>

int F_OK = 99;
static int R_OK = 98;
int W_OK(void) { return 97; }

int main(void) {
    int before = F_OK;
    F_OK = 5;
    int X_OK = 96;
    printf("%d %d %d %d %d\n", before, F_OK, R_OK, W_OK(), X_OK);
    return 0;
}
