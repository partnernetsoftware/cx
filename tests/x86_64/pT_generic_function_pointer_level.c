/* _Generic sees how many pointers are in front of a function: a pointer to a function pointer, and an array of them. */
int printf(const char *, ...);
typedef int Unary(int);
typedef Unary *FnPtr;
typedef int (*Direct)(int);

#define LEVEL(e) _Generic(e, FnPtr: 1, FnPtr *: 2, default: 0)

static int plus_one(int x) { return x + 1; }
static int table(FnPtr *f) { return LEVEL(f) * 10 + LEVEL(f[1]); }
static int direct(Direct *f) { return LEVEL(f) * 10 + LEVEL(*f); }
static int single(FnPtr f) { return LEVEL(f); }
static int function(Unary f) { return LEVEL(f); }
FnPtr shared[2], *cursor, one_shared;

int main(void) {
    FnPtr local[2], one = plus_one, *address = &one;
    static FnPtr kept[2], *kept_cursor;
    int (*plain)(int) = plus_one;
    local[0] = local[1] = plus_one;
    printf("%d %d %d %d\n", table(local), direct(local), single(plus_one), function(plus_one));
    printf("%d %d %d %d %d\n", LEVEL(local), LEVEL(local[0]), LEVEL(one), LEVEL(address), LEVEL(plain));
    printf("%d %d %d %d\n", LEVEL(kept), LEVEL(kept[0]), LEVEL(kept_cursor), LEVEL(*kept_cursor));
    printf("%d %d %d %d\n", LEVEL(shared), LEVEL(shared[0]), LEVEL(cursor), LEVEL(one_shared));
    return 0;
}
