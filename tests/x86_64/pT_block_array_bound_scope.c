/* C99 6.2.7p4: a bound that a block declaration gives to a file-scope array holds in that block only, and an inner
 * `extern T a[];` takes the bound of the visible declaration. */
int printf(const char *, ...);

typedef int Row[4];
typedef double Pair[2];

int whole[3] = { 1, 2, 3 };
Row rows[2] = { { 1, 2, 3, 4 }, { 5, 6, 7, 8 } };
extern int later[];
extern Pair pairs[];

static int show(int bytes, int value) {
    return bytes * 100 + value;
}

static void complete_first(void) {
    extern int whole[];
    extern Row rows[];
    printf("%d %d %d\n", (int)sizeof whole, (int)sizeof(whole), show(sizeof whole, whole[2]));
    printf("%d %d %d\n", (int)sizeof rows, (int)sizeof rows[0], show(sizeof rows, rows[1][3]));
}

static void blocks(int n) {
    {
        extern int later[3];
        extern Pair pairs[3];
        int bytes = sizeof later, elements = sizeof pairs / sizeof *pairs;
        printf("%d %d %d\n", bytes, elements, show(sizeof later, later[n]));
        {
            extern int later[];
            extern Pair pairs[];
            printf("%d %d\n", show(sizeof later, later[1]), show(sizeof pairs, (int)pairs[1][n - 2]));
        }
    }
    {
        extern Pair pairs[3];
        extern int later[3];
        printf("%d %d\n", show(sizeof pairs, (int)pairs[n][1]), show(sizeof later, later[0]));
    }
    printf("%d %d %d\n", later[n], (int)sizeof later[0], (int)sizeof pairs[0] + (int)pairs[n][1]);
}

int later[3] = { 7, 8, 9 };
Pair pairs[3] = { { 1 }, { 3 }, { 5, 6 } };

int main(void) {
    extern int later[];
    extern Pair pairs[];
    complete_first();
    blocks(2);
    printf("%d %d\n", show(sizeof later, later[2]), show(sizeof pairs, (int)pairs[2][0]));
    return 0;
}
