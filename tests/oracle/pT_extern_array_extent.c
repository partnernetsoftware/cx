#include <stdio.h>

extern int numbers[5];
int numbers[] = {12, 34};
static int neighbor[] = {99, 98};
extern int rows[3][2];
int rows[][2] = {9, 8, 7, 6};
extern char letters[5];
char letters[] = "xy";
extern const char *words[3];
const char *words[] = {"kept"};

int main(void) {
    printf("%lu %d %d %d\n", sizeof(numbers), numbers[1], numbers[4], neighbor[0]);
    printf("%lu %d %d\n", sizeof(rows), rows[1][1], rows[2][0]);
    printf("%lu %d %d\n", sizeof(letters), letters[1], letters[4]);
    printf("%lu %s %d\n", sizeof(words), words[0], words[2] == 0);
    return 0;
}
