// covers: C99-6.7.8
#include <stdio.h>

struct Cell { const char *label; int n[2]; };
static struct Cell cells[] = {{"a", {2, 3}}, [4] = {"b", {5}}, {"c", {7, 8}}, [1] = {"d"}};

int main(void) {
    printf("%zu %s %d %s %d %d %s %d %s %d\n", sizeof cells / sizeof cells[0],
           cells[0].label, cells[0].n[1], cells[1].label, cells[1].n[0],
           cells[2].label == 0, cells[4].label, cells[4].n[1], cells[5].label, cells[5].n[1]);
    return 0;
}
