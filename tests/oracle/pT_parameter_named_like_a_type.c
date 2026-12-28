// covers: C99-6.7.5.3
/* Nothing here declares these names except size_t, so each other one is that of a parameter and not the type of one.
 * No header is included: those of Windows and macOS declare some of them. */
typedef __SIZE_TYPE__ size_t;
int printf(const char *, ...);

static double add(double a, double b) { return a + b; }
static float mixed(float a, int b) { return a + b; }
static double call(double (*f)(double (intptr_t), double)) { return f(3, 4); }
static double both(double (*f)(const double (uint8_t), double (ptrdiff_t))) { return f(5, 6); }
static float narrow(float (*f)(float (int32_t), int (uintptr_t))) { return f(7, 8); }
typedef double (*F)(double (int64_t), double (uint32_t));
struct S { double (*f)(double (int16_t), double); };
double (*file)(double (uint64_t), double) = add;
static double size(size_t x) { return x + 1; }
static double typed(double (*g)(size_t), double b) { return (g == size ? g(3) : 0) + b; }
static double type(double (*f)(double (size_t), double)) { return f(size, 4); }

int main(void) {
    double (*local)(double (uint16_t), double (int8_t)) = add;
    F f = add;
    struct S s = {add};
    printf("%.0f\n", type(typed));
    printf("%.0f %.0f %.0f\n", call(add), both(add), (double)narrow(mixed));
    printf("%.0f %.0f %.0f %.0f\n", local(1, 2), f(2, 3), s.f(3, 4), file(4, 5));
    return 0;
}
