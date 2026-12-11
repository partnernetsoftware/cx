// covers: C99-6.7.2.2
#include <stdio.h>
enum Mode { step = 3, next = step + 2, };
static enum Mode advance(enum Mode m);
static enum Mode advance(enum Mode m) { return m == step ? next : step; }
int main(void) {
    enum Mode m = advance(step);
    int inner = 0;
    {
        enum Mode { step = 7, next = step + 4, };
        enum Mode s = next;
        inner = s - step;
    }
    printf("%d %d %d\n", (int)m, inner, next);
    return 0;
}
