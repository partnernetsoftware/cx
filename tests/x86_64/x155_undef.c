/* A macro holds from its #define to its #undef: uses before keep its value, a variable of that name after is a variable. */
#include <stdio.h>
#define N 4
static int a[N];
static int before(void) { return N; }
#undef N
static int N = 98;
static int after(void) { return N; }
#define M 5
static int first(void) { return M; }
#undef M
#define M 6
static int second(void) { return M; }
#undef M
int M = 97;
int main(void) {
    int *p = &N;
    printf("%d %d %d %d\n", (int)(sizeof a / sizeof a[0]), before(), after(), *p);
    N = 50;
    printf("%d %d\n", N, *p);
    *p = 51;
    N++;
    printf("%d %d\n", N, *p);
    printf("%d %d %d\n", first(), second(), M);
    return 0;
}
