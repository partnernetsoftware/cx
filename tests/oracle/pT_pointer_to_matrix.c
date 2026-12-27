// covers: C99-6.5.3.4
/* int (*w)[3][4] points to an array of arrays: sizeof *w is the whole array, ++ and += move by it, and a member of that
 * type is one pointer. malloc(n * sizeof *w) has room for every element. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct cell { char c[3]; double d; };
struct in { char a; int (*w)[3][4]; char b; };
struct deep { short (*w)[2][3][5]; char (*x)[7]; long long (*y)[2][2]; struct cell (*z)[2][3]; double (*d)[3][2]; };
struct both { struct in one[2]; struct in *to; };
static int cube[6][3][4];
static long at(const void *p, const void *base) { return (long)((const char *)p - (const char *)base); }
#define SIZES(p) printf("%d %d %d %d %d %d %d %d\n", (int)sizeof *p, (int)sizeof(*p), (int)sizeof **p, (int)sizeof ***p, \
                        (int)sizeof p[0], (int)sizeof p[0][0], (int)sizeof *p[0], (int)sizeof p)
#define STEPS(p, base) do { \
    p = base; p++; printf("%ld ", at(p, base)); ++p; printf("%ld ", at(p, base)); p--; printf("%ld ", at(p, base)); \
    --p; printf("%ld ", at(p, base)); p += 1; printf("%ld ", at(p, base)); p += two; printf("%ld ", at(p, base)); \
    p -= 1; printf("%ld ", at(p, base)); printf("%ld ", at(p++, base)); printf("%ld ", at(p, base)); \
    printf("%ld ", at(++p, base)); p -= two; printf("%ld ", at(p--, base)); printf("%ld ", at(--p, base)); \
    p = base; printf("%ld %ld %ld %ld\n", at(p + 1, base), at(&p[two], base), at(*(p + 1), base), at(*p + 1, base)); \
} while (0)
/* The bytes asked for are checked against the elements first; then every element is written and read again. */
#define FILL(p, A, B, field) do { \
    long room = 3 * sizeof *p, need = 3L * A * B * (long)sizeof p[0][0][0]; int ok = 0, n = 0; \
    printf("%ld %ld ", room, need); if (room != need) break; \
    p = malloc(room); if (!p) { printf("no memory\n"); break; } void *start = p; \
    for (int i = 0; i < 3; i++) for (int j = 0; j < A; j++) for (int k = 0; k < B; k++) p[i][j][k] field = n++; \
    n = 0; \
    for (int i = 0; i < 3; i++, p++) for (int j = 0; j < A; j++) for (int k = 0; k < B; k++) ok += (*p)[j][k] field == n++; \
    printf("%d %d %ld\n", ok, n, at(p, start)); free(start); \
} while (0)
static void parameter(int (*p)[3][4], int two) { SIZES(p); STEPS(p, cube); FILL(p, 3, 4, ); }
int main(void) {
    int two = 2;
    void *four = malloc(6 * 2 * 3 * 5 * sizeof(short)); /* no declared type: six short[2][3][5] */
    if (!four) return 1;
    int (*w)[3][4] = cube;
    SIZES(w); STEPS(w, cube); FILL(w, 3, 4, );
    short (*s)[2][3][5];
    SIZES(s); STEPS(s, four); printf("%d\n", (int)sizeof ****s);
    printf("%d\n", (int)(2 * sizeof *s)); s = calloc(2, sizeof *s);
    if (!s) return 1;
    s[1][1][2][4] = 9; printf("%d %ld %ld\n", s[1][1][2][4], at(&s[1][1][2][4], s), at(s + 2, s)); free(s);
    char (*c)[5][6]; unsigned char (*u)[2][9]; long long (*l)[4][2];
    SIZES(c); FILL(c, 5, 6, ); SIZES(u); FILL(u, 2, 9, ); SIZES(l); FILL(l, 4, 2, );
    parameter(cube, two);

    struct in m, *to = &m, row[3];
    printf("%d %d %d\n", (int)sizeof(struct in), (int)sizeof(struct deep), (int)sizeof(struct both));
    memset(&m, 0, sizeof m); m.b = 5; m.w = cube; printf("%d %d\n", m.a, m.b);
    SIZES(m.w); STEPS(m.w, cube); FILL(m.w, 3, 4, );
    SIZES(to->w); STEPS(to->w, cube); FILL(to->w, 3, 4, );
    SIZES(row[two].w); STEPS(row[two].w, cube); FILL(row[two].w, 3, 4, );
    struct both b; b.to = &b.one[1];
    SIZES(b.to->w); STEPS(b.to->w, cube); FILL(b.one[1].w, 3, 4, );
    struct deep d;
    SIZES(d.w); STEPS(d.w, four); FILL(d.y, 2, 2, ); SIZES(d.y);
    FILL(d.z, 2, 3, .d); SIZES(d.z); FILL(d.d, 3, 2, ); SIZES(d.d);
    printf("%d %d\n", (int)sizeof *d.x, (int)sizeof d.x);

    int (*e[3])[3][4];
    printf("%d %d %d %d\n", (int)sizeof e, (int)sizeof *e, (int)sizeof e[0], (int)(sizeof e / sizeof *e));
    SIZES(e[1]); STEPS(e[1], cube); STEPS(e[two], cube); FILL(e[two], 3, 4, );
    STEPS((*e), cube); STEPS((*(e + 1)), cube);
    e[0] = cube + 4; printf("%ld %ld %d\n", at(**e, cube), at((*e)[1], cube), (int)sizeof **e);
    printf("%d %d %d\n", _Generic(w, int *: 1, default: 2), _Generic(m.w, int *: 1, int **: 3, default: 2),
           _Generic(e[1], int *: 1, int **: 3, default: 2));
    free(four);
    return 0;
}
