/* oracle: _Generic compares const and volatile at every level of a pointer, for the value of an object, of an element,
 * behind * and &, and with __typeof__ (C99 6.7.3p9, 6.7.5.1p2).  A pointer to function that is const in its block is
 * not taken for one with other parameters. */
#include <stdio.h>

#define IS(e, T) _Generic(e, T: 1, default: 2)
struct item { int n; };
typedef int *Num;
typedef const char *Text;
typedef int *volatile *Slots;
typedef const char *(*Give)(void);
typedef int (*Step)(int);
typedef int (*Join)(int, int);

static Num num;
static Text text = "text", texts[2] = {"a", "b"};
static Num volatile live[2];
static Slots slots = live;
static struct item const *items[2];
static volatile struct item item;
static struct { Num volatile live[2]; Text text; } record;
static const char *give(void) { return "g"; }
static int step(int x) { return x; }
static Give gives[2] = {give, give};
static Step const fixed = step;

int main(void) {
    Slots const local = live;
    int **const plain = &num;
    Slots const *to_slots = &slots;
    Num volatile *to_live = live;
    Text volatile *to_text = &text;
    Num *const to_num = &num;
    printf("local %d %d %d %d\n", IS(local, Slots), IS(local, int **), IS(plain, int **), IS(plain, Slots));
    printf("behind %d %d %d %d\n", IS(*to_slots, Slots), IS(*to_slots, int **), IS(*local, int *), IS(**to_slots, int *));
    printf("array %d %d %d %d\n", IS(live, Num volatile *), IS(live, Num *), IS(record.live, Num volatile *), IS(record.live, Num *));
    printf("address %d %d %d %d\n", IS(&live[1], Num volatile *), IS(&num, Num volatile *), IS(&*to_live, Num volatile *), IS(&item.n, volatile int *));
    printf("typeof %d %d %d %d\n", IS(to_text, __typeof__(text) *), IS(to_text, __typeof__(to_text)), IS(to_live, __typeof__(num) volatile *), IS(to_num, __typeof__(num) *));
    printf("first %d %d %d %d\n", IS(*texts, const char *), IS(*texts, __typeof__(text)), IS(*items, const struct item *), IS(*gives, const char *(*)(void)));
    printf("const %d %d %d\n", IS(to_num, int **), IS(to_num, int *const *), IS(&plain, int **const *));
    {
        Step const inner = step;
        Step *const to_step = 0;
        Give const text_of = give;
        printf("function %d %d %d\n", IS(inner, int (*)(int, int)), IS(inner, int (*)(const char *)), IS(text_of, const char *(*)(void)));
        printf("pointer %d %d %d\n", IS(to_step, __typeof__(fixed) *), IS(&inner, __typeof__(&fixed)), IS(text_of(), const char *));
    }
    return 0;
}
