// covers: C99-6.10.3
#include <stdio.h>

#define GLUE(a,b) a %:%: b
#define DEF(x) ((x) + 5)
#define FN1 DEF
#define APPLY(n,x) GLUE(FN,n)(x)

int main(void) {
    int v = APPLY(1, 7);
    printf("%d\n", v);
    return 0;
}
