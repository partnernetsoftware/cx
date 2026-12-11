// covers: C99-6.2.2 C99-6.9.2
#include <stdio.h>

static int marker;
static int *before(void) { return &marker; }
static int marker = 17;
static int marker;
extern int counter;
int counter = 23;
int counter;

int main(void) {
    int *p = before();
    int same = p == &marker;
    *p += 2;
    printf("%d %d %d\n", same, marker, counter);
    return 0;
}
