// covers: C99-6.7.2.2 C99-6.8
#include <stdio.h>

enum Mark { LOW = -321, MID = -11, HIGH = 72 };
struct Trio { enum Mark val[3]; };
static enum Mark at(const struct Trio *s, int i) { return s->val[i]; }
static int score(enum Mark value) {
    switch (value) {
        case LOW: return value + 9;
        case MID: return -value;
        default: return value * 2;
    }
}

int main(void) {
    struct Trio data = {{LOW, MID, HIGH}};
    printf("%d %d %d\n", score(at(&data, 0)), score(at(&data, 1)), score(at(&data, 2)));
    return 0;
}
