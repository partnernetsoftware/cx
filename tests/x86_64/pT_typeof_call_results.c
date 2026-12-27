/* typeof and _Generic of a call take the whole type of the result, from an extern declaration and from one in a block. */
int printf(const char *, ...);

struct s { int a; long long b; };
typedef int Row[3];
typedef Row *RowPtr;
typedef int Unary(int);
typedef Unary *FnPtr;

extern struct s *record(int);
extern const struct s *fixed(int);
extern Row *row(int);
extern FnPtr *table(int);
extern float *single(int);
extern const char *text(int);

static int plus_two(int x) { return x + 2; }
struct s rows[3] = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
Row grid[3] = { { 1, 2, 3 }, { 4, 5, 6 }, { 7, 8, 9 } };
FnPtr entries[2];
float values[3] = { 1.5f, 2.5f, 3.5f };

int main(void) {
    const struct s *in_block(int);
    const int *words(int);
    RowPtr by_row(int);
    entries[1] = plus_two;
    __typeof__(record(0)) r = record(0), other = r + 2;
    __typeof__(fixed(0)) c = fixed(1);
    __typeof__(row(0)) g = row(0);
    __typeof__(by_row(0)) h = by_row(1);
    __typeof__(table(0)) t = table(0);
    __typeof__(single(0)) f = single(1);
    static __typeof__(record(0)) kept;
    kept = r + 1;
    printf("%d %d %d %d\n", r->a, other->a, c->a, kept->a);
    printf("%d %d %d %d\n", (*(g + 1))[2], (int)sizeof *g, (*(h + 1))[0], (int)sizeof *h);
    printf("%d %g %d\n", t[1](1), f[1], (int)sizeof *f);
    printf("%d %d\n", _Generic(fixed(0), const struct s *: 1, struct s *: 2), _Generic(c, const struct s *: 1, struct s *: 2));
    printf("%d %d\n", _Generic(in_block(0), const struct s *: 1, struct s *: 2), _Generic(words(0), const int *: 1, int *: 2));
    printf("%d %d %d\n", _Generic(text(0), const char *: 1, char *: 2), _Generic(row(0), int (*)[3]: 1, default: 2),
           _Generic(table(0), FnPtr *: 1, default: 2));
    return 0;
}

struct s *record(int n) { return rows + n; }
const struct s *fixed(int n) { return rows + n; }
const struct s *in_block(int n) { return rows + n; }
Row *row(int n) { return grid + n; }
RowPtr by_row(int n) { return grid + n; }
FnPtr *table(int n) { return entries + n; }
float *single(int n) { return values + n; }
const char *text(int n) { static const char letters[] = "text"; return letters + n; }
const int *words(int n) { return grid[n]; }
