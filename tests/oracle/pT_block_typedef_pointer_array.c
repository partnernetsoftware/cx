/* typedef T *Row[N]; in a block: the elements are pointers, whatever the size of T. */
#include <stdio.h>
static char last(char **p) { return p[2][0]; }
int main(void) {
    typedef int *Row[4];
    typedef const char *Names[3];
    typedef char Text[5], *Texts[5];
    typedef short **Deep[3];
    typedef Row Again;
    int n[4] = {1, 2, 3, 4}, sum = 0;
    int before = 71;
    Row row;
    int behind = 72;
    static Names names = {"ab", "cd", "ef"};
    Texts parts;
    Text text = {'a', 'b', 'c', 'd'};
    short one = 5, *first = &one;
    Deep deep = {0, 0, &first};
    Row pair[2] = {{0}, {n, 0, n + 2, n + 3}}, *whole = &row;
    Again again;
    struct { char c; Row row; char d; } member = {1, {0, 0, 0, n + 1}, 2};
    for (int i = 0; i < 4; i++) row[i] = again[i] = n + i;
    for (int i = 0; i < 5; i++) parts[i] = text + i;
    for (int i = 0; i < 4; i++) sum = sum * 10 + *row[i];
    printf("%d %d %d %d\n", sum, before, behind, *again[3]);
    printf("%d %d %d\n", (int)(sizeof(row) / sizeof(row[0])), (int)(sizeof(Row) / sizeof(int *)), (int)(sizeof(again) / sizeof(*again)));
    printf("%s %c %c\n", names[2], names[1][1], *parts[3]);
    printf("%d %d %d\n", **deep[2], *pair[1][3], (int)(sizeof(pair) / sizeof(pair[0][0])));
    printf("%d %d %d\n", *(*whole)[2], *member.row[3], member.d);
    **deep[2] = 6;
    {
        typedef char *Row[3];
        Row letters = {"x", "y", "z"};
        printf("%d %c %d\n", one, last(letters), (int)(sizeof(letters) / sizeof(letters[0])));
    }
    return 0;
}
