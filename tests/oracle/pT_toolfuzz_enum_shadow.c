#include <stdio.h>
enum { R_OK, R_FAIL };
int main(void) {
    printf("R_OK=%d R_FAIL=%d\n", R_OK, R_FAIL);
    return 0;
}
