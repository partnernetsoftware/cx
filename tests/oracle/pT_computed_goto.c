/* GNU C: the address of a label is a value, and "goto *" goes on at the label. The label is in the same function. */
#include <stdio.h>

static int run(const unsigned char *code) {
    static void *const table[3] = { [2] = &&end, [0] = &&add, [1] = &&less };
    int value = 0;
    goto *table[*code++];
add:
    value += 5;
    goto *table[*code++];
less:
    value--;
    goto *table[*code++];
end:
    return value;
}

static int factorial(int n) {
    void *next = n > 1 ? &&more : &&stop;
    goto *next;
more:
    return n * factorial(n - 1);
stop:
    return 1;
}

static __inline__ int walk(int turns) {
    void *steps[3] = {&&first, &&second, &&last}, **at = steps;
    int trace = 0;
    goto **at++;
first:
    trace = 10 * trace + 1;
    goto **at++;
second:
    trace = 10 * trace + 2;
    if (--turns) at = steps;
    goto *(turns ? *at++ : at[0]);
last:
    return trace;
}

static int behind(int pick) {
    void *where = 0;
    if (pick) where = &&far;
    if (!where) return -1;
    goto *where;
    return -2;
    {
        int inside = 7;
    far:
        inside = 9;
        return inside;
    }
}

int main(void) {
    static const unsigned char code[] = {0, 1, 0, 1, 1, 2};
    void *a = &&here, *b = &&there;
    printf("%d %d %d %d %d\n", run(code), factorial(6), walk(3), behind(0), behind(1));
    printf("%d %d\n", a == &&here, a && b);
here:
there:
    return 0;
}
