// covers: C99-6.8
#include <stdio.h>

int main(void) {
    int body = 0, checks = 0, code = 0;
    do {
        ++body;
        if (body == 1 || body == 3) continue;
        code = code * 10 + checks;
    } while (++checks < 4 && body < 6);
    printf("%d %d %d\n", body, checks, code);
    return 0;
}
