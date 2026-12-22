/* Regression test: F_OK/X_OK/W_OK/R_OK across all 6 targets x 2 backends. */
#include <stdio.h>
#include <unistd.h>

int main(void) {
    int ok = (F_OK == 0) && (X_OK == 1) && (W_OK == 2) && (R_OK == 4);
    if (!ok) {
        fprintf(stderr, "FAIL F_OK=%d X_OK=%d W_OK=%d R_OK=%d\n", F_OK, X_OK, W_OK, R_OK);
        return 1;
    }
    printf("ACCESS_CONSTS PASS F_OK=%d X_OK=%d W_OK=%d R_OK=%d\n", F_OK, X_OK, W_OK, R_OK);
    return 0;
}
