/* GNU C: __typeof__ (expression) stands wherever a type name does: at file scope, behind const, in sizeof
 * and in a cast, for a member, a parameter, a result and a typedef. */
#include <stdio.h>

unsigned char byte = 200;
short half = -300;
unsigned word = 3000000000u;
long long wide = -5000000000LL;
_Bool flag;
const char *text = "abc";

static __typeof__(1.0f) zeroed;
static __typeof__(1.0f) single = 0.1f;
static __typeof__(1.0) twice = 0.1;
static __typeof__(byte) small = 255, small_row[3] = {1, 2, 254};
static __typeof__(half) negative = -7, *half_at = &half;
static const __typeof__(word) big = 4000000000u;
static __typeof__(wide) far[2] = {-6000000000LL, 6000000000LL};
static __typeof__(flag) truth = 1;
static __typeof__(text) names[2] = {"de", "fgh"};
static __typeof__(&word) word_at = &word;
static __typeof__(word * 2 - 1) product = 4294967295u;

typedef __typeof__(1.0f) Single;
typedef __typeof__(wide) *WideAt;
typedef struct { char lead; __typeof__(half) h; __typeof__(1.0f) f; const __typeof__(byte) b; __typeof__(text) t; } Row;

static struct { int low : 3; unsigned high : 5; } packed_bits = {-2, 17};
static __typeof__(-packed_bits.low) minus_low = -100000;
static __typeof__(packed_bits.high + 1u) next_high = 4000000000u;

static void nothing(void) {}
static __typeof__(nothing()) *anything = &byte;
static __typeof__(nothing()) set_short(__typeof__(nothing()) *at, int value) { *(short *)at = (short)value; }

static __typeof__(1.0f) halve(__typeof__(1.0f) value, const __typeof__(half) *more) {
    return value / 2 + (float)*more;
}
static __typeof__(byte) narrow(int value) { return (__typeof__(byte))value; }

int main(void) {
    const __typeof__(byte) fixed = 250;
    const __typeof__(wide) low = -7000000000LL;
    volatile __typeof__(half) moving = -9;
    static const __typeof__(1.0f) kept = 1.1f;
    __typeof__(word) count = 0;
    const __typeof__(text) second = names[1];
    Row row = {'x', -1, 2.5f, 7, "row"};
    Single alias = 0.3f;
    WideAt at = far + 1;
    double exact = 0.1;
    int minus = -1;
    zeroed += 0.5f;
    small++;
    truth = 5;
    twice += 1;
    moving--;
    count -= 1;
    for (const __typeof__(minus) once = 3; count > 4294967294u; count = 0) printf("%d\n", once);
    printf("%d %d %d %d %d\n", (int)sizeof(__typeof__(1.0f)), (int)sizeof(__typeof__(half)),
           (int)sizeof(__typeof__(byte)[5]), (int)sizeof(const __typeof__(wide)), (int)sizeof(__typeof__(flag)));
    printf("%d %d %d\n", (int)(sizeof(__typeof__(&half)) == sizeof(void *)), (int)sizeof zeroed, (int)sizeof halve(1, &half));
    printf("%.9g %.9g %.17g %.9g\n", (double)zeroed, (double)single, twice, (double)alias);
    printf("%d %d %d %d %d\n", small, small_row[2], negative, *half_at, (int)truth);
    printf("%u %lld %lld %u %u\n", big, far[0], *at, *word_at, product);
    printf("%s %s %c\n", names[0], second, names[1][2]);
    printf("%d %lld %d %.9g\n", fixed, low, moving, (double)kept);
    printf("%d %.9g %d %s\n", row.h, (double)row.f, row.b, row.t);
    printf("%.9g %d\n", (double)halve(5, &negative), narrow(300));
    printf("%.17g %d %d\n", (double)(__typeof__(1.0f))exact, (__typeof__(word))minus > 0u, (__typeof__(minus))-2.75);
    set_short(&half, 1234);
    printf("%d %d %d %u\n", half, *(unsigned char *)anything, minus_low, next_high);
    return 0;
}
