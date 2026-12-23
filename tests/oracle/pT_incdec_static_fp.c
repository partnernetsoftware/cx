/* ++ / -- of a double or float declared static inside a function adds or subtracts 1.0, not one step of
 * its bit pattern; and ++ / -- of a float object has type float. */
#include <stdio.h>

static double file_double = 0.5;
static float file_float = 0.5f;
struct member { float f; };

static double same(double d) { return d; }

static double calls(void) {
    static double n;
    ++n;
    return n;
}

int main(void) {
    static double s = 0.5;
    static float f = 0.5f;
    double y;
    int turns = 0;
    ++s;
    y = --s;
    printf("%g %g ", s, y);
    y = (++s) * 2;
    printf("%g ", y);
    printf("%g ", same(--s));
    if (++s > 1) printf("over ");
    y = 1 + --s;
    printf("%g %g\n", y, s);
    s++;
    y = s--;
    printf("%g %g ", s, y);
    y = (s++) * 2;
    printf("%g %g\n", s, y);
    for (s = 0; s < 3; ++s)
        if (++turns > 9) break;
    calls();
    calls();
    printf("%d %g\n", turns, calls());
    ++f;
    y = (--f) * 2;
    printf("%g %g ", f, y);
    f++;
    y = f--;
    printf("%g %g\n", f, y);
    ++file_double;
    y = file_double--;
    printf("%g %g ", file_double, y);
    ++file_float;
    y = file_float--;
    printf("%g %g\n", file_float, y);

    float a[2] = {1, 1}, *p = a;
    struct member m = {1};
    printf("%d %d %d %d ", (int)sizeof(++f), (int)sizeof(f--), (int)sizeof(++file_float), (int)sizeof(++a[1]));
    printf("%d %d %d %d %d\n", (int)sizeof(a[1]++), (int)sizeof(++*p), (int)sizeof((*p)--), (int)sizeof(++m.f), (int)sizeof(++s));
    return 0;
}
