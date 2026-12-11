// covers: C99-6.5.3.4 6.7.5.2
#include <stdio.h>
static void probe(int n) {
    int before = n;
    int bytes = (int)sizeof(int[n++]);
    int bits = (int)sizeof(n++);
    printf("%d %d %d\n", bytes == before * (int)sizeof(int), bits == (int)sizeof(int), n - before);
}
int main(void) {
    probe(3);
    probe(5);
    return 0;
}
