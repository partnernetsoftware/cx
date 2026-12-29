#include <stdio.h>
/* __typeof__ of the name of a type declares objects in a block, and the name of an object hides that of a type. */
typedef int number;
struct pair { int left, right; };
static int twice(int x) { return 2 * x; }
#define KIND(e) _Generic(e, int *: 1, const int *: 2, volatile int *: 3, unsigned char *: 4, int **: 5, int (*)[3]: 6, default: 9)

int main(void) {
    struct pair pair = {3, 4};
    __typeof__(int) one = 1, *at = &one, row[2] = {5, 6};
    __typeof__(int *) to = &pair.right;
    __typeof__(const int) fixed = 7;
    __typeof__(volatile int *) moving = &one;
    __typeof__(unsigned char) small = 300;
    __typeof__(double) half = 0.5;
    __typeof__(struct pair *) both = &pair;
    __typeof__(int (*)(int)) call = twice;
    __typeof__(__typeof__(int *)) again = &pair.left;
    __typeof__(number *) *deep = &to;
    __typeof__(void *) any = &pair;
    static __typeof__(long long) kept = 5000000000;
    printf("%d %d %d %d\n", one, *at, row[1], *to);
    printf("%d %d %d %g\n", fixed, *moving, small, half);
    printf("%d %d %d %d %d %lld\n", both->right, call(8), *again, **deep, any == &pair, kept);
    printf("%d %d %d %d %d\n", KIND(&one), KIND(to), KIND(&fixed), KIND(moving), KIND(&small));
    printf("%d %d %d %d\n", KIND(&both->left), KIND(deep), KIND(again), KIND((__typeof__(int (*)[3]))0));
    {
        unsigned char number = 200;
        __typeof__(number) sum = number + 100;
        printf("%d %d\n", sum, KIND(&sum));
    }
    return 0;
}
