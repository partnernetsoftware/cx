/* Microsoft bit-field layout: a zero-width field behind a bit-field gives the record the alignment of its type, also
 * when the record is packed, so an array of the records keeps its stride. Linux AArch64 has the same layout here. */
#include <stdio.h>
#include <string.h>
#include <stddef.h>

#define MS __attribute__((ms_struct)) __attribute__((packed))

struct MS A { int f : 3; int : 0; char z; };
struct MS B { long long f : 3; long long : 0; char z; short k; };
struct MS C { unsigned short f : 3; short : 0; char z; };
struct MS D { char f : 2; __attribute__((aligned(4))) char : 0; char z; };
struct Out { char c; struct A a; struct B b; };

static struct A arr[3] = {{1, 'a'}, {-2, 'b'}, {3, 'c'}};

#define ROW(T) printf("%s %d %d %d\n", #T, (int)sizeof(struct T), (int)_Alignof(struct T), (int)offsetof(struct T, z))

int main(void) {
    ROW(A); ROW(B); ROW(C); ROW(D);
    printf("%d %d %d\n", (int)offsetof(struct Out, a), (int)offsetof(struct Out, b), (int)sizeof(struct Out));
    printf("%d %d %c\n", (int)((char *)&arr[2].z - (char *)arr), arr[1].f, arr[2].z);
    return 0;
}
