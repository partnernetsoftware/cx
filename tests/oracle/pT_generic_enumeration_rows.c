/* An address of an array of enumerations of two dimensions keeps the enumeration (C99 6.7.2.2p4). */
#include <stdio.h>
#define IS(e, T) _Generic((e), T: 1, default: 0)
enum e { A, B }; enum g { C, D }; enum n { N = -1 }; typedef enum e E; typedef enum { F } untagged; typedef enum { H } other;
enum e m[2][3];
int main(void) {
    printf("%d%d%d\n", IS(m, enum e (*)[3]), IS(&m, enum e (*)[2][3]), IS(&m, enum g (*)[2][3]));
    return 0; }
