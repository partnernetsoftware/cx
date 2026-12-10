#include <stdio.h>
#include <stdlib.h>

static void refill(char **out) {
    *out = (char *)malloc(1);
    (*out)[0] = 17;
}

static int on_return(int quit) {
    char *p = (char *)malloc(1);
    p[0] = 19;
    if (quit) { free(p); return 0; }
    int value = p[0];
    free(p);
    return value;
}

static int on_loop(int stop) {
    int total = 0;
    for (int i = 0; i < 3; i++) {
        char *p = (char *)malloc(1);
        p[0] = 22;
        if (i == 0) { free(p); continue; }
        if (stop) { free(p); break; }
        total += p[0];
        free(p);
    }
    return total;
}

static int on_else(int quit) {
    char *p = (char *)malloc(1);
    p[0] = 23;
    int value = 0;
    if (quit) free(p);
    else { value = p[0]; free(p); }
    return value;
}

int main(void) {
    char *p = (char *)malloc(1);
    free(p);
    refill(&p);
    int output = p[0];
    free(p);
    p = (char *)malloc(1);
    p[0] = 41;
    int replacement = p[0];
    free(p);
    printf("%d %d %d %d %d %d\n", output, replacement, on_return(0), on_loop(0), on_loop(1), on_else(0));
    return 0;
}
