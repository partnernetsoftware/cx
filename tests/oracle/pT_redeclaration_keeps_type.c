/* A later declaration without a prototype, or with [], keeps what the earlier one said.
   covers: C99-6.2.7 C99-6.2.2 */
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic ignored "-Wdeprecated-non-prototype"
#pragma clang diagnostic ignored "-Wstrict-prototypes"
#endif

double half(double);
double half();
float mix(int, double, double);
float mix();
extern float mix();
double *step(double *, double);
double *step();

int table[7] = {1, 2, 3, 4, 5, 6, 7};
double wide[3] = {0.5, 1.5, 2.5};
static short small[4] = {9, 8, 7, 6};
struct pair { char a; int b; } pairs[5] = {{1, 2}, {3, 4}};

static int block_arrays(void) {
    extern int table[];
    extern double wide[];
    extern short small[];
    extern struct pair pairs[];
    int *first = table;
    int sum = first[6] + table[1] + (int)(wide[2] * 2) + small[3] + pairs[1].b;
    return (int)(sizeof table + sizeof wide + sizeof small + sizeof pairs) * 100 + sum;
}

int main(void) {
    double cells[4] = {1, 2, 3, 4}, near_two = 1.9;
    printf("%g %g\n", half(3), half('a'));
    printf("%g %g\n", (double)mix(near_two, 2, 3), (double)mix(2, 1.25, 1.5f));
    printf("%g\n", *step(cells, 2));
    printf("%d\n", block_arrays());
    return 0;
}

double half(double x) { return x / 2; }
float mix(int i, double f, double d) { return i * 100 + f * 10 + (float)d; }
double *step(double *p, double n) { return p + (int)n; }
