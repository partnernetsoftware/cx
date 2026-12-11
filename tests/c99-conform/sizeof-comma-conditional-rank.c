// covers: C99-6.5.3 6.5.15 6.5.17
#include <stdio.h>

static int visits;
static int bump(void) { return ++visits; }

int main(void) {
    int a = sizeof(bump(), (short)1) == sizeof(short);
    int b = sizeof(bump() ? (unsigned short)2 : (unsigned char)3) == sizeof(int);
    int c = sizeof(bump() ? 3.0f : 4.0) == sizeof(double);
    printf("%d %d %d %d\n", a, b, c, visits);
    return 0;
}
