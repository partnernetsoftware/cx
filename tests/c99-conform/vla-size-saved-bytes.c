// covers: C99-6.7.5.2 6.5.3.4
#include <stdio.h>
static void f(int n) {
    char a[n++];
    int b[n++];
    int count = n;
    n = 100;
    a[2] = 7;
    b[3] = 11;
    printf("%d %d %d %d %d %d\n", (int)sizeof a, (int)sizeof(b), (int)sizeof b[0], count, a[2], b[3]);
}
int main(void) { f(3); f(5); return 0; }
