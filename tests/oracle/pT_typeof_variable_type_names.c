/* typeof of an operand with a variable extent in every place of a type name: the operand is evaluated once, except in
 * sizeof of a type that is no such array. */
int printf(const char *, ...);

static int calls;
static int bound(int n) { calls++; return n; }

int main(void) {
    int k = 3, i = 0, b[2][k];
    for (int x = 0; x < 2; x++)
        for (int y = 0; y < k; y++) b[x][y] = 10 * x + y;
    printf("%d", (int)(sizeof(__typeof__(b[i++])) / sizeof(int)));
    printf(" %d\n", i);
    printf("%d", (int)(sizeof(__typeof__(__typeof__(b[i--]))[2]) / sizeof(int)));
    printf(" %d\n", i);
    printf("%d", sizeof(__typeof__(b[i++]) *) == sizeof(int *) && sizeof(__typeof__(&b[i++])) == sizeof(int *));
    printf(" %d\n", i);
    int *flat = (int *)b, second = (*((__typeof__(b[i++]) *)flat + 1))[1];
    printf("%d %d\n", second, i);
    int same = (__typeof__(&b[i--]))flat == b;
    printf("%d %d\n", same, i++);
    typedef __typeof__(b[--i]) row;
    row u, v;
    u[2] = 5;
    v[2] = 6;
    printf("%d %d %d\n", (int)(sizeof(row) / sizeof(int)), u[2] * 10 + v[2], i);
    for (__typeof__(b[i++]) *p = b; p < b + 2; p++) printf("%d ", (*p)[2]);
    printf("%d\n", i);
    __typeof__(int[bound(4)]) named;
    named[3] = 8;
    printf("%d %d %d\n", (int)(sizeof named / sizeof(int)), named[3], calls);
    __typeof(b[0]) z;
    z[0] = 2;
    printf("%d %d\n", z[0], (int)(sizeof z / sizeof(int)));
    int (*none)(__typeof__(b[i++]) list) = 0;
    printf("%d %d\n", !none, i);
    printf("%d\n", (int)(sizeof(sizeof(__typeof__(b[i++]))) == sizeof(sizeof k)) + i);
    return 0;
}
