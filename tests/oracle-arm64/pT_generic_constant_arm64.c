/* A _Generic in a constant expression looks at the type of its operand; it took every operand for an int. */
int printf(const char *, ...);
enum { LONG = _Generic(1L, int: 1, long: 2, default: 3), OTHER = _Generic(1u, int: 1, default: 3), PLAIN = _Generic(7, int: 4, default: 5) };
static int from_double = _Generic(1.0, int: 1, double: 2, default: 3);
static int from_char = _Generic((char)1, int: 1, char: 2, default: 3);
static char sized[_Generic(1LL, int: 1, long long: 4, default: 2)];
int main(void) {
    int n = 3;
    switch (n) {
    case _Generic(1.0f, int: 1, float: 3, default: 5): n = 10; break;
    default: n = 20;
    }
    printf("%d %d %d %d %d %d %d\n", LONG, OTHER, PLAIN, from_double, from_char, (int)sizeof sized, n);
    return 0;
}
