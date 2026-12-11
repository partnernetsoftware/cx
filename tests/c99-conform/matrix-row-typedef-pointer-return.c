// covers: C99-6.5.6 C99-6.5.2.2
#include <stdio.h>

typedef short Row[3];
typedef Row *RowPtr;
static RowPtr next(RowPtr p) { return p + 1; }

int main(void) {
    short data[3][3] = {{2, 3, 5}, {7, 11, 13}, {17, 19, 23}};
    RowPtr a = next(data);
    RowPtr b = next(a);
    (*b)[2] += (*a)[0];
    printf("%d %d %d %d\n", (*a)[1], (*b)[2], data[2][2], (int)(b - a));
    return 0;
}
