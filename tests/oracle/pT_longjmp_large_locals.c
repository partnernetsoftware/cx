/* A function with a large or a variable-size local that is left with longjmp gives its space back: a program may do
 * that any number of times. Tape kept it: "arena limit exceeded" after 160 rounds. */
#include <setjmp.h>
#include <stdio.h>
#include <string.h>
static jmp_buf outer, inner;
static long sum;
static void fixed(int k) { char big[100000]; memset(big, k & 63, sizeof big); sum += big[k]; longjmp(outer, 1); }
static void sized(int k) { char some[50000 + k]; memset(some, k & 63, sizeof some); sum += some[k]; longjmp(outer, 2); }
static void nested(int k) {
    volatile int turns = 0;
    char keep[9000];
    memset(keep, 5, sizeof keep);
    if (setjmp(inner)) turns++;
    if (turns < 4) { char big[70000]; memset(big, 1, sizeof big); sum += big[turns]; longjmp(inner, 1); }
    for (int i = 0; i < 9000; i++) sum += keep[i] != 5;
    longjmp(outer, 3 + (k & 0));
}
static int around(int n) {
    volatile int turns = 0;
    char mine[n];
    volatile int seen[4] = {0};
    memset(mine, 9, sizeof mine);
    switch (setjmp(outer)) {
    case 1: seen[1]++; break;
    case 2: seen[2]++; break;
    case 3: seen[3]++; break;
    }
    if (turns < 1500) {
        int k = turns++;
        if (k % 3 == 0) fixed(k);
        if (k % 3 == 1) sized(k);
        nested(k);
    }
    for (int i = 0; i < n; i++) sum += mine[i] != 9;
    return seen[1] * 1000 + seen[2] + seen[3];
}
int main(void) {
    int r = around(6000);
    printf("%d %ld\n", r, sum);
    return 0;
}
