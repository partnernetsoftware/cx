// covers: C99-6.5.3 6.5.2.5
#include <stdio.h>

struct Record { unsigned char a[5]; };
static int visits;
static int bump(void) { return ++visits; }

int main(void) {
    int a = (int)sizeof((struct Record){ {bump(), 2, 3, 4, 5} }.a);
    int b = (int)(sizeof((int[]){bump(), bump(), 3}) / sizeof(int));
    printf("%d %d %d\n", a, b, visits);
    return 0;
}
