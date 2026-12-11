#include <stdio.h>

int main(int argc, char **argv) {
    printf("fallthrough argc=%d argv=%d\n", argc, argv != 0);
}
