/* v0.5.151 regression test: casts to pointer-to-array typedefs (PA)v + k and
 * (R3 *)v + k on real R3/S4 row-array objects must equal &a[k] and read the
 * expected row elements, while ordinary pointer typedefs keep scalar stride. */
#include <stdio.h>

typedef int R3[3];
typedef R3 *PA;
typedef short S4[4];
typedef S4 *PS;
typedef int *PI;

int main(void) {
    R3 a[4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 3; j++) a[i][j] = i * 10 + j + 1;
    void *v = a;
    int eq_pa = ((void *)((PA)v + 2) == (void *)&a[2]) ? 1 : 0;
    int eq_r3 = ((void *)((R3 *)v + 2) == (void *)&a[2]) ? 1 : 0;
    int val_pa = (*((PA)v + 2))[1];
    int val_r3 = (*((R3 *)v + 2))[2];

    S4 sa[4];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) sa[i][j] = (short)(i * 10 + j + 1);
    void *sv = sa;
    int eq_ps = ((void *)((PS)sv + 3) == (void *)&sa[3]) ? 1 : 0;
    int eq_s4 = ((void *)((S4 *)sv + 3) == (void *)&sa[3]) ? 1 : 0;
    int val_ps = (int)(*((PS)sv + 3))[2];
    int val_s4 = (int)(*((S4 *)sv + 3))[3];

    int plain[4] = { 10, 20, 30, 40 };
    void *pv = plain;
    int eq_pi = (((PI)pv + 2) == &plain[2]) ? 1 : 0;
    int val_pi = *((PI)pv + 2);

    printf("%d %d %d %d %d %d %d %d %d %d\n",
           eq_pa, eq_r3, val_pa, val_r3,
           eq_ps, eq_s4, val_ps, val_s4,
           eq_pi, val_pi);
    return 0;
}
