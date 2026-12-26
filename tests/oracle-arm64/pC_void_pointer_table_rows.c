// covers: C99-6.5.3.4 C99-6.7.5.2
/* Tables of void pointers next to a pointer to a row of them and to a table of pointers to function. */
#include <stdio.h>

static void calls(void) { void (*f[2][2])(void); int z = 5; printf("calls %d %d\n", z, (int)sizeof f); }
static void row(void) { void *one[4]; void *(*p)[4] = &one; printf("row %d\n", (int)sizeof *p); }
static void rows(void) {
    const void *t[2][2] = {{"a", "b"}, {"c", "d"}}; const void *(*p)[2] = t;
    printf("%s%s %d\n", (char *)t[1][0], (char *)p[1][1], (int)sizeof *p);
}

int main(void) {
    calls(); row(); rows();
    return 0;
}
