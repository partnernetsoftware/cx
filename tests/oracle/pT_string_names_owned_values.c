/* A program without the headers has its own functions under library names.  Their addresses are those of the program. */
int printf(const char *, ...);

static int strchr(int a, int b) { return a * 10 + b; }
static int strcat(int a, int b) { return a - b; }
static int memchr(int a, int b, int c) { return a * 100 + b * 10 + c; }
static int isdigit(int a) { return a + 1; }

static int two(int (*f)(int, int), int a, int b) { return f(a, b); }
static int three(int (*f)(int, int, int), int a, int b, int c) { return f(a, b, c); }
static int one(int (*f)(int), int a) { return f(a); }

int main(void) {
    int (*p)(int, int) = strchr;
    int (*q)(int, int, int) = memchr;
    int (*r)(int) = isdigit;
    printf("%d %d %d\n", strchr(1, 2), p(3, 4), two(strchr, 5, 6));
    p = strcat;
    printf("%d %d %d\n", strcat(9, 2), p(9, 3), two(strcat, 9, 4));
    printf("%d %d %d\n", memchr(1, 2, 3), q(4, 5, 6), three(memchr, 7, 8, 9));
    printf("%d %d %d\n", isdigit(1), r(2), one(isdigit, 3));
    return 0;
}
