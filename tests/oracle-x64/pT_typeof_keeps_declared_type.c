/* GNU C: an object declared with __typeof__ has the qualifiers and the exact type of the operand, together
 * with the qualifiers that stand next to __typeof__. The arm64 back end drops them, so this one is here. */
#include <stdio.h>

#define KIND(x) _Generic(&(x), int *: 1, const int *: 2, volatile int *: 3, const volatile int *: 4, \
    long *: 5, long long *: 6, const long long *: 7, char *: 8, signed char *: 9, const signed char *: 10, \
    const char **: 11, const char *const *: 12, char *const *: 13, char *volatile *: 14, unsigned *: 15, \
    float *: 16, const float *: 17, const char *volatile *: 18, default: 99)

const int limit = 3;
volatile int moving = 4;
long long wide;
signed char tiny;
const char *text = "abc";
char *writable;

static __typeof__(limit) a = 1;
static volatile __typeof__(limit) b = 1;
static __typeof__(moving) c = 1;
static const __typeof__(moving) d = 1;
static __typeof__(wide) e = 1;
static const __typeof__(wide) f = 1;
static __typeof__(tiny) g = -1;
static const __typeof__(tiny) h = -1;
static __typeof__(text) i;
static const __typeof__(text) j = "j";
static const __typeof__(writable) k = 0;
static __typeof__(limit * 2) l = 1;
static const __typeof__(1.0f) m = 1;
static __typeof__(limit) const n = 1;
typedef __typeof__(limit) Fixed;
typedef struct { __typeof__(limit) one; const __typeof__(tiny) two; __typeof__(wide) three; } Row;

int main(void) {
    const __typeof__(wide) la = 1;
    volatile __typeof__(writable) lb = 0;
    const __typeof__(limit * moving) lc = 1;
    volatile __typeof__(text) ld = text;
    static const __typeof__(tiny) le = 1;
    Fixed lf = 1;
    Row row = {1, 2, 3};
    printf("%d %d %d %d %d %d %d\n", KIND(a), KIND(b), KIND(c), KIND(d), KIND(e), KIND(f), KIND(g));
    printf("%d %d %d %d %d %d %d\n", KIND(h), KIND(i), KIND(j), KIND(k), KIND(l), KIND(m), KIND(n));
    printf("%d %d %d %d %d %d\n", KIND(la), KIND(lb), KIND(lc), KIND(ld), KIND(le), KIND(lf));
    printf("%d %d %d\n", KIND(row.one), KIND(row.two), KIND(row.three));
    printf("%d\n", a + b + c + d + (int)e + (int)f + g + h + l + (int)m + n + (i == 0) + *j + (k == 0) +
           (int)la + (lb == 0) + lc + *ld + le + lf + row.one + row.two + (int)row.three);
    return 0;
}
