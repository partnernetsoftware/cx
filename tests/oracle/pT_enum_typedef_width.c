/* An enum typedef is the four-byte type `enum tag` is: objects, arrays,
 * members, pointer steps and casts agree with int storage. */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { RED, GREEN, BLUE, LAST = 9 } Color;
typedef Color *ColorP;
typedef enum Level { LOW = -3, MID, HIGH = 5 } Level;
enum Plain { P0, P1, P2 };
typedef enum Plain Plain;
typedef enum Plain *PlainP;
typedef enum { K0, K1, K2 } Row[3];
typedef Color (*Step)(Color);
struct Item { char tag; Color color; int next; Color list[3]; ColorP link; };

static Color colors[4] = { RED, GREEN, BLUE, LAST };
static Color blank[3];
static Level levels[3] = { LOW, HIGH, MID };
static Color grid[2][3] = { { RED, GREEN, BLUE }, { LAST, BLUE, GREEN } };
static struct Item item = { 'i', GREEN, 7, { BLUE, RED, LAST }, 0 };

static Color after(Color c) { return (Color)(c + 1); }
static Step step = after;
static ColorP at(int i) { return colors + i; }
static int digits(const Color *p, int n) { int s = 0; while (n--) s = s * 10 + *p++; return s; }
static int array_digits(Color p[]) { return p[1] * 100 + p[2] * 10 + p[3]; }
static void put(Color *p, Color c) { *p = c; }
static int span(void *from, void *to) { return (int)((char *)to - (char *)from); }

int main(void) {
    Color local[4] = { RED, GREEN, BLUE, LAST }, one = GREEN, *p = local;
    int raw[4] = { 4, 3, 2, 1 }, i;
    void *v = colors;
    ColorP heap = calloc(4, sizeof *heap);

    printf("sizes %d %d %d %d %d %d\n", (int)sizeof(Color), (int)sizeof one, (int)sizeof colors,
           (int)sizeof(Row), (int)sizeof(Plain), (int)sizeof(struct Item));
    printf("members %d %d %d %d\n", (int)offsetof(struct Item, color), (int)offsetof(struct Item, next),
           (int)offsetof(struct Item, list), (int)offsetof(struct Item, link));
    printf("read %d %d %d %d\n", p[1], p[3], digits(local, 4), array_digits(colors));
    p++; p += 2; printf("step %d %d %d\n", *p, (int)(p - local), span(local, p));
    memset(local, 0, sizeof local); local[1] = LAST; p = local; p[2] = BLUE; *(p + 3) = GREEN;
    printf("write %d%d%d%d\n", local[0], local[1], local[2], local[3]);
    memcpy(local, raw, sizeof raw); printf("int storage %d%d%d%d\n", local[0], local[1], local[2], local[3]);
    put(&one, LAST); put(blank + 1, BLUE); printf("out %d %d%d%d\n", one, blank[0], blank[1], blank[2]);
    printf("negative %d %d %d %d\n", levels[0], levels[1], levels[2], levels[0] < 0);
    printf("grid %d %d %d\n", grid[1][0], grid[1][2], span(grid, grid[1]));
    item.link = item.list; item.link++; *item.link = GREEN;
    printf("item %d %d %d%d%d %d\n", item.color, item.next, item.list[0], item.list[1], item.list[2], item.link[1]);
    printf("cast %d %d %d %d\n", *((ColorP)v + 1), ((ColorP)v)[3], (int)((ColorP)&colors[3] - (ColorP)v), *((Color *)v + 2));
    *((ColorP)v + 1) = LAST; printf("cast write %d %d %d\n", colors[0], colors[1], colors[2]);
    printf("result %d %d %d %d\n", after(RED), step(GREEN), *at(3), *(at(1) + 1));
    for (i = 0; i < 4; i++) heap[i] = (Color)i;
    printf("heap %d%d%d%d\n", heap[0], heap[1], heap[2], heap[3]);
    free(heap);
    {
        Plain tags[3] = { P2, P1, P0 };
        PlainP t = tags;
        Row row = { K2, K0, K1 };
        printf("tag %d %d row %d%d%d\n", t[1], t[2], row[0], row[1], row[2]);
    }
    {
        typedef enum { B0, B1, B2 = 6 } Block;
        typedef Block *BlockP;
        Block b[3] = { B2, B1, B0 };
        BlockP q = b;
        q++;
        printf("block %d %d %d\n", *q, q[-1], (int)sizeof b);
    }
    return 0;
}
