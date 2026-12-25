/* An object known only from "extern double g;" has its type before its definition. */
#include <stdio.h>
typedef double D;
extern double g;
extern float narrow;
extern const double fixed;
extern double first, second;
extern D named;

static double get(void) { return g; }
static double get_narrow(void) { return narrow; }
static double sum(int n) { return g * n + narrow / 2 - fixed; }
static double get_named(void) { return named; }
static int truth(void) { return (g > 1 && g < 3) * 10 + !narrow + (narrow == 1.5f); }
static double pick(int i) { return i ? first : second; }
static void pass(void) { printf("%.2f %.2f\n", g, narrow); }
static double step(void) { return g++; }
static void store(int n) { g = n; narrow = n; first += n; }
static int size(void) { return (int)sizeof narrow * 10 + (int)sizeof(narrow + narrow); }

double g = 2.5;
float narrow = 1.5f;
const double fixed = 0.25;
double first = 1, second = -2;
D named = 6.5;

int main(void) {
    printf("%.2f %.2f %.2f %.2f %d\n", get(), get_narrow(), sum(3), get_named(), truth());
    printf("%.2f %.2f\n", pick(1), pick(0));
    pass();
    printf("%.2f ", step());
    printf("%.2f\n", g);
    store(4);
    printf("%.2f %.2f %.2f %d\n", get(), get_narrow(), first, size());
    return 0;
}
