/* A file-scope object whose type is a typedef of double or float is that floating object. */
#include <stdio.h>
typedef double D;
typedef float F;
typedef D D2;
D g, second;
static F narrow;
D2 again;
D start = 2.5, minus = -1.25;
static const F fixed = 0.75f;
D row[3] = { 1, 2.5, 3 };
static F open_row[] = { 0.5f, 1.5f };
D plane[2][2] = { { 1, 2 }, { 3, 4 } };
extern D later;
static D result(int i) { return i + 0.5; }
static D current(void) { return g; }
static void store(D *p, F *q) { *p = 6.5; *q = 7.25f; }
static int twice(D x) { return (int)(x * 2); }

int main(void) {
    g = 2.5;
    printf("%.2f %.2f\n", g, second);
    D copy = g;
    narrow = 1.5f;
    again = result(3);
    printf("%.2f %.2f %.2f %.2f\n", copy, (double)narrow, again, current());
    store(&g, &narrow);
    printf("%.2f %.2f %d %d\n", g, (double)narrow, twice(g), twice(narrow));
    g += 1;
    g *= 2;
    narrow++;
    --narrow;
    narrow /= 2;
    second = g = 4.5;
    printf("%.2f %.3f %.2f %d\n", g, (double)narrow, second, g > 4 && g < 5);
    printf("%.2f %.2f %.2f %.2f\n", start, minus, (double)fixed, later);
    row[1] += 1;
    D *p = row;
    p++;
    printf("%.2f %.2f %.2f %.2f\n", row[1], *p, (double)open_row[1], plane[1][0] * 10 + plane[0][1]);
    printf("%d %d %d %d\n", (int)sizeof g, (int)sizeof narrow, (int)sizeof row, (int)sizeof open_row);
    int n = 3;
    g = n;
    n = (int)(g + n * g);
    printf("%d %.2f\n", n, g ? -g : 1.0);
    return 0;
}
D later = 8.5;
