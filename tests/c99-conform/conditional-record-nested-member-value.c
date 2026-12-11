// covers: C99-6.5.15 C99-6.5.2.3
#include <stdio.h>

struct Inner { int code; };
struct Outer { struct Inner inner; int data; };
static int select_code(int choose) {
    struct Outer a = {{3}, 8};
    struct Outer b = {{12}, 5};
    return (choose ? a : b).inner.code;
}

int main(void) {
    printf("%d %d\n", select_code(1), select_code(0));
    return 0;
}
