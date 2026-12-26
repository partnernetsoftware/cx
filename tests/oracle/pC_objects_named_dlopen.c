/* An object of the program that is named like a function of the dynamic loader: no library is loaded. */
#include <stdio.h>
struct { int at; } dlsym = {5};
static int scale(int *dlopen, int n) { return dlopen[0] * n + dlopen[1]; }
static int pick(int n) {
    int dlopen = n + 1, *p = &dlopen;
    *p += dlsym.at;
    { int dlsym[2] = {7, 8}; dlopen += dlsym[1]; }
    return dlopen + dlsym.at;
}
int main(void) {
    int pair[2] = {3, 4};
    printf("%d %d %d\n", dlsym.at, scale(pair, 6), pick(1));
    dlsym.at += 2;
    printf("%d %d\n", dlsym.at, pick(2));
    return 0;
}
