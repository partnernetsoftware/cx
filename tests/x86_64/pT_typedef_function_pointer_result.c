/* `typedef int F(int); typedef F *FP;`: a step of an FP * is one pointer, not one byte. */
int printf(const char *, ...);

typedef int F(int);
typedef F *FP;
int (*t[4])(int);
FP *f(int n) { return t + n; }
FP *g;
static int at(const void *a) { return (int)((const char *)a - (const char *)t); }

int main(void) {
    int i = 1;
    FP *p = f(1) + 1;
    g = t;
    printf("%d %d %d\n", at(f(0) + 1), at(f(0) + i), at(p));
    printf("%d %d %d\n", at((i, f(0)) + 1), at(g + 1), at(f(2) - 1));
    printf("%d %d %d\n", (int)sizeof(FP), (int)sizeof(FP *), at(i ? f(0) + 1 : 0));
    return 0;
}
