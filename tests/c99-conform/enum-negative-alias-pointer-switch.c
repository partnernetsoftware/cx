// covers: C99-6.7.2.2 6.8
#include <stdio.h>

enum Rank { LOW = -300, LOW_ALIAS = LOW, NEXT, HIGH = 400 };
static int classify(const enum Rank *p) {
    switch (*p) {
    case LOW_ALIAS: return 1;
    case NEXT: return 2;
    case HIGH: return 3;
    default: return 0;
    }
}

int main(void) {
    enum Rank values[] = {LOW, NEXT, HIGH};
    printf("%d %d %d %d\n", values[0] < 0, classify(&values[0]),
           classify(&values[1]), classify(&values[2]));
    return 0;
}
