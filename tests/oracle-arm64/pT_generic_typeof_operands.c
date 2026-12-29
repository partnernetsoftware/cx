// covers: C11-6.5.1.1
// typeof of a name, or of its address, has every qualifier of the declaration.
#include <stdio.h>

#define SAME(f, ...) _Generic(f, void (*)(__VA_ARGS__): 1, default: 0)

const int *volatile *deep;
char *text;
FILE *stream;

static __typeof__(text) give_text(void) { return "a"; }
static int takes(int *p) { return *p; }
struct inside { int x; };
int hidden(struct inside *p);

static void parameters(const int row[3], volatile int grid[2][3], int *const fixed) {
    void (*a)(__typeof__(row)) = 0;
    void (*b)(__typeof__(&row)) = 0;
    void (*c)(__typeof__((grid))) = 0;
    void (*d)(__typeof__(&fixed)) = 0;
    printf("%d %d\n", SAME(a, const int *), SAME(a, int *));
    printf("%d %d\n", SAME(b, const int **), SAME(b, int *const *));
    printf("%d %d\n", SAME(c, volatile int (*)[3]), SAME(c, int (*)[3]));
    printf("%d %d\n", SAME(d, int *const *), SAME(d, int **));
}

int main(void) {
    int q = 5;
    volatile int v = 1;
    int (*p)(__typeof__(&q)) = takes;
    void (*a)(__typeof__(&v)) = 0;
    void (*b)(__typeof__(deep)) = 0;
    void (*c)(__typeof__(&(deep))) = 0;
    void (*d)(__typeof__(stream)) = 0;
    void (*e)(__typeof__(text) *) = 0;
    printf("%d %d\n", _Generic(p, int (*)(int *): 1, default: 0), p(&q));
    printf("%d %s\n", _Generic(give_text, char *(*)(void): 1, default: 0), give_text());
    printf("%d %d\n", SAME(a, volatile int *), SAME(a, int *));
    printf("%d %d %d\n", SAME(b, const int *volatile *), SAME(b, const int **), SAME(b, int *volatile *));
    printf("%d %d\n", SAME(c, const int *volatile **), SAME(c, const int ***));
    printf("%d %d %d\n", SAME(d, FILE *), SAME(d, void *), SAME(d, long *));
    printf("%d %d\n", SAME(e, char **), SAME(e, char *));
    printf("%d %d\n", _Generic(hidden, long (*)(void *): 1, default: 0), _Generic(hidden, int *(*)(void *): 1, default: 0));
    parameters(&q, 0, &q);
    return 0;
}
