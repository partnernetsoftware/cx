#include <stdio.h>

struct Pair { char a; short b; char c; };
typedef struct Pair Pair;
typedef int *IntPtr;
typedef short Row[7];

static int touches;
static int bump(void) { touches++; return 4; }
enum { PAIR_ALIGNMENT = _Alignof(Pair), INT_ALIGNMENT = _Alignof(int) };
static char storage[_Alignof(Row) + _Alignof(IntPtr)];

int main(void) {
    Pair obj;
    Pair *p = &obj;
    float real;
    char bytes[64];
    int grid[2][3];
    size_t side = __alignof__(bump() + 0ULL);
    printf("%zu %zu %zu %zu %zu %zu %zu\n",
           _Alignof(char), _Alignof(short), _Alignof(int), _Alignof(float),
           _Alignof(double), _Alignof(long double), _Alignof(void *));
    printf("%zu %zu %zu %zu %zu %zu %zu\n",
           _Alignof(struct Pair), __alignof__(obj), __alignof__(*p), _Alignof(int[2][3]),
           __alignof__(grid[1]), __alignof__(bytes), __alignof__(p->b));
    printf("%zu %zu %zu %zu\n", __alignof__(real), __alignof__(1.0f),
           __alignof__(1.0L), _Alignof(int (*)[3]));
    printf("%d %d %zu %zu %d\n", PAIR_ALIGNMENT, INT_ALIGNMENT, sizeof storage, side, touches);
    return 0;
}
