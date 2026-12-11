// covers: C99-6.5.2.5 C99-6.8
#include <stdio.h>

union Choice { long wide; int code; };

static int dispatch(int x) {
    switch ((union Choice){ .code = x }.code) {
    case 5: return 11;
    case 6: return 13;
    default: return 17;
    }
}

int main(void) {
    printf("%d %d %d\n", dispatch(5), dispatch(6), dispatch(2));
    return 0;
}
