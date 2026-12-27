// covers: C99-6.7.2.1
/* Sizes, offsets and strides of records with a member that a typedef names before the scan has seen its members.
 * The writes stay inside the objects: only a wrong layout lets one member change another. */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Point { long long x, y; };
typedef struct { struct Point at; int id; } Node;
typedef struct Point Point;
typedef struct { char c; Point at[2]; int id; } Row;
typedef union Cell Cell;
union Cell { double d; char raw[20]; };
typedef struct { Cell cell; int id; } Board;

int main(void) {
    /* blocks with room to spare, so that a layout that is too small prints wrong values and does no other harm */
    Node *n = calloc(1, 256);
    Row *row = calloc(1, 256);
    Board *board = calloc(1, 256);
    if (!n || !row || !board) return 1;
    n[0].id = 9;
    memset(&n[0].at, 0, sizeof(Point));
    row->id = 8;
    memset(row->at, 0, sizeof(Point) * 2);
    board->id = 7;
    memset(&board->cell, 0, sizeof(Cell));
    printf("%d %d %d\n", n[0].id, row->id, board->id);
    printf("%d %d %d\n", (int)sizeof(Node), (int)sizeof(Row), (int)sizeof(Board));
    printf("%d %d %d\n", (int)offsetof(Node, id), (int)offsetof(Row, id), (int)offsetof(Board, id));
    printf("%d\n", (int)((char *)&n[1] - (char *)n));
    free(board);
    free(row);
    free(n);
    return 0;
}
