// covers: C99-6.7.5.1
/* typeof and _Generic see that a pointer points to an array, how long that is, and that *p is the array itself. */
#include <stdio.h>
#include <stddef.h>

static int g[4][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
static int cube[2][2][3];
static char *w[3][2] = {{"a", "b"}, {"c", "d"}, {"e", "f"}};
struct holder { char *(*rows)[2]; int (*q)[3]; int five[5]; };

#define KIND(x) _Generic((x), int (*)[3]: 1, int *: 2, char *(*)[2]: 3, char **: 4, int **: 5, default: 6)
#define SIZE(x) ((int)(sizeof(x) / sizeof(int)))
#define STEP(a, b) ((int)((const char *)(a) - (const char *)(b)))

static int parameter(int a[][3], char *(*s)[2]) {
    __typeof__(a) b = a;
    __typeof__(s) t = s;
    __typeof__(a[0]) row = {6};
    b++; t++;
    printf("%d %s %d %d\n", (*b)[1], (*t)[1], SIZE(row), row[0] + row[2]);
    return KIND(a) * 10 + KIND(s);
}

int main(void) {
    int (*p)[3] = g;
    int one[3] = {1, 2, 3}, three = 3;
    char *(*s)[2] = w;
    char *names[2] = {"x", "y"};
    struct holder h = {w, g, {5}};

    printf("%d %d %d %d\n", KIND(p), KIND(p + 1), KIND(*p), KIND(p[1] + 1));
    printf("%d %d %d %d\n", KIND(s), KIND(*s), KIND(&s[1]), KIND(s[1]));
    printf("%d %d %d %d\n", KIND(g), KIND(g[1]), KIND(&g[1]), KIND(&g[1][0]));
    printf("%d %d %d %d\n", KIND(&one), KIND(one), KIND(&names), KIND(names));
    printf("%d %d %d %d\n", KIND(cube), KIND(cube[1]), KIND(&cube[1][1]), _Generic(&p, int **: 1, int *(*)[3]: 2, default: 6));
    printf("%d %d %d %d\n", KIND(h.rows), KIND(h.q), KIND(*h.q), KIND(h.five));
    printf("%d %d %d\n", KIND(three ? p : g), KIND(three ? p : 0), _Generic(p, int (*)[4]: 1, default: 2));

    __typeof__(p) a = p, b = p + 1, c;
    __typeof__(*p) copy = {7};
    __typeof__(s) t = s;
    __typeof__(&w[0]) u = w;
    __typeof__(*s) pair = {"k"};
    c = b + 1; t++; u += 2;
    printf("%d %d %d %s %s\n", STEP(b, a) / (int)sizeof(int), (*c)[1], SIZE(*a), (*t)[0], (*u)[1]);
    printf("%d %d %d %s %d\n", SIZE(copy), copy[0], copy[2], pair[0], pair[1] == NULL);

    __typeof__(p) list[2] = {g + 1};
    static __typeof__(p) kept = g + 3;
    __typeof__(list) more = {g, g + 2};
    printf("%d %d %d %d\n", (*list[0])[0], list[1] == NULL, (*kept)[2], more[1][1][1]);

    cube[1][1][2] = 1;
    __typeof__(cube) solid = {{{1, 2, 3}, {4, 5, 6}}};
    __typeof__(cube + 1) plane = solid;
    __typeof__(&names) all = &names;
    __typeof__(h.rows) hr = h.rows;
    __typeof__(h.five) five = {4};
    printf("%d %d %d %s %d %d\n", SIZE(solid), SIZE(*plane), plane[0][1][2], (*all)[1], SIZE(five), five[0]);
    hr++;
    printf("%s %d\n", (*hr)[1], STEP(all + 1, all) == (int)sizeof names);

    int (*v)[three] = g;
    __typeof__(v) next = v + 1;
    printf("%d %d\n", (*next)[2], SIZE(*next));
    __typeof__(one) *whole = &one;
    __typeof__(*s) *rows = s;
    __typeof__(cube[0]) *deep = cube;
    rows++; deep++;
    printf("%d %d %s %d\n", (*whole)[1], SIZE(*whole), (*rows)[0], STEP(deep, cube) / (int)sizeof(int));
    _Alignas(32) __typeof__(p) far = g + 1;
    char gap = 1;
    _Alignas(64) __typeof__(g[0]) *farther = g;
    static _Alignas(64) __typeof__(p) fixed = g + 2;
    printf("%d %d %d\n", (int)((size_t)&far % 32), (int)((size_t)&farther % 64), (int)((size_t)&fixed % 64));
    printf("%d %d %d %d\n", (*far)[0], (*farther)[1], (*fixed)[1], gap);
    printf("%d\n", parameter(g, w));
    return 0;
}
