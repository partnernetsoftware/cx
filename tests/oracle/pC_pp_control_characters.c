/* A control character in a literal is kept. */
#include <stdio.h>

#define ID(x) x
#define STR(x) #x

int main(void) {
    const char *s = ID("abc");
    printf("%d %d %d %d\n", s[1], s[3], '', STR("")[1]);
    return 0;
}
