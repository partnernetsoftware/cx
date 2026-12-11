// covers: C99-6.4.4.4 6.4.5
#include <stdio.h>
static int characters(int i) {
    switch (i) {
        case 0: return '\a';
        case 1: return '\b';
        case 2: return '\f';
        case 3: return '\r';
        case 4: return '\t';
        case 5: return '\v';
        default: return '\x41';
    }
}
int main(void) {
    const char *p = "\a\b\f\r\t\v\x41";
    for (int i = 0; i < 7; i++) printf("%d:%d\n", characters(i), (unsigned char)p[i]);
    return 0;
}
