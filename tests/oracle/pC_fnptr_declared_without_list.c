/* A function declared without a parameter list and defined later, used as a value. v0.5.154 called it; x86_64 then
   refused it, because the called value had no type. A list that was already declared stays. */
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic ignored "-Wunused-value"
#pragma clang diagnostic ignored "-Wdeprecated-non-prototype"
#endif

static volatile int one = 1;
int empty();
extern int empty_extern();
static double empty_static();
char *empty_pointer();
int list_first(double);
int list_first();
int list_extern(double);
extern int list_extern();

int main(void) {
    printf("%d %d\n", (one ? empty : 0)(), (0, empty_extern)());
    printf("%g %s\n", (0, empty_static)(), (0, empty_pointer)());
    printf("%d %d\n", (0, list_first)(2), (0, list_extern)(3));
    return 0;
}

int empty(void) { return 5; }
int empty_extern(void) { return 6; }
static double empty_static(void) { return 1.5; }
char *empty_pointer(void) { return "abc"; }
int list_first(double a) { return (int)(a * 4); }
int list_extern(double a) { return (int)(a * 6); }
