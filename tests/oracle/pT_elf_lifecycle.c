#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void last(void) __attribute__((constructor));
static void last(void) { puts("ctor default"); }
static void __attribute__((constructor(101), unused)) first(void) { puts("ctor 101"); }
static void __attribute__((constructor(201))) middle(void) { puts("ctor 201"); }
extern void middle_again(void) __attribute__((constructor(201)));
void middle_again(void) { puts("ctor 201 again"); }
static void __attribute__((destructor(101))) first_out(void) { puts("dtor 101"); }
static void __attribute__((destructor(201))) middle_out(void) { puts("dtor 201"); }
static __attribute__((destructor(201))) void middle_out_again(void) { puts("dtor 201 again"); }
static void __attribute__((destructor)) last_out(void) { puts("dtor default"); }

int main(int argc, char **argv) {
    if (argc == 2 && argv[1][0] == 'x') {
        write(1, "immediate\n", 10);
        _Exit(4);
    }
    printf("argc=%d\n", argc);
    if (argc == 2 && argv[1][0] == 'e') exit(7);
    return 3;
}
