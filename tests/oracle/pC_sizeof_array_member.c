#include <stdio.h>

typedef struct { int n; char text[6][8]; int widths[6]; } Text;
typedef struct { Text rows[2]; } Box;
static Box global_box;
static int global_grid[2][7];

int main(void) {
    Text s;
    Text *p = &s;
    Box box;
    int local[2][8];
    int i = 1;
    int a = sizeof p->text[i++];
    int b = sizeof(p->text[i]);
    int c = sizeof s.text[i];
    int d = sizeof p->text;
    int e = sizeof box.rows[i].text[i];
    int f = sizeof(global_box.rows[i].text[i][i]);
    int g = sizeof local[i];
    int h = sizeof(global_grid[i]);
    int j = sizeof p->widths[i];
    printf("%d %d %d %d\n", a, b, c, d);
    printf("%d %d\n", e, f);
    printf("%d %d %d %d\n", g, h, j, i);
    return 0;
}
