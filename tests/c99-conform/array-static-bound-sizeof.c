// covers: C99-6.5.3.4 6.7.5.2 6.7.5.3
#include <stdio.h>
static int probe(int n, int a[static n]) {
    int bytes = (int)sizeof(short[2][n++]);
    int scalar = (int)sizeof(n--);
    int ptrs = (int)sizeof(int *[n]);
    return a[n - 2] + bytes + scalar + ptrs + n;
}
int main(void) {
    int a[4] = {2, 7, 13, 21};
    printf("%d\n", probe(3, a));
    return 0;
}
