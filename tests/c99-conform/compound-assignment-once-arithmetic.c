// covers: C99-6.5.16
#include <stdio.h>
static int calls;
static int index_once(void) { return calls++ % 2; }
int main(void) {
    int a[2] = {11, 19};
    int p = (a[index_once()] += 5);
    int q = (a[index_once()] -= 3);
    int r = (a[index_once()] *= 3);
    int s = (a[index_once()] /= 5);
    int t = (a[index_once()] %= 7);
    printf("%d %d %d %d %d; %d %d %d\n", p, q, r, s, t, a[0], a[1], calls);
    return 0;
}
