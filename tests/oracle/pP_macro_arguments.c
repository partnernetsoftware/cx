#include <stdio.h>

#define CAT_RAW(a, b) a ## b
#define CAT(a, b) CAT_RAW(a, b)
#define DISPATCH(x) CAT(x, y)
#define T(a,b,c) a b c
#define P(a,b) a ## b ; bob
#define STR_RAW(x) #x
#define STR(x) STR_RAW(x)
#define ID(x) x
#define NAME (3 + 4)
#define ZERO() 17
#define ADD(a,b) ((a) + (b))
#define x10 (77)
#define HEX(x10) (0x10 + x10)

int main(void) {
    int xy = 42;
    int jim = 21;
    int bob;
    bob = P(jim,) *= 2;
    printf("%d %d %d %d\n", CAT(DIS,PATCH)(x), jim, bob, HEX(0x10));
    printf("%d %d %d %d\n", T(1,+,2) T(+,,) T(,2,*) T(,7,) T(,,),
           CAT_RAW(,xy), ADD(ID(2), ADD(3, ID(4))), ZERO(/* nothing */));
    printf("[%s] [%s] [%s] [%s]\n", STR_RAW(NAME), STR(NAME), STR_RAW(), STR_RAW(a /* gap */ b));
    printf("[%s] [%s]\n", STR_RAW("x,y"), ID("close ) comma ,"));
    return 0;
}
