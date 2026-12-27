/* C99 6.9.2p2, 6.7p7: an array declared without a size has an unknown extent, not one element. Every subscript is
 * valid that lies in the array a later declaration completes; a row of it keeps its own extent. */
#include <stdio.h>

struct pair { int a; long b; };
typedef struct { char name[4]; short v; } item;

int ints[], other = 1, after_other[];
static char text[8];
unsigned char bytes[];
double reals[];
const char *names[];
struct pair pairs[];
item items[];
item *links[];
int rows[][3];
short cube[][2][4];
extern int declared[], declared_rows[][3];
extern short declared_cube[][2][4], whole[2][3];

static int constant(void) { return ints[4] + bytes[5] + (int)reals[2] + (int)pairs[3].b + items[1].v; }
static int constant_rows(void) { return rows[3][2] + cube[2][1][3] + declared[6] + declared_rows[2][1]; }
static int variable(int i) { return ints[i] + bytes[i] + (int)reals[i] + (int)pairs[i].b + items[i].v + names[i][0]; }
static int variable_rows(int i, int j) { return rows[i][j] + cube[i][1][j] + declared[i] + declared_rows[i][j]; }
static void store(int i, int v) {
    ints[i] = v; ints[4] += v; ints[3]++; --ints[i];
    bytes[i] ^= 5; reals[i] = v / 2.0; names[i] = "stored"; pairs[i].b = v; pairs[3].a = v;
    items[i].name[2] = 'x'; items[1].v = (short)v; links[i] = &items[1]; links[2]->v++;
    rows[i][2] = v; rows[3][i] -= v; cube[i][1][3] = 9; after_other[i] = v; declared[5] = v; declared[i] = v;
    declared_rows[i][1] += v; declared_cube[i][1][3] = 8; whole[1][i] = 6;
}
static long distance(int i) { return (&ints[4] - &ints[i]) + (&pairs[3] - pairs) + (&rows[3] - &rows[i]) * 3 + (&rows[i][3] - &rows[i][0]) + (&declared[7] - declared); }
/* a later declaration completes the array before its definition */
extern int *completed_links[], completed_rows[][3];
extern int *completed_links[4], completed_rows[2][3];
extern double completed[];
extern double completed[3];
static int completed_sizes(void) { return (int)(sizeof completed_links * 10000 + sizeof completed * 100 + sizeof completed_rows); }
static double completed_last(int i) { return completed[i] + completed_rows[1][i]; }
static int sizes(void) { return (int)(sizeof ints[0] + sizeof bytes[7] * 10 + sizeof rows[5] * 100 + sizeof cube[1][1] * 10000); }

int *completed_links[4], completed_rows[2][3] = {{1, 2, 3}, {4, 5, 6}};
double completed[3] = {0.5, 1.5, 2.5};
int ints[5] = {1, 2, 3, 4, 5}, after_other[3];
unsigned char bytes[] = {1, 2, 3, 4, 5, 6};
double reals[3] = {1.5, 2.5, 3.5};
const char *names[3] = {"a", "b", "c"};
struct pair pairs[4] = {{1, 2}, {3, 4}, {5, 6}, {7, 8}};
item items[3] = {{"ab", 1}, {"cd", 2}, {"ef", 3}};
item *links[3];
int rows[4][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}, {10, 11, 12}};
short cube[3][2][4] = {{{1}}, {{2}, {3, 4}}, {{5}, {6, 7, 8, 9}}};
int declared[7] = {1, 2, 3, 4, 5, 6, 7};
short declared_cube[3][2][4] = {{{1}}}, whole[2][3];
int declared_rows[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};

int main(void) {
    printf("%d %d %d %d\n", constant(), constant_rows(), variable(2), variable_rows(2, 1));
    links[2] = &items[2];
    store(2, 40);
    printf("%d %d %d %d\n", constant(), constant_rows(), variable(2), variable_rows(2, 1));
    printf("%d %d %d %s %d %d %s\n", ints[2], ints[3], ints[4], names[2], items[1].v, after_other[2], items[2].name);
    printf("%ld %d %d\n", distance(1), sizes(), (int)(sizeof ints + sizeof bytes + sizeof pairs + sizeof rows));
    printf("%d %d %d\n", declared_rows[2][1], declared_cube[2][1][3], whole[1][2]);
    text[3] = 'z';
    printf("%d %d\n", text[3], other);
    printf("%d %.1f\n", completed_sizes(), completed_last(2));
    return 0;
}
