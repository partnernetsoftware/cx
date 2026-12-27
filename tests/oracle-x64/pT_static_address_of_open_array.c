/* The address of an array whose length is not known yet, or of a flexible one, before the program runs. */
#include <stdio.h>
struct pair { int x, y; };
struct tail { int n; int rest[]; };
extern int open[];
extern struct pair pairs[];
extern int rows[][3];
int *first = open;
struct pair *second = pairs;
int (*row)[3] = rows;
struct { int n; int *p; } held = {5, open};
struct tail t = {4};
int *rest = t.rest;
int open[2] = {17, 19};
struct pair pairs[2] = {{1, 2}, {3, 4}};
int rows[2][3] = {{1, 2, 3}, {4, 5, 6}};
int main(void) {
    static int *inside = open, *behind = t.rest;
    printf("%d %d %d\n", first[1], second[1].y, row[1][2]);
    printf("%d %d %d\n", held.p[0], inside[1], held.p == open);
    printf("%d %d\n", rest == (int *)(&t + 1), behind == rest);
    return 0;
}
