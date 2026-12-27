/* The type of *f for a pointer to a function, and of what typeof of a function declares; no call goes through them. */
#include <stdio.h>
typedef char *name_of(int);
typedef int sum_of(int, int);
static char text[] = "text";
static char *name(int n) { return text + n; }
#define NAME(e) _Generic((e), name_of *: 1, name_of **: 2, char *: 3, default: 9)
int main(void) {
    char *(*f)(int) = name, *(**g)(int) = &f;
    printf("star %d %d %d %d\n", NAME(f), NAME(*f), NAME(*g), NAME(**g));
    return 0;
}
