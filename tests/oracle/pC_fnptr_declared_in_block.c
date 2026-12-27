/* A function declared only in a block and defined later, used as a value. v0.5.154 called it with unconverted
   arguments; x86_64 then refused it, because the called value had no type. */
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic ignored "-Wconstant-conversion"
#pragma clang diagnostic ignored "-Wliteral-conversion"
#pragma clang diagnostic ignored "-Wunused-value"
#endif

struct S { int x; double y; };
static volatile int one = 1, zero;

int main(void) {
    extern short whole(double, int);
    int no_extern(int);
    extern double real(double);
    extern struct S record(int);
    extern unsigned char narrow(unsigned char, _Bool, float);
    extern int variadic(int, ...);
    extern int nothing(void);
    printf("%d %d\n", (one ? whole : 0)(2.5, 3), (one ? whole : 0)(2, 3.5));
    printf("%d %g\n", (0, no_extern)(2), (zero ? 0 : real)(2));
    printf("%d\n", (0, record)(4).x);
    printf("%d %d %d\n", (&*narrow)(300, 256, 2), (0, variadic)(1, 2, 3), (*(one ? nothing : 0))());
    return 0;
}

short whole(double a, int b) { return (short)(a * 2 + b); }
int no_extern(int a) { return a * 2; }
double real(double a) { return a * 1.5; }
struct S record(int a) { struct S s = {a, 1}; return s; }
unsigned char narrow(unsigned char a, _Bool b, float c) { return a + b + (int)c; }
int variadic(int a, ...) { return a * 7; }
int nothing(void) { return 9; }
