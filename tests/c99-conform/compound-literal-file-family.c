// covers: C99-6.2.4 C99-6.5.2.5 C99-6.7.8
#include <stdio.h>

struct Table { int *a; int *b; int *n; };
static struct Table table = {(int[]){1, [3] = 7}, (int[2]){1, 2}, &(int){9}};

static int change(void) {
    table.a[0] += *table.n;
    return table.a[0];
}

int main(void) {
    int first = change();
    int second = change();
    printf("%d %d %d %d %d %d\n", first, second, table.a[1], table.a[3], table.b[0], table.a != table.b);
    return 0;
}
