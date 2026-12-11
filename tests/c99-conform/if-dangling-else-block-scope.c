// covers: C99-6.8
#include <stdio.h>

int main(void) {
    for (int i = 0; i < 4; ++i) {
        int mark = 8;
        if (i < 3)
            if (i == 0) { int value = 2; mark += value; }
            else if (i == 1) { long value = 3; mark += (int)value; }
            else { int mark = i + 20; printf("%d/", mark); }
        printf("%d\n", mark);
    }
    return 0;
}
