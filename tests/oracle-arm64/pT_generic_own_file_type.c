// covers: C11-6.5.1.1
/* A type of the program with the name FILE is that type. */
int printf(const char *, ...);
typedef int FILE;
static int f(FILE *d) { return *d; }
int main(void) {
    int (*p)(int *) = f;
    printf("%d\n", _Generic(p, int (*)(FILE *): 1, default: 0));
    return 0;
}
