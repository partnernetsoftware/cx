// covers: C99-6.5.6 C99-6.5.3
/* A pointer to a row keeps the qualifiers of the elements in every declaration, and extern declares it like any other
 * object: before its definition, in a block, and with two extents. */
#include <stdio.h>
typedef int F(int);
typedef F *T;
typedef struct { int x, y; } A;
typedef const int CI;
#define Q(e, ...) _Generic(e, __VA_ARGS__: 1, default: 2)
#define B(a, b) (int)((char *)(a) - (char *)(b))

extern const A (*early)[3];
extern CI (*plane)[2][3];
extern const char *(*table[2])[3];

const int (*file)[2];
volatile A (*hidden)[2];
struct M { const int (*row)[4]; } m;
static const A a[3] = {{1, 2}};
static CI b[2][2][3] = {{{5}}, {{6}}};

static int uses(void) {
    early = &a;
    plane = b;
    return (*early)[0].y * 10 + B(early + 1, early) / (int)sizeof(A) + plane[1][0][0] + Q(*early, const A *) * 100 + Q(*early, A *) * 1000;
}
const A (*early)[3];
CI (*plane)[2][3];
const char *(*table[2])[3];

int main(void) {
    const T (*n)[2];
    static const int (*s)[2];
    const T *(*p)[2];
    printf("%d\n", uses());
    printf("%d %d %d %d\n", Q(*n, const T *), Q(*n, T *), Q(*s, const int *), Q(s, int (*)[2]));
    printf("%d %d %d\n", Q(*p, const T **), Q(*p, T **), Q(m.row, const int (*)[4]));
    printf("%d %d %d %d\n", Q(file, const int (*)[2]), Q(file, int (*)[2]), Q(*hidden, volatile A *), Q(*hidden, A *));
    printf("%d %d\n", Q(*table[1], const char **), (int)sizeof *table[1] / (int)sizeof(char *));
    {
        extern CI (*plane)[2][3];
        printf("%d %d %d\n", B(plane + 1, plane) / (int)sizeof(int), Q(plane, CI (*)[2]), (int)sizeof *plane / (int)sizeof(int));
    }
    return 0;
}
