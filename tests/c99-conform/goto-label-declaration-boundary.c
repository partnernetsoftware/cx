// covers: C99-6.8
#include <stdio.h>
int main(void) {
    int visits = 0, sum = 0;
    goto again;
  again: ;
    /* C99 labels a statement, not the declaration that follows it. */
    int value = 3 + 2*visits;
    sum += value;
    if (++visits < 3) goto again;
    goto report;
  report: {
        int shown = sum + visits;
        printf("%d %d\n", sum, shown);
    }
    return 0;
}
