// covers: CX-L-1
#include <stdio.h>

/* C99 5.1.2.2.3: the return from printf is not the exit status. */
int main(void) {
    printf("fallthrough %d\n", 73);
}
