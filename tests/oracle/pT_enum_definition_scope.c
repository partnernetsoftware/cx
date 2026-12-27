/* The constants of an enumeration belong to the scope that its definition is in, whatever type or list it is part of. */
/* Parameter lists define enumerations on purpose here: clang says so under -Wvisibility. */
int printf(const char *, ...);

enum { A = 1 };
static int Z = 60;
static int W = 90;
struct holder { enum { B = A + 10 } b; };
int never_called(enum pick { A = 5, Z = 6 } p);
int also_never_called(enum { LATER = 3 } p);
static int LATER = 40;
static int (*unset)(enum { A = 12 } c);
static int (*open_list)(enum { A = 13 } c, ...);
typedef int (*listed_type)(enum { A = 14 } c);
struct table { int (*entry)(enum { A = 15 } c); int row[A + 1]; };
static int after_list(void) { return A * 100 + Z; }
static int listed(enum pick { A = 7, Z = 4 } p, int (*back)(enum { A = 2 } c)) {
    int row[A];
    return (int)(sizeof row / sizeof row[0]) + (p == Z ? 20 : 0) + (back ? 100 : 0);
}
static int over_object(enum { W = 8 } p) { return W * 10 + (p == W); }

int main(void) {
    int at = A;
    {
        enum { A = A + 1 } in = A;
        at = at * 10 + (int)in;
        {
            struct { enum { A = A + 3 } m; } deep;
            deep.m = A;
            at = at * 10 + (int)deep.m;
        }
        at = at * 10 + A;
    }
    printf("%d %d %d\n", at, A, B);
    printf("%d %d\n", after_list(), listed(4, 0));
    printf("%d %d %d\n", over_object(8), W, LATER);
    int (*local)(enum { A = 16 } c) = 0;
    listed_type also = 0;
    printf("%d %d %d\n", A, Z, !local + !also + !unset + !open_list);
    printf("%d\n", (int)(sizeof((struct table *)0)->row / sizeof(int)));
    int B = 3;
    {
        enum { B = 8 } hides = B;
        { int B = 4; printf("%d ", B); }
        printf("%d %d ", (int)hides, B);
    }
    printf("%d\n", B);
    enum tag { A2 = 1 } one = A2;
    { enum tag { A2 = -7 } two = A2; printf("%d ", two < 0); }
    enum tag again = A2;
    printf("%d\n", again == one);
    int sum = 0;
    for (int i = 0; i < 2; i++) { enum { STEP = 9 } step = STEP; sum += (int)step; }
    do { enum { STEP = 5 } step = STEP; sum += (int)step; } while (sum < 25);
    if (sum) { enum { STEP = 100 } step; step = STEP; sum += (int)step; }
    switch (sum) {
        enum { REACHED = 128 } mark;
        case REACHED: mark = REACHED; printf("%d %d\n", sum, (int)mark);
    }
    /* a statement is a scope as well: the same name and tag again, and again */
    enum again_tag { SAME = 1 } same = SAME;
    if (sizeof(enum again_tag { SAME = 2 }) && SAME == 2) sum = SAME;
    if (sizeof(enum again_tag { SAME = 3 }) && SAME == 3) sum = sum * 10 + SAME;
    while (sizeof(enum again_tag { SAME = 4 }) && sum < 100) sum = sum * 10 + SAME;
    do sum++; while (sizeof(enum again_tag { SAME = 5 }) && sum < 230 + SAME);
    switch (sizeof(enum again_tag { SAME = 4 })) { case SAME: sum = sum * 10 + SAME; }
    for (enum again_tag i = SAME; i < 3; i++) sum += (int)i;
    printf("%d %d %d\n", sum, SAME, same == SAME);
    return 0;
}
