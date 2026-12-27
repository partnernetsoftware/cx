/* An extern declaration gives an object its type before the file defines the object, also where the members of the
   record follow the declaration.
   covers: C99-6.2.7 */
#include <stdio.h>

extern struct Item **table;
extern struct Item *slots[3];
extern struct Item *(*page)[2];
extern struct Item single;
extern union Word *word;
struct Item { int kind; long value; char name[5]; };
union Word { int i; char bytes[12]; };
typedef struct { char q[3]; } Tag;
extern Tag **tags;
extern const struct Item fixed[2];

static struct Item items[2] = {{1, 20, "ab"}, {2, 40, "cd"}};

int main(void) {
    struct Item *row[2] = {items, items + 1}, *first = items;
    union Word w[2] = {{1}, {2}};
    Tag t[2] = {{"xy"}, {"zw"}}, *tp = t;
    table = &first; slots[2] = items; page = &row; word = w; tags = &tp;
    single.value = 7;
    printf("%d %d %d %d\n", sizeof **table == sizeof items[0], sizeof *slots[1] == sizeof items[0],
           sizeof *(*page)[1] == sizeof items[0], sizeof single == sizeof items[0]);
    printf("%d %d\n", (int)sizeof *word, (int)sizeof **tags);
    printf("%ld %ld %ld %ld\n", (*table)[1].value, (slots[2] + 1)->value, (*page)[1]->value, single.value);
    printf("%d %s %s %ld\n", word[1].i, (*tags)[1].q, (*table + 1)->name, fixed[1].value);
    return 0;
}

struct Item **table;
struct Item *slots[3];
struct Item *(*page)[2];
struct Item single;
union Word *word;
Tag **tags;
const struct Item fixed[2] = {{3, 60, "ef"}, {4, 80, "gh"}};
