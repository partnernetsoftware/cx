/* An operand of typeof whose type has a variable extent is evaluated, once, and the objects declared have that extent. */
int printf(const char *, ...);

static int calls;
static int bound(int n) { calls++; return n; }

static int of_parameters(int k, int b[][k]) {
    int i = 0;
    __typeof__(b[i++]) row;
    __typeof__(*b) *p = b;
    row[k - 1] = 3;
    p++;
    return i * 100 + (int)((char *)p - (char *)b) / (int)sizeof row * 10 + row[k - 1] + (int)(sizeof row / sizeof(int)) * 1000;
}

int main(void) {
    int k = 3, i = 0, b[2][bound(k)], a[k];
    for (int x = 0; x < 2; x++)
        for (int y = 0; y < k; y++) b[x][y] = 10 * x + y;
    a[2] = 4;
    __typeof__(b[i++]) z;
    z[2] = 7;
    printf("%d %d %d %d\n", (int)(sizeof z / sizeof(int)), i, z[2], b[0][2]);
    k = 50;
    __typeof__(b[i--]) *p = b;
    p++;
    printf("%d %d %d\n", (int)(sizeof *p / sizeof(int)), i, (*p)[1]);
    __typeof__(&b[++i]) q = b;
    printf("%d %d %d\n", (int)(sizeof *q / sizeof(int)), i, (*q)[1]);
    __typeof__(a) same, *over = b;
    same[2] = 5;
    over++;
    printf("%d %d %d %d\n", (int)(sizeof same / sizeof(int)), same[2] + a[2], (int)(sizeof *over / sizeof(int)), (*over)[2]);
    __typeof__((b)) table;
    table[1][2] = 9;
    table[0][0] = 1;
    printf("%d %d %d\n", (int)(sizeof table / sizeof(int)), (int)(sizeof table[0] / sizeof(int)), table[1][2] + b[1][2]);
    __typeof__(a[i++]) plain = 6;
    __typeof__(i++) other = 1;
    printf("%d %d\n", plain + other, i);
    __typeof__(*q++) const *fixed = b + 1;
    printf("%d %d\n", (int)((char *)q - (char *)b) / (int)sizeof *q, (*fixed)[0]);
    int sum = 0;
    for (int j = 0; j < 100; j++) {
        __typeof__(b[i++ % 2]) inner;
        for (int m = 0; m < 3; m++) inner[m] = j + m;
        {
            __typeof__(inner) copy;
            copy[0] = inner[2];
            sum += copy[0];
            if (j == 50) continue;
        }
        sum++;
    }
    printf("%d %d %d\n", sum, i, z[2]);
    int m[2][4] = {{1}};
    printf("%d %d\n", of_parameters(4, m), calls);
    return 0;
}
