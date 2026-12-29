// covers: C99-6.5.6
/* The sum of a global pointer and an integer points to the same qualified type as the pointer. */
#include <stdio.h>
static float reals[4] = {1, 2, 3, 4};
static int whole[4] = {5, 6, 7, 8};
const float *cr = reals;
volatile float *vr = reals;
float *pr = reals;
const int *ci = whole;
volatile int *vi = whole;
int *pi = whole;
#define KIND(e, T) _Generic((e), const T *: 1, volatile T *: 2, T *: 3, default: 0)
int main(void) {
    int i = 1;
    printf("%d %d %d\n", KIND(cr + i, float), KIND(vr + 0, float), KIND(pr + i, float));
    printf("%d %d %d\n", KIND(ci + i, int), KIND(vi + 0, int), KIND(pi + i, int));
    printf("%d %d %g %d\n", KIND(&*cr, float), KIND(&*ci, int), (double)*(cr + i), *(ci + i));
    return 0;
}
