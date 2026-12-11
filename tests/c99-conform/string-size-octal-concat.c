// covers: C99-6.4.5 C99-6.5.3.4 C99-6.7.8
#include <stdio.h>

static char global_size[sizeof("\101\000" "\x42")];
int main(void) {
    char inferred[] = "\101\000" "\x42";
    char padded[7] = "A\0" "B";
    inferred[2] = 'C';
    printf("%d %d %d %d %d %d %d\n", (int)sizeof global_size, (int)sizeof inferred,
           (int)sizeof "\101\000" "\x42", inferred[1], inferred[2], padded[2], padded[6]);
    return 0;
}
