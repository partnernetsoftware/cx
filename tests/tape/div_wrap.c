/* CX defines the signed minimum divided by -1 to wrap, even in an initializer. */
#include <limits.h>
#include <stdio.h>

#define DIV_CASES(X) \
    X(int, i32_wrap, INT_MIN, -1, INT_MIN, 0) \
    X(int, i32_min, INT_MIN, 3, -715827882, -2) \
    X(int, i32_neg, -37, -5, 7, -2) \
    X(int, i32_pos, 37, -5, -7, 2) \
    X(unsigned int, u32, UINT_MAX, 10u, 429496729u, 5u) \
    X(long long, i64_wrap, LLONG_MIN, -1LL, LLONG_MIN, 0LL) \
    X(long long, i64_min, LLONG_MIN, 3LL, -3074457345618258602LL, -2LL) \
    X(long long, i64_neg, -4294967333LL, -5LL, 858993466LL, -3LL) \
    X(long long, i64_pos, 4294967333LL, -5LL, -858993466LL, 3LL) \
    X(unsigned long long, u64, ULLONG_MAX, 10ULL, 1844674407370955161ULL, 5ULL)

#define FILE_CASE(T, name, a, b, q, r) \
    static T name##_file[] = {(a) / (b), (a) % (b)};
DIV_CASES(FILE_CASE)
#undef FILE_CASE

#define CHECK(test, name, form) do { \
    if (!(test)) { puts("div-wrap FAIL " #name " " form); return 1; } \
} while (0)

#define RUN_CASE(T, name, a, b, q, r) do { \
    volatile T numerator = (a), divisor = (b); \
    T x = numerator, y = numerator, z = numerator, w = numerator; \
    CHECK(name##_file[0] == (q) && name##_file[1] == (r), name, "initializer"); \
    CHECK((a) / (b) == (q) && (a) % (b) == (r), name, "literal"); \
    CHECK(numerator / (b) == (q) && numerator % (b) == (r), name, "literal divisor"); \
    CHECK((a) / divisor == (q) && (a) % divisor == (r), name, "literal dividend"); \
    CHECK(numerator / divisor == (q) && numerator % divisor == (r), name, "runtime"); \
    CHECK((x /= (b)) == (q) && x == (q), name, "literal /="); \
    CHECK((y %= (b)) == (r) && y == (r), name, "literal %="); \
    CHECK((z /= divisor) == (q) && z == (q), name, "runtime /="); \
    CHECK((w %= divisor) == (r) && w == (r), name, "runtime %="); \
} while (0);

int main(void) {
    DIV_CASES(RUN_CASE)
    puts("div-wrap PASS");
    return 0;
}
