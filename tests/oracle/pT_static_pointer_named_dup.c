// covers: C99-6.2.1
/* A static pointer with the name of a system call is called through its value. */
#include <stdio.h>
static int own(int a) { return a + 100; }
static int (*dup)(int) = own;
int main(void) {
    printf("%d\n", dup(5));
    return 0;
}
