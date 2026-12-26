// covers: C99-6.5.3.4 C99-6.7.5.2
/* A table of void pointers with two dimensions, in every place, takes the size and the step of its elements; one that is
 * not used takes no more of the stack than that. */
#include <stdio.h>

static void *kept[2][2];

static void unused(void) { void *t[2][2]; puts("unused"); }
static void unused_const(void) { const void *t[3][2]; const void *p = &t; printf("const %d\n", p != 0); }
static void unused_cube(void) { void *t[2][2][2]; int z = 5; printf("cube %d\n", z); }
static void unused_beside(void) { void *t[2][2]; int z = 5; printf("beside %d\n", z); }
static void zeroed(void) { void *t[2][2] = {{0}}; puts("zeroed"); }
static void sizes(void) {
    void *t[2][2]; void **u[2][2];
    u[1][0] = 0;
    printf("sizes %d %d %d\n", (int)sizeof t, (int)sizeof kept, (int)sizeof u);
}
static void stored(void) { void *t[2][2]; t[1][1] = 0; printf("stored %d\n", t[1][1] == 0); }
static void member(void) { struct { void *t[2][2]; int k; } s; s.k = 3; printf("member %d %d\n", s.k, (int)sizeof s); }
static void steps(void) {
    void *t[2][3];
    for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) t[i][j] = (char *)&t + i * 10 + j;
    for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) printf("%d ", (int)((char *)t[i][j] - (char *)&t));
    printf("%d %d\n", (int)sizeof t[1], (int)((char *)&t[1] - (char *)t));
}
int main(void) {
    unused(); unused_const(); unused_cube(); unused_beside(); zeroed(); sizes(); stored(); member(); steps();
    return 0;
}
