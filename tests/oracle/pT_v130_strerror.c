#include <stdio.h>
#include <string.h>

int main(void) {
    static const int codes[4] = { 2, 13, 17, 22 };
    for (int i = 0; i < 4; i++) {
        const char *s = strerror(codes[i]);
        if (!s || strcmp(s, "err") == 0) return 10 + i;
        printf("%d:%s\n", codes[i], s);
    }
    return 0;
}
