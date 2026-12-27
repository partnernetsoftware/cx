// covers: C99-6.7.2.3
/* A tag and a typedef name are separate names: struct T is the record, T the other type, whichever comes first. */
#include <stdio.h>
typedef int T;
struct T { char c[7]; } v[2];
struct Later { short s[5]; };
typedef char Later;
typedef struct { long l[3]; } Other;
typedef Other *Row;
struct Row { char name[11]; };
struct Same { int a, b, c; };
typedef struct Same Same;
typedef struct Word *Link;
typedef char Word;
struct Word { short s[9]; } word[2];
typedef double Real[2];
union Real { char c[3]; };
struct Holder { struct T t[2]; T n; Later z; struct Row r; struct T *link; };
static struct T *kept;
struct Later many[3], *third;
static int step(struct T *p, T n) { p += n; return (int)((char *)p - (char *)v); }
static int size(struct Later *p, Later z) { return (int)((char *)(p + 1) - (char *)p) * 10 + (int)sizeof z; }
static struct T *next(struct T *p) { return p + 1; }
static struct T made(T n) { struct T t = {{0}}; t.c[5] = (char)n; return t; }
int main(void) {
    struct T *p = v, one = {{1, 2, 3, 4, 5, 6, 7}};
    static struct T still[3];
    kept = v;
    third = many + 2;
    v[0].c[4] = 'e';
    p++;
    *(char *)p = 'X';
    printf("%d %c\n", (int)((char *)p - (char *)v), v[0].c[4]);
    printf("%d %d %d %d\n", (int)sizeof(struct T), (int)sizeof(T), (int)sizeof v, (int)sizeof *p);
    printf("%d %d %d\n", (int)sizeof(struct Later), (int)sizeof(Later), (int)sizeof many);
    printf("%d %d %d\n", (int)sizeof(struct Row), (int)sizeof(Row), (int)sizeof(union Real));
    printf("%d %d\n", (int)sizeof(struct Same), (int)sizeof(Same));
    Link link = word;
    link++;
    printf("%d %d %d\n", (int)sizeof(Word), (int)sizeof(struct Word), (int)((char *)link - (char *)word));
    p[0] = one;
    p[-1] = *p;
    printf("%d %d %d\n", v[1].c[6], v[0].c[0], v[0].c[6]);
    kept++;
    kept->c[2] = 9;
    printf("%d %d %d\n", (int)((char *)kept - (char *)v), v[1].c[2], (int)((char *)third - (char *)many));
    printf("%d %d %d\n", step(v, 1), size(many, 1), (int)((char *)next(v) - (char *)v));
    struct T *q = still, got = made(77);
    void *w = v;
    ((struct T *)w)[1].c[0] = 42;
    int sum = 0;
    for (struct T *i = v; i < v + 2; i++) sum += i->c[0];
    printf("%d %d %d %d\n", got.c[5], made(6).c[5], v[1].c[0], sum);
    for (T i = 0; i < 3; i++) { q->c[0] = (char)(i + 1); q++; }
    printf("%d %d %d %d\n", still[0].c[0], still[1].c[0], still[2].c[0], (int)(q - still));
    struct Holder h = {{{{1}}, {{2}}}, -70000, 3, {"row"}, v};
    h.link++;
    h.t[1].c[6] = 8;
    printf("%d %d %s %d %d\n", h.n, h.z, h.r.name, (int)((char *)h.link - (char *)v), h.t[1].c[6]);
    printf("%d %d\n", (int)((char *)&h.t[1] - (char *)&h.t[0]), (int)sizeof h.t);
    {
        struct Later { char c[21]; } in[2], *w = in;
        Later small = 5;
        w++;
        printf("%d %d %d\n", (int)((char *)w - (char *)in), (int)sizeof small, (int)sizeof(struct Later));
    }
    return 0;
}
