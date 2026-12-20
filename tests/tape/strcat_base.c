#include <string.h>
int main(void) {
    char b[16] = "ab";
    if (strcat(b, "cd") != b) return 1;
    if (strcmp(b, "abcd") != 0) return 2;
    return 0;
}
