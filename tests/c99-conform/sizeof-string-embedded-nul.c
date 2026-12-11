// covers: C99-6.4.5 C99-6.5.3.4
#include <stdio.h>

int main(void) {
    const char *p = "A\0B" "\x43" "\101";
    char a[] = "x\0y" "\n";
    printf("%d %d %d %d %d %d %d %d\n", (int)sizeof("A\0B" "\x43" "\101"),
           (int)sizeof a, (int)sizeof("\x41" "8"), p[1], p[2], p[3], p[4], a[3]);
    return 0;
}
