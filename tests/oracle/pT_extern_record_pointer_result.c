/* `extern struct s *f(int);` at file scope returns a pointer to the record, not an int. */
int printf(const char *, ...);

struct s { int a; long long b; };
typedef struct s item;
union u { int a; char b[12]; };

extern struct s *first(int);
extern const item *second(int);
extern union u *third(int);
extern struct s **chain(int);

struct s rows[3] = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
struct s *chained[2];
union u units[2] = { { 7 }, { 8 } };

int main(void) {
    chained[1] = &rows[2];
    struct s *next = first(0) + 1;
    const struct s *last = second(1) + 1;
    int sizes = (int)sizeof *first(0) * 100 + (int)sizeof *third(0);
    printf("%d %d\n", next == rows + 1 ? next->a : -1, last == rows + 2 ? (int)last->b : -1);
    printf("%d %d %d\n", (first(0) + 2)->a, third(1)->a, (third(0) + 1)->a);
    printf("%d %d\n", (*chain(1))->a, sizes);
    return 0;
}

struct s *first(int n) { return rows + n; }
const item *second(int n) { return rows + n; }
union u *third(int n) { return units + n; }
struct s **chain(int n) { return chained + n; }
