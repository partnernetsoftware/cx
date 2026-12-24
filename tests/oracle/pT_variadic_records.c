/* Records of every slot size among the variable arguments: direct and pointer calls, named records before the
 * ellipsis, float and union members, va_copy, forwarding a va_list, and an argument the callee writes to. */
#include <stdarg.h>
#include <stdio.h>

typedef struct { signed char a; } R1;
typedef struct { short a; } R2;
typedef struct { char a[3]; } R3;
typedef struct { int a; } R4;
typedef struct { float a, b; } R8;
typedef union { double d; long long l; } U8;
typedef struct { R4 x; short y, z; } N8;
typedef struct { double a, b; } R16;
typedef struct { int a[10]; } R40;

static double sum(const char *kinds, va_list ap) {
    double s = 0;
    for (; *kinds; kinds++) switch (*kinds) {
        case '1': { R1 r = va_arg(ap, R1); s = s * 2 + r.a; break; }
        case '2': { R2 r = va_arg(ap, R2); s = s * 2 + r.a; break; }
        case '3': { R3 r = va_arg(ap, R3); s = s * 2 + r.a[0] + r.a[2]; break; }
        case '4': { R4 r = va_arg(ap, R4); s = s * 2 + r.a; break; }
        case '8': { R8 r = va_arg(ap, R8); s = s * 2 + r.a * r.b; r.a = 9; break; }
        case 'u': { U8 r = va_arg(ap, U8); s = s * 2 + r.d; break; }
        case 'n': { N8 r = va_arg(ap, N8); s = s * 2 + r.x.a + r.y * r.z; break; }
        case 'x': { R16 r = va_arg(ap, R16); s = s * 2 + r.a - r.b; break; }
        case 'y': { R40 r = va_arg(ap, R40); s = s * 2 + r.a[0] + r.a[9]; r.a[9] = 0; break; }
        case 'i': s = s * 2 + va_arg(ap, int); break;
        case 'd': s = s * 2 + va_arg(ap, double); break;
        case 'p': s = s * 2 + *va_arg(ap, int *); break;
    }
    return s;
}
static double twice(const char *kinds, ...) {
    va_list a, b;
    va_start(a, kinds);
    va_copy(b, a);
    double s = sum(kinds, a), t = sum(kinds, b);
    va_end(a); va_end(b);
    return s == t ? s : -1;
}
static double named(R4 r, const char *kinds, R8 q, R40 big, ...) {
    va_list ap;
    va_start(ap, big);
    r.a++; q.a++; big.a[9]++;
    double s = sum(kinds, ap) + r.a + q.a * q.b + big.a[9];
    va_end(ap);
    return s;
}
static R4 make(int v) { R4 r = {v}; return r; }
static R40 large(int v) { R40 r = {{v}}; r.a[9] = v * 2; return r; }

int main(void) {
    R1 a = {-1}; R2 b = {-300}; R3 c = {{1, 2, 3}}; R4 d = {70000}; R8 e = {1.5f, -2.5f}; U8 u = {.d = 6.25};
    N8 n = {{-7}, 3, -4}; R16 x = {8.5, 2}; R40 y = {{4}}; R4 v[2] = {{5}, {6}}, *pv = v; int i = 11;
    y.a[9] = 40;
    double (*p)(const char *, ...) = twice;
    double (*q)(R4, const char *, R8, R40, ...) = named;
    struct { int k; double (*f)(const char *, ...); } m = {1, twice}, *pm = &m;
    printf("%.4f %.4f\n", twice("1234", a, b, c, d), p("1234", a, b, c, d));
    printf("%.4f %.4f\n", twice("8unxy", e, u, n, x, y), p("8unxy", e, u, n, x, y));
    printf("%.4f %.4f\n", twice("i8d4py", 3, e, 2.5, d, &i, y), pm->f("i8d4py", 3, e, 2.5, d, &i, y));
    printf("%.4f %.4f\n", named(d, "4u1", e, y, d, u, a), q(d, "4u1", e, y, d, u, a));
    printf("%.4f %.4f\n", twice("44y4", make(3), v[1], large(5), *pv), p("44y4", make(3), v[1], large(5), *pv));
    printf("%.4f %.4f\n", p("4d", make((int)twice("4", make(9))), twice("u", u)), p("4", d.a > 5 ? d : v[0]));
    printf("%d %d %d %.1f\n", d.a, y.a[9], v[0].a, (double)e.a);
    return 0;
}
