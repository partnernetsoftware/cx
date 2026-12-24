/* GNU "{}" gives a file scope array without a bound no elements: sizeof is 0, and its neighbours keep their values. */
#include <stdio.h>
int before = 11;
int ints[] = {};
int middle = 22;
static char bytes[] = {};
static long long wides[] = {};
double reals[] = {};
const short shorts[] = {};
int *pointers[] = {};
int rows[][3] = {};
int cube[][2][2] = {};
int bounded[3] = {};
int one = 1, second[] = {}, two = 2;
int after = 33;
static char extent[sizeof ints + sizeof(second) + 5];
enum { LEN = sizeof(rows) + 3 };
static int count(void) { return (int)(sizeof ints / sizeof ints[0]); }
int main(void) {
    int n = 0;
    printf("%d %d %d %d\n", (int)sizeof ints, (int)sizeof(ints), (int)sizeof bytes, (int)sizeof wides);
    printf("%d %d %d %d\n", (int)sizeof reals, (int)sizeof shorts, (int)sizeof pointers, (int)sizeof rows);
    printf("%d %d %d %d\n", (int)sizeof cube, (int)sizeof bounded, (int)sizeof second, count());
    for (int i = 0; i < (int)(sizeof wides / sizeof *wides); i++) n++;
    for (int *p = ints; p < ints + sizeof ints / sizeof *ints; p++) n++;
    printf("%d %d %d\n", (int)sizeof extent, LEN, (int)(sizeof(*ints) + sizeof ints[0]));
    printf("%d %d\n", n, bounded[0] + bounded[2]);
    printf("%d %d %d %d %d\n", before, middle, one, two, after);
    before = 5; middle = 6; after = 7; one = 8; two = 9;
    printf("%d %d %d %d %d\n", before, middle, one, two, after);
    return 0;
}
