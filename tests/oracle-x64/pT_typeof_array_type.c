/* What __typeof__ names is an array, a pointer to one or a qualified type: in _Generic, as a parameter and in a cast. */
#pragma clang diagnostic ignored "-Wunreachable-code-generic-assoc"
int printf(const char *, ...);
typedef int row[3];
struct record { int *line[2]; };

static int a[3] = {1, 2, 3};
static int b[2][3];
static int *cells[2] = {a, a + 1};
static struct record r = {{a, a + 2}};
extern int open[];

static void associations(void) {
    printf("%d %d\n", _Generic(&a, __typeof__(open) *: 1, default: 0), _Generic(&open, __typeof__(a) *: 1, default: 0));
    printf("%d %d\n", _Generic(&a, const __typeof__(&a): 1, default: 0), _Generic((__typeof__(a) *)&a, int (*const)[3]: 1, default: 0));
}

static void parameters(void) {
    printf("%d %d %d\n", _Generic((void (*)(const __typeof__(row)))0, void (*)(int *): 1, void (*)(const int *): 2, default: 0),
           _Generic((void (*)(const __typeof__(a)))0, void (*)(int *): 1, void (*)(const int *): 2, default: 0),
           _Generic((void (*)(__typeof__(const row)))0, void (*)(int *): 1, void (*)(const int *): 2, default: 0));
    printf("%d %d %d\n", _Generic((void (*)(__typeof__(&a)))0, void (*)(int **): 1, void (*)(int (*)[3]): 2, default: 0),
           _Generic((void (*)(__typeof__(a) *))0, void (*)(int **): 1, void (*)(int (*)[3]): 2, default: 0),
           _Generic((void (*)(__typeof__(int (*)[3])))0, void (*)(int **): 1, void (*)(int (*)[3]): 2, default: 0));
}

static void signatures(void) {
    void (*plain)(int *) = 0;
    void (*constant)(const __typeof__(row)) = 0;
    printf("%d %d\n", _Generic(plain, void (*)(int *): 1, void (*)(const int *): 2, default: 0),
           _Generic(constant, void (*)(int *): 1, void (*)(const int *): 2, default: 0));
}

static void casts(void) {
    void *p = cells;
    int *z = a;
    printf("%d %d\n", (int)((char *)((__typeof__(z) *)p + 1) - (char *)p), **((__typeof__(*cells) *)p + 1));
    printf("%d %d\n", (int)sizeof(*(__typeof__(*r.line) *)p), (int)sizeof(*(__typeof__((b)[0][0]) *)p));
    printf("%d %d\n", **((__typeof__(r.line[0]) *)&r + 1), z[0]);
}

int main(void) {
    associations();
    parameters();
    signatures();
    casts();
    return 0;
}

int open[3];
