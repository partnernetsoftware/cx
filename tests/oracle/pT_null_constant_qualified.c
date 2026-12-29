/* C99 6.3.2.3p3 and 6.5.4: the value of a cast has no qualifier of its own, so (void *const)0 is a null pointer constant
 * and the conditional has the type of the other arm. (const void *)0 is none. */
int printf(const char *, ...);
typedef void *plain;
typedef void *const fixed;
typedef void *volatile moving;
enum { ZERO };
struct pair { int a; short b; };
static int one = 1, zero;

/* every spelling as the second and as the third operand: reads, steps, sizes, stores */
#define TRY(p, null) \
    printf(" %d %d %d %d %d", (int)*(one ? (p) : null), (int)*(zero ? null : (p)), (int)(one ? (p) : null)[1], \
           (int)((char *)((zero ? null : (p)) + 1) - (char *)(p)), (int)sizeof *(one ? (p) : null)); \
    *(one ? (p) : null) = 90; \
    *((zero ? null : (p)) + 1) += 7; \
    *(zero ? null : (p)) -= 1; \
    printf(" %d %d\n", (int)(p)[0], (int)(p)[1]);
#define ALL(T, name) \
static void name(void) { \
    static T kept[3] = {1, 2, 3}; \
    T local[3] = {4, 5, 6}, *p = local; \
    printf(#name "\n"); \
    TRY(p, (void *const)0) TRY(p, (void *volatile)0) TRY(p, (void *restrict)0) TRY(p, (void *const volatile)0) \
    TRY(p, (fixed)0) TRY(p, (moving)0) TRY(p, (plain const)0) TRY(p, (const plain)0) \
    TRY(kept, ((void *const)0)) TRY(kept, (void *const)ZERO) TRY(kept, (void *const)(1 - 1)) TRY(kept, (void *const)0L) \
    TRY(kept, (fixed)'\0') TRY(kept, (void *)0) \
}
ALL(signed char, bytes)
ALL(short, shorts)
ALL(int, ints)
ALL(long long, longs)
ALL(float, floats)
ALL(double, doubles)

#define KIND(e, type) _Generic(e, type: 1, void *: 2, const void *: 3, default: 4)

int main(void) {
    struct pair pairs[2] = {{1, 2}, {3, 4}}, *r = pairs;
    int values[2] = {5, 6}, *p = values, *const k = values, *table[2] = {values, values + 1};
    const int *c = values;
    bytes(); shorts(); ints(); longs(); floats(); doubles();
    printf("%d %d\n", (one ? r : (void *const)0)->b, (zero ? (fixed)0 : r + 1)->a);
    printf("%d %d\n", *(one ? k : (void *const)0), **(zero ? (fixed)0 : table + 1));
    printf("%d%d%d%d%d\n", KIND(one ? p : (void *const)0, int *), KIND(one ? (fixed)0 : p, int *), KIND(one ? p : (moving)0, int *),
           KIND(one ? c : (void *const)0, const int *), KIND(one ? r : (plain const)0, struct pair *));
    printf("%d%d%d\n", KIND(one ? p : (const void *)0, int *), KIND(one ? p : (void *const)1, int *),
           KIND(one ? (const void *const)0 : p, int *)); /* no null pointer constants */
    return 0;
}
