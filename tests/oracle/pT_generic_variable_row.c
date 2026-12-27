#include <stdio.h>
/* The elements behind a pointer to a row of variable length have the qualifiers and the type of the declaration. */
#define KIND(e) _Generic(e, int *: 1, const int *: 2, volatile int *: 3, long: 4, long long: 5, long long *: 6, \
    long *: 9, default: 0)

int main(void) {
    int count = 3;
    const int fixed[2][3] = {{1, 2, 3}, {4, 5, 6}};
    long long wide[2][3] = {{7}, {8}};
    volatile int moving[2][3] = {{9}};
    int plain[2][3] = {{10}};
    const int (*kept)[count] = fixed;
    long long (*row)[count] = wide;
    volatile int (*seen)[count] = moving;
    int (*open)[count] = plain;
    long (*none)[count] = 0;
    printf("%d %d %d %d\n", KIND(*kept), KIND(kept[1]), KIND(&(*kept)[1]), KIND(*seen));
    printf("%d %d %d\n", KIND((*row)[1]), KIND(*row), KIND(row[1][0]));
    printf("%d %d %d\n", KIND(*open), KIND((*none)[1]), KIND(*none));
    printf("%d %d %d\n", kept[1][2], (int)row[1][0], (*open)[0]);
    return 0;
}
