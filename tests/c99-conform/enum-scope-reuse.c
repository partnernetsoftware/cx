// covers: C99-6.2.1 C99-6.7.2.2
#include <stdio.h>

enum Outer { A = 3, B = A + 2 };
static int first(void) { enum Inner { A = B + 1, C = A * 2 }; return C; }
int main(void) {
    int before = A + B;
    int inside;
    {
        enum Outer { A = B + 11, C = A + 2 };
        inside = A + C;
    }
    printf("%d %d %d %d\n", before, inside, A + B, first());
    return 0;
}
