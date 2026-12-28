/* A pointer to an array whose elements are pointers to functions, and functions that return a pointer to an array. */
int printf(const char *, ...);
typedef int (*Call)(int);
typedef Call Pair[2];
static int next(int x) { return x + 1; }
static int twice(int x) { return x * 2; }
static Pair pair = {next, twice}, pairs[2] = {{next, twice}, {twice, next}};
static Pair *shared = &pair;
struct Holder { int pad; Pair *at; };
static Pair *get(int i) { return &pairs[i]; }
Pair *later(void);
static Pair **deep(void) { return &shared; }
static const Pair *fixed(void) { return (const Pair *)&pair; }
static int run(Pair *p, int x) { return (*p)[1](x); }
static int numbers[3] = {1, 2, 3}, *addresses[2];
static int (*plain(void))[3];
static int (*plain(void))[3] { return &numbers; }
static int *(*stars(void))[2] { addresses[1] = &numbers[2]; return &addresses; }
static double reals[3] = {1, 2, 3};
double (*real(int i, double d))[3] { reals[i] = d; return &reals; }
struct Item { int a, b; };
static struct Item items[2] = {{1, 2}, {3, 4}};
struct Item (*item(void))[2] { return &items; }
typedef int Row[3];
static Row rows[2] = {{1, 2, 3}, {4, 5, 6}};
Row (*table(void))[2] { return &rows; }
static Call (*direct(void))[2] { return &pair; }
static int *(*of_int(void))(void) { return 0; }
int main(void) {
  Pair *p = &pair, *all[2] = {&pair, &pairs[1]}, **to = &p; struct Holder h = {0, &pair};
  printf("%d %d %d %d\n", (*p)[0](5), (*shared)[1](5), (*h.at)[1](6), (**to)[1](7));
  printf("%d %d %d\n", (*all[1])[0](5), run(&pairs[1], 5), (*(Pair *)(void *)&pair)[1](4));
  printf("%d %d %d\n", (*get(1))[0](5), get(0)[1][1](5), (**deep())[1](5));
  p = get(0); p++; printf("%d %d %d\n", (*p)[0](5), (int)(p - pairs), (*fixed())[1](5));
  Pair *(*f)(int) = get; printf("%d %d\n", (*f(1))[1](5), (*later())[1](9));
  printf("%d %d\n", (int)sizeof(*get(0)), _Generic(get(0), Pair *: 1, default: 0));
  int (*(*q)[2])(int) = &pair; printf("%d\n", (*q)[1](8));
  int (*(*g)(void))[3] = plain; printf("%d %d %d\n", (*plain())[2], (*g())[1], *(*stars())[1]);
  printf("%d %d %d\n", (int)(*real(1, 7))[1], (*item())[1].b, (*table())[1][2]);
  printf("%d %d\n", (*direct())[1](5), of_int() == 0);
  return 0;
}
Pair *later(void) { return &pair; }
