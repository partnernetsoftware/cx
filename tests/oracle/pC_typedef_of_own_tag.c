// covers: C99-6.7.2.3
/* typedef struct S S; names the record of file scope, whatever a struct S of a block is; and a record that has a typedef
 * name and no tag of that name is not struct NAME. */
#include <stdio.h>
#define STEP(p) ((int)((char *)((p) + 1) - (char *)(p)))
struct Same { char a[7]; };
typedef struct Same Same;
typedef struct Behind Behind;
struct Behind { char a[9]; };
typedef struct Whole { char a[11]; } Whole;
typedef union Both { char a[13]; } Both;
typedef struct { long long l[3]; } Bare;
struct Bare { char c[7]; };
struct First { char c[5]; };
typedef struct { short s[4]; } First;
typedef struct Other { int i; } Named;
struct Named { char c[3]; };

static int taken(Same *p, Same v) { return STEP(p) * 100 + v.a[6]; }
static Same given(int n) { Same r = {{0}}; r.a[6] = (char)n; return r; }
static int bare(Bare *p, struct Bare *q, struct First *r, First *s) { return STEP(p) * 1000 + STEP(q) * 100 + STEP(r) * 10 + STEP(s); }

int main(void) {
    Same out[2];
    struct Bare tagged[2], *t = tagged;
    Bare plain[2], *b = plain;
    struct First few[2];
    First pair[2];
    struct Named small[2];
    Named number = {70000};
    {
        struct Same { char b[3]; };
        struct Behind { char b[2]; };
        struct Whole { char b[4]; };
        union Both { char b[5]; };
        Same x[2], *p = x;
        struct Same y, *q = &y;
        Behind behind;
        Whole whole;
        Both both;
        x[1].a[6] = 1;
        p++;
        p->a[6] += 41;
        y.b[2] = 6;
        printf("%d %d %d %d\n", (int)sizeof x[0], (int)sizeof y, STEP(p), STEP(q));
        printf("%d %d %d\n", x[1].a[6], y.b[2], taken(p, given(8)));
        printf("%d %d %d\n", (int)sizeof behind, (int)sizeof whole, (int)sizeof both);
        printf("%d %d %d\n", (int)sizeof(struct Behind), (int)sizeof(struct Whole), (int)sizeof(union Both));
        {
            typedef struct Same Same;
            Same z;
            z.b[2] = 5;
            printf("%d %d %d\n", (int)sizeof z, z.b[2], (int)sizeof(Same));
        }
        {
            typedef Same Again;
            struct Same { char d[17]; };
            Again a;
            a.a[6] = 4;
            printf("%d %d %d %d\n", (int)sizeof a, a.a[6], (int)sizeof(Same), (int)sizeof(struct Same));
        }
    }
    out[1] = given(9);
    printf("%d %d %d\n", (int)sizeof(Same), (int)sizeof(struct Same), out[1].a[6]);
    t++;
    b++;
    t->c[6] = 3;
    b->l[2] = 70000;
    printf("%d %d %d %d\n", (int)sizeof(struct Bare), (int)sizeof(Bare), tagged[1].c[6], (int)plain[1].l[2]);
    printf("%d %d %d\n", bare(plain, tagged, few, pair), (int)sizeof(struct First), (int)sizeof(First));
    small[1].c[2] = 2;
    printf("%d %d %d %d\n", (int)sizeof small, (int)sizeof number, small[1].c[2], number.i);
    return 0;
}
