// covers: C99-6.7.5.3
/* size_t behind its header is a type, so a parameter list that holds it alone is that of a function. */
#include <stddef.h>
int printf(const char *, ...);

static double size(size_t x) { return x + 1; }
static double typed(double (*g)(size_t), double b) { return (g == size ? g(3) : 0) + b; }
static double type(double (*f)(double (size_t), double)) { return f(size, 4); }

int main(void) {
    printf("%.0f\n", type(typed));
    return 0;
}
