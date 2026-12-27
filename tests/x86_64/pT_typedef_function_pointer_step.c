/* A pointer to a pointer to function steps by one pointer when the function type has a typedef of its own. */
int printf(const char *, ...);

typedef int Fn(int);
typedef Fn *FnPtr;
typedef int (*Plain)(int);

FnPtr table[4];
FnPtr *entry;
FnPtr *middle = table + 1;
static Plain *plain;

FnPtr *at(int n) { return table + n; }
extern FnPtr *later(int);
extern Plain *later_plain(int);

static int twice(int x) { return 2 * x; }
static int thrice(int x) { return 3 * x; }
static int bytes(const void *a) { return (int)((const char *)a - (const char *)table); }

static int steps(FnPtr *(*from)(int)) { return bytes(from(0) + 1) + from(1)[0](5); }

int main(void) {
    int one = 1;
    FnPtr *walk = table;
    FnPtr local[2];
    table[1] = twice;
    table[2] = thrice;
    local[1] = thrice;
    entry = table;
    plain = table;
    printf("%d %d %d\n", bytes(at(0) + 1), bytes(later(1) + one), bytes(later_plain(0) + 2));
    printf("%d %d %d\n", bytes((one ? at(1) : 0) + 1), bytes(entry + 2), bytes(plain + 1));
    printf("%d %d %d\n", (int)sizeof *at(0), (int)sizeof *entry, (int)sizeof table);
    walk++;
    entry++;
    ++plain;
    printf("%d %d %d\n", (*walk)(4), (*entry)(5), (*plain)(6));
    printf("%d %d %d\n", at(0)[2](7), (*later(1))(8), local[1](9));
    printf("%d %d\n", steps(later), middle[1](2));
    printf("%d\n", (int)(later(3) - at(1)));
    return 0;
}

FnPtr *later(int n) { return table + n; }
Plain *later_plain(int n) { return table + n; }
