// covers: C99-6.5.5
#include <stdio.h>
static void small(int a, int b) { printf("%d %d %d; ", a/b, a%b, (a/b)*b + a%b); }
static void wide(long a, long b) { printf("%ld %ld %ld; ", a/b, a%b, (a/b)*b + a%b); }
int main(void) {
    small(-17, 5); small(17, -5); small(-17, -5);
    wide(-1234567L, 23L); wide(1234567L, -23L); wide(-1234567L, -23L);
    printf("%s\n", "done");
    return 0;
}
