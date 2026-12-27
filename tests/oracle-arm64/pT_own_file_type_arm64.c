/* FILE and DIR are ordinary names in a program that declares them: the type is that of the program, and the first
 * typedef of the program keeps its own. */
int printf(const char *, ...);
typedef double first;
typedef unsigned char FILE;
typedef enum { NORTH, SOUTH = -5 } DIR;
struct move { DIR d; FILE f; int z; };
static int turn(DIR d) { return d < 0; }
int main(void) {
    first s = 1.5;
    FILE f = (FILE)300, row[3] = {1, 2, 3};
    DIR d = SOUTH, two[2] = {NORTH, SOUTH};
    struct move m = {SOUTH, 7, 9};
    printf("%d %d %d %d %d %d\n", (int)sizeof(first), (int)sizeof(FILE), (int)sizeof(DIR), (int)sizeof m, (int)sizeof row, (int)sizeof two);
    printf("%.1f %d %d %d\n", s, f, row[2], d);
    printf("%d %d %d %d %d\n", m.d, m.f, m.z, two[1], turn(d));
    printf("%d\n", _Generic(&f, unsigned char *: 1, default: 0));
    {
        int DIR = 5, FILE = 2; /* an object hides the type */
        DIR = DIR * FILE + 1;
        printf("%d %d\n", DIR, (int)sizeof(DIR));
    }
    return 0;
}
