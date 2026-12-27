/* sizeof *v, where typeof makes v an array of pointers to rows, is the size of a pointer. */
#include <stdio.h>
int (*global[3])[4];
int main(void) {
    int table[2][4] = {{1, 2, 3, 4}, {5, 6, 7, 8}};
    int (*local[3])[4] = {0, table};
    __typeof__(global) one = {0, table}, two[2], *all = &one;
    __typeof__(local) three;
    static __typeof__(global) four;
    int n = 0;
    two[1][2] = three[2] = four[0] = table;
    for (int i = 0; i < (int)(sizeof(four) / sizeof *four); i++) n++;
    printf("%d %d %d\n", (int)(sizeof(one) / sizeof *one), (int)(sizeof(three) / sizeof *three), n);
    printf("%d %d\n", (int)(sizeof(two) / sizeof *two), (int)(sizeof *two / sizeof **two));
    printf("%d %d %d\n", (int)(sizeof *local == sizeof(void *)), (int)sizeof **one, (int)sizeof **local);
    printf("%d %d %d %d\n", (*one[1])[2], two[1][2][1][3], (*(three[2] + 1))[1], four[0][1][0]);
    printf("%d\n", (*(*all)[1])[3]);
    return 0;
}
