// covers: C99-6.5.17 C99-6.8
#include <stdio.h>
static int pair(int a, int b) { return 10*a + b; }
static int compute(int *count) {
    int i, sum;
    for (i = 0, sum = 1; i < 3; ++*count, ++i) sum += i;
    return (sum *= 2, pair((sum += 1, sum), 3));
}
int main(void) {
    int count = 0;
    int answer = compute(&count);
    printf("%d %d\n", answer, count);
    return 0;
}
