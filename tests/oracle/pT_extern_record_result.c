/* `extern struct s f(int);` returns a record: sizeof and an argument see its type before the definition. */
int printf(const char *, ...);

struct s { int a; long long b; char c[5]; };
typedef struct s item;
typedef const struct s fixed;
union u { int a; char b[12]; };

extern struct s first(int);
extern item second(int);
extern fixed third(int);
extern union u fourth(int);

struct s rows[2] = { { 1, 2 }, { 3, 4 } };
union u units[2] = { { 7 }, { 8 } };

static int total(struct s x) { return x.a * 10 + (int)x.b; }
static int total_fixed(fixed x) { return x.a * 10 + (int)x.b; }

int main(void) {
    printf("%d %d\n", (int)sizeof first(0), (int)sizeof(second(1)));
    printf("%d %d\n", (int)sizeof third(0), (int)sizeof fourth(0));
    printf("%d %d %d\n", total(first(1)), total(second(0)), total_fixed(third(1)));
    printf("%d %d\n", first(1).a, fourth(1).a);
    return 0;
}

struct s first(int n) { return rows[n]; }
item second(int n) { return rows[n]; }
fixed third(int n) { return rows[n]; }
union u fourth(int n) { return units[n]; }
