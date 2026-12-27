// covers: C99-6.7.2.3
/* A typedef that defines struct S leaves the tag usable, whatever the typedef is called and wherever it stands. */
#include <stdio.h>
#include <stddef.h>

typedef struct S { char c[3]; int a; long long b; } T;
typedef union U { int a; char c[12]; } V;
typedef enum E { E1 = 3, E2 } F;
typedef struct Early Early;
typedef struct Early { struct Early *next; int v; } Again;
struct Ahead;
typedef struct Ahead { int v; struct Ahead *next; } *Link, Node;
typedef struct Both { char c[5]; } Alias, Both;

/* The same words name other things here. */
typedef char Word;
typedef struct Word { short s[7]; } Longer;

static struct S one = {.a = 5};
static union U two = {6};
static enum E three = E2;
struct S row[2] = {{{1}, 2, 3}, {{4}, 5, 6}};
extern struct S row[2];
struct Holder { struct S s; union U u; enum E e; struct S *p; T t[2]; };

static struct S make(int a) { struct S s = one; s.a = a; return s; }
static struct Word word(int n) { struct Word w = {{0}}; w.s[6] = (short)n; return w; }
static T *pick(struct S *s, int i) { return s + i; }
static int sum(struct S s, union U u, const struct S *p, enum E e) { return s.a * 1000 + u.a * 100 + p->a * 10 + (int)e; }
static int old(struct Word w, Word c) { return w.s[6] * 10 + c; }

int main(void) {
    struct S local = make(7), list[3] = {{.a = 1}, {.b = 2}}, *p = &local;
    struct Holder h = {.s = {.a = 8}, .u = {9}, .e = E1};
    T alias = local;
    Early early = {0, 4};
    struct Early *link = &early;
    Again again = {link, 6};
    Node last = {2, 0};
    struct Ahead first = {1, &last};
    Link walk = first.next;

    h.p = &h.s;
    h.t[1] = *p;
    list[2] = alias;
    p = &alias;
    printf("%d %d %d %d\n", (int)sizeof(struct S), (int)sizeof(union U), (int)sizeof(struct Holder), (int)offsetof(struct S, b));
    printf("%d %d %d %d\n", list[0].a, (int)list[1].b, list[2].a, h.t[1].a);
    printf("%d %d %d\n", sum(local, two, &h.s, three), pick(row, 1)->a, ((struct S){.a = 11}).a);
    printf("%d %d %d\n", again.next->v, again.v, walk->v + first.v);
    printf("%d %d %d\n", (int)sizeof(Alias), (int)sizeof(struct Both), (int)sizeof(Both));
    printf("%d %d %d %d\n", (int)sizeof(struct Word), (int)sizeof(Word), old(word(12), 3), word(4).s[6]);
    for (struct S s = {.a = 2}; s.a < 4; s.a++) printf("%d ", s.a);
    for (struct S *q = list; q < list + 3; q++) printf("%d ", q->a);
    for (struct Word w = {{1}}; w.s[0] < 3; w.s[0]++) printf("%d ", w.s[0] + w.s[6]);
    printf("%d\n", (int)((char *)(p + 1) - (char *)p));
    {
        struct S { char z[21]; } inner = {{0}};
        struct Both { char z[9]; };
        T outer = one;
        Both both;
        Alias other;
        inner.z[20] = 7;
        printf("%d %d %d %d\n", (int)sizeof(struct S), inner.z[20], outer.a, (int)sizeof outer);
        printf("%d %d %d\n", (int)sizeof(struct Both), (int)sizeof both, (int)sizeof other);
    }
    {
        typedef struct S { short s[5]; } In, *To, Pair[2];
        struct S in = {{1, 2, 3, 4, 5}};
        In copy = in;
        To to = &copy;
        Pair pair;
        pair[1] = *to;
        printf("%d %d %d %d\n", (int)sizeof in, to->s[4], pair[1].s[3], (int)sizeof(Pair));
    }
    return 0;
}
