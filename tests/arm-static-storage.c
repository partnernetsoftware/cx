#include <stdio.h>

struct Pair { int a; int b[2]; };
extern int data[3];
static int *alias = data;
static int last(void) { return data[2]; }
int data[3] = {2, 3, 5};
extern int data[3];
extern int inferred[];
extern int unused;
static int fetch(void) { return inferred[2]; }
int inferred[] = {1, 2, 3};
static int *buf(void) { static int slots[2] = {4, 5}; return slots; }

static char *rows[2];
static void setup(void) {
    static char ids[2][8] = {"alpha", "beta"};
    rows[0] = ids[0];
    rows[1] = ids[1];
}
static int counter(void) {
    static struct Pair p = {10, {20, 30}};
    static int calls[2] = {0, 1};
    p.b[0] += calls[1]++;
    return p.b[0];
}
int main(void) {
    setup();
    rows[0][0] = 'A';
    setup();
    int first = counter();
    int second = counter();
    if (first != 21 || second != 23 || alias != data || alias[1] != 3 || last() != 5)
        return 1;
    if (rows[0][0] != 'A' || rows[0][4] != 'a' || rows[1][0] != 'b' || rows[1][4] != 0)
        return 2;
    int *slots = buf();
    slots[1]++;
    if (sizeof(inferred) != 12 || fetch() != 3 || buf()[1] != 6)
        return 3;
    puts(rows[0]);
    puts(rows[1]);
    return 0;
}
