/* Regression test: built-in F_OK/X_OK/W_OK/R_OK without <unistd.h> on default backend (6 targets). */
#include <stdio.h>

int main(void) {
    int ok = (F_OK == 0) && (X_OK == 1) && (W_OK == 2) && (R_OK == 4);
    if (!ok) {
        fprintf(stderr, "FAIL F_OK=%d X_OK=%d W_OK=%d R_OK=%d\n", F_OK, X_OK, W_OK, R_OK);
        return 1;
    }
    printf("ACCESS_BUILTIN PASS F_OK=%d X_OK=%d W_OK=%d R_OK=%d\n", F_OK, X_OK, W_OK, R_OK);
    return 0;
}
