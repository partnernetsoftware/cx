int printf(const char *, ...);
struct Value { int n; };
int slots[];
int number = 6;

static char *invoke(char *fn(char *fn)) { return (*fn)("ready"); }
static char *echo(char *value) { return value; }
static int next(int x);

int main(void) {
    struct Value value(void);
    struct Value got = value();
    int next = 30, number = 40;
    {
        int next(int number);
        extern int number, slots[3];
        extern struct Value { int n; } alias __asm__("storage");
        slots[2] = next(number);
        alias.n = slots[2];
        printf("%d %d %s\n", got.n, alias.n, invoke(echo));
    }
    printf("%d %d\n", next, number);
    return 0;
}

static int next(int x) { return x + 1; }
struct Value value(void) { struct Value value = { 12 }; return value; }
struct Value storage;
int slots[3];
