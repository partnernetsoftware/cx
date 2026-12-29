/* An array declared with __typeof__ of a row, *b, has the elements of the row, not rows. */
int printf(const char *, ...);
static int b[2][3];
static short c[2][3][4];

int main(void) {
    int local[2][3];
    int (*p)[3] = b;
    __typeof__(*b) m = {1, 2, 3};
    static __typeof__(*b) kept;
    __typeof__(*c) table;
    __typeof__(*p) through;
    __typeof__(*local) inner;
    int sum = 0;
    for (int i = 0; i < (int)(sizeof m / sizeof *m); i++) sum += m[i];
    printf("%d %d %d\n", sum, (int)sizeof m, (int)sizeof *m);
    printf("%d %d %d\n", (int)sizeof kept, (int)sizeof *kept, (int)sizeof kept[0]);
    printf("%d %d %d\n", (int)sizeof table, (int)sizeof *table, (int)sizeof **table);
    printf("%d %d\n", (int)sizeof *through, (int)sizeof *inner);
    return 0;
}
