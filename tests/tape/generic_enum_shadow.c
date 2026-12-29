#include <stdio.h>
enum N { NA = -1 };
typedef int (*En)(enum N);
enum N e; enum N *pe; En en;
int main(void) {
    {
        enum N { NB = -1 };
        printf("%d %d %d\n", _Generic(e, enum N: 1, default: 0), _Generic(pe, enum N *: 1, default: 0), _Generic(en, int (*)(enum N): 1, default: 0));
    }
    return 0;
}
