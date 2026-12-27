// covers: C99-6.5.6
/* A pointer to an array whose elements are pointers, records or double moves by the whole array and an index into the
   array gives an element, for each place such a pointer can stand in; also the address of an array of pointers. */
#include <stdio.h>

struct pair { int a; short b; };
typedef struct pair trio[3];

static const char *words[4][3] = {{"ab", "cd", "ef"}, {"gh", "ij", "kl"}, {"mn", "op", "qr"}, {"st", "uv", "wx"}};
static double real[4][3];
static int cube[4][2][3];
static const char *(*file_row)[3] = words + 1;
static double (*file_real)[3];
static struct pair (*file_pairs[2])[3];
static int (*file_cube[3])[2][3] = {cube, 0, cube};

struct holder { int k; const char *(*w)[3]; int *(*p)[2]; int n; };

static long at(const void *p, const void *base) { return (long)((const char *)p - (const char *)base); }

/* W points to rows of three, BASE is the first of four; VALUE prints an element. */
#define ROWS(w, base, field) do { \
    w = base; \
    printf("%d %d %d ", (int)(sizeof *w / sizeof **w), (int)(sizeof *w == 3 * sizeof base[0][0]), (int)(sizeof w[1] == sizeof base[1])); \
    printf("%ld %ld %ld ", at(w + 1, base) / (long)sizeof base[0], at(one + w, base) / (long)sizeof base[0], (long)(&w[3] - w)); \
    w++; printf("%d ", (int)(w == base + 1)); w += 2; printf("%d ", (int)(w == base + 3)); --w; \
    printf("%d ", (int)(w-- == base + 2)); printf("%d ", (int)(w == base + 1)); \
    printf("%d %d %d ", (int)(w[1][2] field), (int)((*w)[one] field), (int)((*(w + one))[2] field)); \
    printf("%d %d\n", (int)((**w) field), (int)((*(*w + 2)) field)); \
} while (0)

static int one = 1;

static void parameter(const char *(*w)[3], const char *t[][3], int (*c)[2][3], int (*d)[2][2][3]) {
    ROWS(w, words, [0]);
    printf("%s ", t[1][2]); t++; printf("%s\n", (*t)[0]);
    printf("%d %d %d\n", (int)(sizeof *c / sizeof(int)), c[1][1][2], (int)(sizeof *d / sizeof(int)));
    printf("%d %d\n", (int)(sizeof **d / sizeof(int)), d[0][1][1][2]);
}

int main(void) {
    trio pairs[4];
    int count = 0;
    file_pairs[0] = pairs;
    for (int i = 0; i < 4; i++) for (int j = 0; j < 3; j++) {
        real[i][j] = count; pairs[i][j].a = count; pairs[i][j].b = (short)(count + 50); count++;
        cube[i][0][j] = count; cube[i][1][j] = count + 20;
    }
    static int four[2][2][3] = {{{0}}};
    int (*block)[2][3] = four;
    block[1][1][2] = 9;

    const char *(*w)[3];
    double (*r)[3];
    struct pair (*s)[3];
    static const char *(*kept)[3] = words;
    ROWS(w, words, [1]); ROWS(r, real, + 1); ROWS(s, pairs, .b); ROWS(kept, words, [0]);

    printf("%s %d %d\n", (*file_row)[1], (int)(file_real == 0), (int)sizeof file_pairs / (int)sizeof *file_pairs);
    ROWS(file_row, words, [0]); ROWS(file_real, real, ); ROWS(file_pairs[one], pairs, .a);
    printf("%d %d %d\n", (*file_pairs)[0][2].b, file_cube[one] == 0, file_cube[2][1][1][2]);

    int *few[2][2] = {{&pairs[0][1].a, &pairs[1][2].a}, {&pairs[2][0].a, &pairs[3][1].a}};
    struct holder h = {1, words, few, 7}, *p = &h;
    ROWS(h.w, words, [0]); ROWS(p->w, words, [1]);
    printf("%d %d %d %d\n", h.n, *p->p[1][1], *(*h.p)[one], (int)(sizeof *h.p / sizeof(void *)));
    p->p[0][1] = p->p[1][0]; printf("%d\n", *few[0][1]);

    /* arrays of such pointers, with braces */
    const char *(*e[3])[3] = {words, words + 2};
    int (*f[3])[2][3] = {[1] = cube + 1, cube + 3};
    ROWS(e[one], words, [0]); ROWS((*e), words, [1]);
    printf("%d %d %d\n", e[2] == 0, f[0] == 0, f[2][0][1][2] + (**(f + 1))[0][1]);

    /* the address of the array itself */
    printf("%d %d\n", (int)(sizeof *&e / sizeof e[0]), (int)(sizeof *&f / sizeof f[0]));
    printf("%d %d\n", (int)(at(&e + 1, &e) == (long)sizeof e), (int)(at(&f + 1, &f) == (long)sizeof f));
    printf("%s %d\n", (*&e)[0][1][2], (*&f)[1][0][1][2]);
    printf("%d\n", (int)(at((*&e)[0] + 1, e[0]) == (long)sizeof words[0]));
    const char *names[4] = {"one", "two", "six", "ten"};
    const char *(*all)[4] = &names;
    printf("%d %d %s %s\n", (int)(at(&names + 1, names) == (long)sizeof names), (int)(sizeof *&names / sizeof *names),
           (*all)[3], (*&names)[one]);
    const char *table[2][3] = {{"a", "b", "c"}, {"d", "e", "f"}};
    const char *(*line)[3] = table;
    line++;
    printf("%s %d %s\n", (*line)[1], (int)(at(*table + 1, table) == (long)sizeof(void *)), *(*(table + one) + 2));

    parameter(words, words + 1, cube + 1, &four);
    return 0;
}
