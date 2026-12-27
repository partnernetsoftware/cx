/* The address of a structure, of one of its members or elements, and casts of it, as the value of an object that is
 * there before the program runs: at file scope, static in a block, in an array and in a structure. */
#include <stdio.h>
struct point { int x, y; };
struct shape { char tag; struct point at; struct point corner[3]; short grid[2][3]; union { int whole; short half[2]; }; struct { int bit : 3; int behind; } in; };
typedef struct point Point;
typedef Point *Handle;
struct point one = {3, 4}, row[3] = {{1, 2}, {3, 4}, {5, 6}}, zero[4];
struct shape s = {'s', {7, 8}, {{10, 11}, {12, 13}, {14, 15}}, {{1, 2, 3}, {4, 5, 6}}, {9}, {1, 77}}, shapes[2];
union both { int i; float f; } u = {21};
extern struct point later;

struct point *p = &one, *first = row, *middle = &row[1], *last = row + 2, *end = &row[3], *back = &row[2] - 1, *twice = &row[0] + 1 + 1;
static struct point *const fixed = &(one); const Point *read = &one; Handle handle = &row[1]; struct point *forward = &later;
struct point *none = 0, *null = (struct point *)0, **pp = &p, *blank = &zero[2], *whole = &one + 1;
int *member = &one.y, *deep = &s.at.y, *element = &s.corner[2].x, *arrow = &s.corner->y, *anonymous = &s.whole, *behind = &s.in.behind;
short *line = s.grid[1], *cell = &s.grid[1][2], *half = &s.half[1]; struct point *corner = s.corner + 1, *other = &shapes[1].corner[2];
union both *up = &u; float *uf = &u.f;
struct point *table[] = {&one, 0, row + 1, &s.at};
struct point *sparse[4] = {[2] = &row[2]};
int *members[2] = {&one.x, &row[1].y};
struct link { int value; struct link *next; } tail = {2, 0}, head = {1, &tail}; struct link *list = &head;
struct { struct point *to; int *y; } pair = {&row[1], &row[1].y};
char bytes[8] = {1, 2, 3, 4}; int *view = (int *)&one, *next = (int *)&one + 1; void *inside = (char *)&one + 4; unsigned char *raw = (unsigned char *)(void *)&row[1];
struct point *cast = (struct point *)bytes; int *empty = (int *)0; int matrix[2][3] = {{1, 2, 3}, {4, 5, 6}}; int (*rows)[3] = matrix + 1; int (*second)[3] = &matrix[1];
const char letters[] = "hello";
const char *text = ("hello"), *paren = &letters[2], *choice = 0 ? "abc" : letters + 1; int *less = &matrix[1][2] - 2;
struct point later = {30, 31};

int main(void) {
    static struct point here[2] = {{40, 41}, {42, 43}}; static struct point *local = &here[1]; static int *y = &here[1].y; static struct shape *outer = &shapes[1];
    printf("%d %d %d %d %d\n", p->x, first->y, middle->x, last->y, back->x);
    printf("%d %d %d %d\n", end == row + 3, twice == last, fixed == &one, read->y);
    printf("%d %d %d %d\n", handle->x, forward->y, none == 0, null == 0);
    printf("%d %d %d\n", (*pp)->y, blank == zero + 2, whole == &one + 1);
    printf("%d %d %d %d %d %d\n", *member, *deep, *element, *arrow, *anonymous, *behind);
    printf("%d %d %d %d %d\n", line[0], *cell, half == &s.half[1], corner->x, other == &shapes[1].corner[2]);
    printf("%d %d\n", up->i, (void *)uf == (void *)&u);
    printf("%d %d %d %d %d\n", table[0]->x, table[1] == 0, table[2]->x, table[3]->y, (int)(sizeof table / sizeof table[0]));
    printf("%d %d %d %d\n", sparse[1] == 0, sparse[2]->y, *members[0], *members[1]);
    printf("%d %d %d\n", list->next->value, pair.to->x, *pair.y);
    printf("%d %d %d %d\n", *view, *next, *(int *)inside, raw[0]);
    printf("%d %d %d %d\n", (void *)cast == (void *)bytes, empty == 0, rows[0][1], (*second)[2]);
    printf("%s %s %s %d\n", text, paren, choice, *less);
    printf("%d %d %d\n", local->x, *y, outer == shapes + 1);
    p->x = 50; p->y = *member + 1; printf("%d %d\n", one.x, one.y);
    return 0;
}
