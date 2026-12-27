/* C99 6.3.2.3p3: (void *) and one operand, an integer constant expression with the value 0. What follows the cast, or
 * a second cast to a pointer, makes a pointer of the type void *. */
int printf(const char *, ...);
enum { ZERO, TWO = 2 };
#define KIND(e, type) _Generic(e, type: 1, void *: 2, default: 3)
#define BOTH(p, q, type) KIND(one ? (p) : q, type), KIND(one ? q : (p), type)
#define CONSTANTS(p, type) BOTH(p, (void *)0, type), BOTH(p, ((void *)(ZERO)), type), BOTH(p, (void *)(TWO - 2), type), \
    BOTH(p, (void *)!TWO, type), BOTH(p, (void *)-0, type), BOTH(p, (void *)(long long)0, type), BOTH(p, (void *)(int)0.5, type), \
    BOTH(p, (void *)((unsigned long long)0x1p63 - (1ULL << 63)), type)
#define POINTERS(p, type) BOTH(p, (void *)(void *)0, type), \
    BOTH(p, ((void *)(void *)0), type), BOTH(p, (void *)(char *)0, type), BOTH(p, (void *)TWO, type)

struct pair { int a; long long b; };
static int one = 1, values[3] = {7, 8, 9};
static struct pair pairs[2] = {{1, 2}, {3, 4}};
static int twice(int x) { return 2 * x; }

int main(void) {
    int *p = values;
    static const unsigned char bytes[] = "ab", *text = bytes;
    struct pair *record = pairs;
    int *table[2] = {values, values + 1};
    int (*call)(int) = twice;
    printf("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d\n", CONSTANTS(p, int *));
    printf("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d\n", CONSTANTS(text, const unsigned char *));
    printf("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d\n", CONSTANTS(record, struct pair *));
    printf("%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d%d\n", CONSTANTS(table[1], int *));
    printf("%d%d%d%d%d%d%d%d\n", POINTERS(p, int *));
    printf("%d%d%d%d%d%d%d%d\n", POINTERS(record, struct pair *));
    printf("%d%d%d%d%d%d%d%d\n", POINTERS(table[1], int *));
    printf("%d %d\n", *(one ? p : (void *)!TWO), (one ? table[1] : (void *)(TWO - 2))[1]);
    printf("%d %lld %d\n", *(one ? text : (void *)-0), (one ? (void *)0 : record) == 0 ? record->b : 0,
           (one ? call : (void *)0)(21));
    return 0;
}
