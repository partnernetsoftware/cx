// covers: C99-6.5.2.2,C99-6.7.5.3
/* A pointer to a function whose result points to an array, and a pointer to such a pointer: the stars of the result, of
 * the function and of the object are told apart. */
int printf(const char *, ...);
typedef int row[3];
typedef int *cells[2];
typedef int (*callback)(int);
typedef callback handlers[2];
static row rows[2] = {{1, 2, 3}, {4, 5, 6}};
static int value = 70, other = 80;
static cells pointers = {&value, &other};
static int next(int x) { return x + 1; }
static int twice(int x) { return x * 2; }
static handlers table = {next, twice};
static row *get_row(int i) { return &rows[i]; }
static cells *get_cells(void) { return &pointers; }
static handlers *get_handlers(void) { return &table; }
static row *(*shared)(int) = get_row;
static row *(**shared_object)(int) = &shared;
struct holder {
    int pad;
    row *(*get)(int);
    row *(*all[2])(int);
    row *(**object)(int);
};
static int from(row *(*get)(int), row *(**object)(int)) { return (*get(0))[1] * 10 + (*(*object)(1))[2]; }
int main(void) {
    row *(*get)(int) = get_row, *(**object)(int) = &get;
    printf("%d %d %d %d\n", (*get(1))[0], (*(*get)(0))[2], (*(*object)(1))[1], (*(**object)(1))[2]);
    printf("%d %d\n", (*shared(0))[1], (*(*shared_object)(1))[1]);
    struct holder h = {0, get_row, {get_row, get_row}, object}, *p = &h;
    printf("%d %d %d %d\n", (*h.get(1))[2], (*(*p->get)(0))[0], (*p->all[1](1))[1], (*(*p->object)(0))[2]);
    printf("%d\n", from(get_row, &shared));
    cells *(*list)(void) = get_cells, *(**to_list)(void) = &list;
    printf("%d %d %d\n", *(*list())[1], *(*(*list)())[0], *(*(*to_list)())[1]);
    handlers *(*actions)(void) = get_handlers;
    handlers *got = actions();
    printf("%d %d\n", (*got)[1](5), (*(*got)[0])(5));
    row *seen = value ? get(1) : &rows[0];
    printf("%d %d\n", (*seen)[0], get == get_row);
    return 0;
}
