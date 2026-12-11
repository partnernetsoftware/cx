// covers: C99-6.5.16.2
#include <stdio.h>

static int calls;
static int bump(int *i) { ++calls; return (*i)++; }
int main(void) {
    int a[] = {4, 8, 16};
    int i = 0;
    int x = (a[i++] += 5);
    int y = (a[bump(&i)] *= 3);
    int z = (a[i++] >>= 2);
    printf("%d %d %d %d %d %d %d %d\n", i, calls, x, y, z, a[0], a[1], a[2]);
    return 0;
}
