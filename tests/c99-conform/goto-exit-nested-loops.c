// covers: C99-6.8
#include <stdio.h>
int main(void) {
    int acc = 0;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 5; ++j) {
            int item = 10*i + j;
            if (item == 12) goto done;
            acc += item;
        }
        acc *= 2;
    }
    acc = -1;
  done:
    printf("%d\n", acc);
    return 0;
}
