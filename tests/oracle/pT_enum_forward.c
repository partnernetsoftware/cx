/* GNU forward declarations of enumerations: the tag alone, pointers, prototypes, members, block scope. */
#include <stdio.h>

enum shade;
enum shade;
enum level *g_level;
struct node { enum shade *s; const enum level *l; struct node *next; };
static enum shade darker(enum shade s);
static int count(const enum level *l, int n);
typedef enum shade *shade_ptr;
typedef enum shade (*shade_fn)(enum shade);
extern int apply(enum shade (*f)(enum shade), enum shade);

enum shade { LIGHT, MID, DARK };
enum level { LOW = -1, HIGH = 7 };
enum shade g_shade = MID;
enum shade;

static enum shade darker(enum shade s) { return s == DARK ? DARK : (enum shade)(s + 1); }
static int count(const enum level *l, int n) {
    int c = 0;
    for (int i = 0; i < n; i++) c += l[i] == HIGH;
    return c;
}
int apply(enum shade (*f)(enum shade), enum shade s) { return f(s) * 10 + s; }

static int block(void) {
    enum local;
    enum local *p = 0;
    enum local { ONE = 1, TWO };
    enum local v = TWO;
    p = &v;
    return *p + ONE;
}

int main(void) {
    enum level lv[4] = {HIGH, LOW, HIGH, HIGH};
    enum shade one = DARK;
    shade_ptr sp = &one;
    shade_fn fn = darker;
    struct node n = {&g_shade, lv + 1, 0};
    g_level = lv;
    printf("%d %d %d\n", darker(LIGHT), darker(g_shade), darker(*sp));
    printf("%d %d %d\n", count(lv, 4), *g_level, g_level[1]);
    printf("%d %d %d\n", *n.s, n.l[0], n.l[1]);
    printf("%d %d %d\n", fn(LIGHT), apply(darker, MID), block());
    *n.s = DARK;
    g_level[3] = LOW;
    printf("%d %d %d\n", g_shade, lv[3], (int)sizeof(enum shade));
    return 0;
}
