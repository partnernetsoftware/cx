#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char **argv) {
    if (argc > 1 && argv[1][0] == 't' && !isatty(1)) return 8;
    printf("pending");
    fprintf(stderr, "stderr");
    if (write(2, "|marker\n", 8) != 8) return 1;
    if (fputs("-line", stdout) < 0 || putchar('\n') < 0) return 2;
    if (write(2, "after-line\n", 11) != 11) return 2;
    if (fflush(stdout) != 0) return 3;
    if (write(2, "after-flush\n", 12) != 12) return 4;
    if (fwrite("flush-all", 1, 9, stdout) != 9) return 5;
    if (fflush(NULL) != 0) return 5;
    if (write(2, "|after-all\n", 11) != 11) return 6;
    printf("at-exit");
    if (write(2, "before-exit\n", 12) != 12) return 7;
    if (argc > 1 && argv[1][0] == 'e') exit(23);
    return 0;
}
