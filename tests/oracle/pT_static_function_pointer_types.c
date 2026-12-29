/* A static object may start with a function of another type (GCC warns); the call here goes through the right type. */
static int one(int a) { return a + 1; }
static void *same(void *a) { return a; }
static double half(double a) { return a / 2; }
long (*first)(char *) = (long (*)(char *))one;
long long (*second)(void *) = same;
int (*third)(int, int) = &one;
int (*fourth)(int) = half;
int main(void) {
    static const struct { void *(*map)(int); int (*own)(int); } t = {one, one};
    int bad = ((int (*)(int))first)(1) != 2;
    bad |= ((void *(*)(void *))second)(&bad) != &bad;
    bad |= ((int (*)(int))third)(2) != 3;
    bad |= ((double (*)(double))fourth)(5) != 2.5;
    bad |= t.own(3) != 4 || ((int (*)(int))t.map)(4) != 5;
    return bad;
}
