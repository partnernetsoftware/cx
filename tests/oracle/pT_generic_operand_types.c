#include <stdio.h>
/* The type of an operand of _Generic: a call that returns signed char or long long, a member of a volatile object,
 * a compound literal of a qualified type and typeof of a type or of a qualified name. */
struct pair { int left; int right[3]; };
typedef struct { int number; int row[3]; const int fixed; int grid[2][3]; struct pair pair; int **names; } record;

static signed char small(int x) { return (signed char)x; }
static long long wide(int x) { return x * 5000000000ll; }
static char plain(int x) { return (char)x; }

#define KIND(e) _Generic(e, int: 1, char: 2, signed char: 3, long: 4, long long: 5, \
    int *: 8, const int *: 9, volatile int *: 10, const volatile int *: 11, int (*)[3]: 12, volatile int (*)[3]: 13, \
    signed char *: 14, long long *: 15, char *: 16, long *: 17, default: 99)

int main(void) {
    signed char (*to_small)(int) = small;
    long long (*to_wide)(int) = wide;
    volatile record shaky = {1, {2, 3, 4}, 5, {{6}}};
    volatile record *at = &shaky;
    record still = {7, {8, 9, 10}, 11, {{12}}};
    const record *seen = &still, **through = &seen;
    record *plainly = &still;
    const int fixed = 13;
    volatile int moving = 14;
    printf("%d %d %d %d\n", KIND(small(1)), KIND((small)(1)), KIND((*small)(1)), KIND(plain(1)));
    printf("%d %d %d %d\n", KIND(to_small(1)), KIND((*to_small)(1)), KIND(wide(1)), KIND(to_wide(1)));
    printf("%d %d %d\n", KIND((0, wide(1))), KIND(small(1) + 0), KIND(wide(1) + 1));
    printf("%d %d %d %d\n", KIND(&shaky.number), KIND(shaky.row), KIND(&shaky.row), KIND(shaky.grid));
    printf("%d %d %d %d\n", KIND(&at->number), KIND(at->row + 1), KIND(&at->fixed), KIND(at->grid[1]));
    printf("%d %d %d %d\n", KIND(shaky.number), KIND(&still.number), KIND(still.row), KIND(&still.fixed));
    printf("%d %d %d %d\n", KIND(&(*seen).number), KIND(&(*at).number), KIND(&(*at).fixed), KIND(&(*plainly).number));
    printf("%d %d %d %d\n", KIND(&(*at).row), KIND(&(*seen).pair.left), KIND(&(seen->pair).left), KIND(&(at->pair).right[1]));
    printf("%d %d %d %d\n", KIND(at->names[1]), KIND(seen->names[1]), KIND(*at->names), KIND(&at->names[1][2]));
    printf("%d %d %d %d\n", KIND(&(**through).number), KIND(&(seen[0]).number), KIND(&((*at)).number), KIND(&(shaky).number));
    printf("%d %d %d\n", KIND((const int){1}), KIND(&(const int){1}), KIND((volatile int){1}));
    printf("%d %d %d\n", KIND((__typeof__(int) *)0), KIND((__typeof__(const int) *)0), KIND((__typeof__(signed char) *)0));
    printf("%d %d %d\n", KIND((__typeof__(fixed) *)0), KIND((__typeof__(moving) *)0), KIND((__typeof__(still.number) *)0));
    printf("%d %d\n", KIND((__typeof__(small(1)) *)0), KIND((__typeof__(wide(1)) *)0));
    printf("%d %d\n", KIND((__typeof__(int *))0), KIND((__typeof__(const int *))0));
    printf("%d %d %d\n", (*at).number, (*seen).pair.left, (*seen).row[2]);
    printf("%d %lld %d %d %d\n", to_small(300), to_wide(2), shaky.row[2] + at->grid[0][0], fixed, moving);
    return 0;
}
