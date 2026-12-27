/* A star on a pointer to a function gives the function, also when the function returns a pointer. */
#include <stdio.h>
static char *text = "text";
static char **place(int n) { return n ? &text : 0; }
static char *name(int n) { return text + n; }
static const char *call(char *(*f)(int), int n) { return (*f)(n); }
int main(void) {
    char *(*fp)(int) = name;
    char **(*gp)(int) = place;
    printf("%s %s %s\n", (*fp)(1), call(name, 2), *(*gp)(1));
    return 0;
}
