// covers: C99-6.5.3
#include <stdio.h>
int main(void) {
    char ch = 'a';
    printf("%d %d %d %d\n", sizeof('a') == sizeof(int), sizeof('\0') == sizeof(int),
           sizeof ch == 1, sizeof +ch == sizeof(int));
    return 0;
}
