// covers: C99-6.5.3 C99-6.5.3.4
/* *&a of an array of pointers to functions is the array: it has its size, and its elements can be called.  The same
 * array through a pointer to it, in a member, in a parameter and as a row of another array. */
#include <stdio.h>

typedef int (*Op)(int);
typedef long (*Wide)(long, char);
struct Table { char mark; Op step[3]; Op raw[2]; };

static int inc(int x) { return x + 1; }
static int twice(int x) { return x * 2; }
static long wide(long x, char c) { return x + c; }

static Op pair[2] = { inc, twice }, grid[2][3] = { { inc, twice, inc }, { twice, inc, twice } };
static int (*raw[4])(int) = { twice, inc, twice, inc };
static Wide far[5] = { wide, wide, wide, wide, wide };
static struct Table table = { 1, { twice, inc, twice }, { inc, twice } };
static int number[3];

/* sizes as a count of pointers: a pointer has 4 bytes on some hosts */
#define COUNT(e) (int)(sizeof(e) / sizeof(void *))

static int through(Op (*all)[2]) { return COUNT(*all) * 100 + (*all)[0](4) * 10 + (*all)[1](4); }

int main(void) {
    Op local[2] = { twice, inc };
    static Op kept[6] = { inc, twice, inc, twice, inc, twice };
    int (*bare[3])(int) = { inc, twice, inc };
    struct Table *at = &table;
    Op (*first)[2] = &pair;
    __typeof__(&pair) same = &pair;

    printf("%d %d %d %d %d\n", COUNT(*&pair), COUNT(*&local), COUNT(*&grid), COUNT(*&grid[1]), COUNT(*&*&pair));
    printf("%d %d %d %d\n", COUNT(*&raw), COUNT(*&bare), COUNT(*&kept), COUNT(*&far));
    printf("%d %d %d\n", COUNT(*&table.step), COUNT(*&at->raw), COUNT(*&at->step));
    printf("%d %d %d %d\n", COUNT(*first), COUNT(*same), COUNT((*&pair)[0]), COUNT(&pair));
    printf("%d\n", sizeof(*&number) == 3 * sizeof(int));

    printf("%d %d %d\n", (*&pair)[1](5), (*&local)[1](5), (*&grid[1])[0](5));
    printf("%d %d %d\n", (*&raw)[2](6), (*&bare)[1](6), (*&kept)[5](6));
    printf("%ld %d %d\n", (*&far)[4](7, 'a'), (*&table.step)[0](7), (*&at->raw)[1](7));
    printf("%d %d %d %d\n", (*first)[1](8), (*same)[0](8), through(&pair), through(&local));
    return 0;
}
