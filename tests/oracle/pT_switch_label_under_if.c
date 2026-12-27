/* `if (c) case 1: s;`: s runs for the label or for c, not behind the if. */
#include <stdio.h>
static int f(int x, int c) {
    int r = 0;
    switch (x) {
    case 0:
        if (c) case 1: r += 1;
        if (c > 1) case 2: case 3: r += 10;
        if (c > 2) default: r += 100;
    }
    return r;
}
int main(void) {
    for (int x = 0; x < 5; x++) printf("%d %d %d %d\n", f(x, 0), f(x, 1), f(x, 2), f(x, 3));
    return 0;
}
