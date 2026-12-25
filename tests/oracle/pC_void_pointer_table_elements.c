// covers: C99-6.7.5.2 C99-6.5.2.1
/* The elements of tables of pointers to void: each one has a place of its own, in every storage class and shape. */
#include <stdio.h>

typedef void *any;
struct plain { char a; void *m[2][2]; int z; };
struct deep { void **m[2][2]; int z; };
struct readonly { const void *m[2][2]; int z; };
struct named { any m[2][2]; int z; };
struct narrow { void *m[2][1]; int z; };
struct cube { void *m[2][2][2]; int z; };
union either { void *m[2][2]; void *flat[4]; };
static int v[8] = {1, 2, 3, 4, 5, 6, 7, 8};
static void *p[8];
static void *file_plain[2][2] = {{v, v + 1}, {v + 2, v + 3}};
static void **file_deep[2][2];
static void *file_cube[2][2][2];

#define FILL2(t, n, s) for (int i = 0; i < 2; i++) for (int j = 0; j < n; j++) t[i][j] = s + i * n + j
#define READ2(name, t, n) do { printf(name); for (int i = 0; i < 2; i++) for (int j = 0; j < n; j++) \
    printf(" %d", *(int *)t[i][j]); printf("\n"); } while (0)

int main(void) {
    struct plain a, *pa = &a;
    struct deep b;
    struct readonly c;
    struct named d;
    struct narrow e;
    struct cube f;
    union either u;
    void *la[2][2];
    any ld[2][2];
    void *lc[2][2][2];
    static void *kept[2][2];
    a.z = b.z = c.z = d.z = e.z = f.z = 42;
    for (int i = 0; i < 8; i++) p[i] = v + i;
    FILL2(a.m, 2, v); FILL2(b.m, 2, p); FILL2(c.m, 2, v); FILL2(d.m, 2, v); FILL2(e.m, 1, v); FILL2(u.m, 2, v);
    FILL2(la, 2, v); FILL2(ld, 2, v); FILL2(kept, 2, v); FILL2(file_deep, 2, p);
    for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) for (int k = 0; k < 2; k++)
        f.m[i][j][k] = lc[i][j][k] = file_cube[i][j][k] = v + i * 4 + j * 2 + k;
    READ2("plain", a.m, 2); READ2("arrow", pa->m, 2); READ2("readonly", c.m, 2); READ2("named", d.m, 2);
    READ2("narrow", e.m, 1); READ2("union", u.m, 2); READ2("local", la, 2); READ2("local named", ld, 2);
    READ2("static", kept, 2); READ2("file", file_plain, 2);
    printf("deep %d %d %d %d\n", *(int *)*b.m[0][1], *(int *)*b.m[1][0], *(int *)*file_deep[0][0], *(int *)*file_deep[1][1]);
    for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) for (int k = 0; k < 2; k++)
        printf("%d %d %d,", *(int *)f.m[i][j][k], *(int *)lc[i][j][k], *(int *)file_cube[i][j][k]);
    printf("\n%d %d %d %d\n", (int)sizeof f.m, (int)sizeof f.m[0], (int)sizeof f.m[0][0], (int)sizeof(struct cube));
    printf("%d %d %d %d\n", (int)sizeof lc, (int)sizeof lc[0], (int)sizeof file_cube, (int)sizeof file_cube[0]);
    printf("%d %d %d %d\n", (int)sizeof a.m[0][0], (int)sizeof b.m[0][0], (int)sizeof d.m[1][1], (int)sizeof la[1][0]);
    printf("%d %d\n", *(int *)u.flat[2], *(int *)u.flat[3]);
    printf("%d %d %d %d %d %d\n", a.z, b.z, c.z, d.z, e.z, f.z);
    return 0;
}
