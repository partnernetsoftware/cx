/* File-scope tables of pointers to a function type with two and three dimensions. */
#include <stdio.h>
typedef int F(int);
typedef char *T(int);
typedef double D(int, double);
typedef int (*R)(int);
static char text[] = "abcdefgh";
static int one(int x) { return x + 1; }
static int two(int x) { return x + 2; }
static char *from(int x) { return text + x; }
static double sum(int a, double b) { return a + b; }

static F *full[2][3] = { { one, two, one }, { two, one, two } };
static F *part[3][2] = { { one }, { two, one } };
static F *flat[2][2] = { one, two, two, one };
static F *cube[2][2][2] = { { { one, two }, { two, one } }, { { two, two }, { one, two } } };
F *shared[2][2] = { { one, two }, { two, one } };
static T *names[2][2] = { { from, 0 }, { from, from } };
static D *doubles[2][2] = { { sum, sum }, { 0, sum } };
static R spelled[2][2] = { { one, two }, { two, one } };
static F *empty[4][5];
static F *single[2] = { one, two }, *pair[2][2] = { { two, two }, { one, one } }, *alone;

int main(void) {
    printf("%d %d %d\n", (int)sizeof full, (int)sizeof full[0], (int)sizeof full[1][2]);
    printf("%d %d\n", (int)sizeof cube, (int)sizeof empty);
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 3; j++) printf("%d ", full[i][j](10 * i + j));
    printf("\n%d %d %d %d\n", part[0][0](1), part[0][1] == 0, part[1][1](1), part[2][0] == 0);
    printf("%d %d\n", flat[0][1](1), flat[1][1](1));
    for (int i = 0; i < 8; i++) printf("%d ", cube[i / 4][i / 2 % 2][i % 2](i));
    printf("\n%d %s %s %d\n", shared[1][0](5), names[0][0](1), names[1][1](6), names[0][1] == 0);
    printf("%g %d\n", doubles[1][1](4, .5), spelled[1][0](5));
    empty[3][4] = two;
    empty[0][4] = one;
    printf("%d %d %d\n", empty[3][4](1), empty[0][4](1), empty[3][3] == 0);
    alone = pair[1][1];
    printf("%d %d %d\n", single[1](1), pair[0][1](1), alone(1));
    full[0][0] = full[0][1];
    printf("%d\n", full[0][0](1));
    return 0;
}
