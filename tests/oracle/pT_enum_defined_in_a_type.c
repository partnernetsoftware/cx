/* An enumeration is defined wherever its type is named: a member, an object of a block, a cast, sizeof, a literal. */
int printf(const char *, ...);

struct shape {
    enum kind { DOT = 3, LINE } kind;
    int sides[DOT];
    enum { WIDE = DOT * 2 } row[WIDE];
    enum depth { BELOW = -4, ABOVE = 3 } depth : 4;
    union {
        int number;
        struct { enum op { ADD = 7, SUB } op; const struct shape *next; } link;
    } u;
};
static enum kind outer = LINE;
static struct { enum { RED = 1, BLUE } color; } paint[RED + 1] = { { BLUE }, { RED } };
typedef struct { enum { FIRST = LINE + 1 } at; } place;

static int links(const struct shape *s) {
    return s->kind == DOT ? s->u.number : s->u.link.op == SUB ? -links(s->u.link.next) : links(s->u.link.next);
}
static int counted(void) {
    static enum turn { ONE = 1, TWO, THREE } turn = ONE;
    static enum turn never;
    int now = (int)turn * 10 + (int)never;
    turn = turn == THREE ? ONE : turn == TWO ? THREE : TWO;
    return now;
}

int main(void) {
    struct shape dot = { DOT, { 0, 0, 0 }, { WIDE }, BELOW, { 11 } }, line = dot;
    line.kind = LINE;
    line.depth = ABOVE;
    line.u.link.op = SUB;
    line.u.link.next = &dot;
    place here = { FIRST };
    printf("%d %d %d %d\n", links(&line), dot.depth < 0, line.depth > 0, (int)dot.row[0]);
    printf("%d %d %d %d %d\n", (int)outer, (int)paint[0].color, (int)paint[1].color, (int)here.at,
           (int)(sizeof dot.sides / sizeof dot.sides[0]));

    enum sign { NONE, MINUS = -1 } sign = MINUS, *to = &sign, some[3] = { NONE, MINUS, NONE };
    const enum { FOUR = 4 } four = FOUR;
    enum { FIVE = 5 } volatile five;
    five = FIVE;
    struct { enum { SIX = 6 } six; } local;
    local.six = SIX;
    static const struct { const char *name; enum { YES = 30, NO } answer; } table[] = { { "yes", YES }, { "no", NO } };
    printf("%d %d %d %d %d %d\n", sign < 0, *to < 0, some[1] < 0, (int)four, (int)five, (int)local.six);
    printf("%s %d %s %d\n", table[0].name, (int)table[0].answer, table[1].name, (int)table[1].answer);
    int first = counted(), second = counted(), third = counted(), fourth = counted();
    printf("%d %d %d %d\n", first, second, third, fourth);

    double real = 6.5;
    int cast = (int)(enum { TEN = 10 })real + TEN;
    int bytes = sizeof(enum named { HUNDRED = 100 }) == sizeof(enum named), pointer = sizeof(enum { FAR = 9 } *) == sizeof(int *);
    int literal = *&(enum { EIGHT = 8 }){ EIGHT } == EIGHT;
    int length = 3;
    enum { SEVEN = 7 } many[length];
    many[length - 1] = SEVEN;
    printf("%d %d %d %d %d %d %d\n", cast, bytes, HUNDRED, pointer, FAR, literal, (int)many[2]);
    struct { enum { MOST = 2147483647, AGAIN = 0, NEXT } a; enum { LEAST = -2147483647 - 1, TOP = 2147483647, } b; } edge = { NEXT, TOP };
    printf("%d %d %d %d %d\n", MOST, AGAIN, (int)edge.a, LEAST, (int)edge.b);
    return EIGHT - 8;
}
