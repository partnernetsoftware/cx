/* Every enumeration with a negative value keeps a signed type, however many the program has.
   covers: C99-6.7.2.2 */
#include <stdio.h>

#define TAG(n) enum T##n { LOW##n = -1 - 0##n, HIGH##n = 1 };
#define TEN(d) TAG(d##0) TAG(d##1) TAG(d##2) TAG(d##3) TAG(d##4) TAG(d##5) TAG(d##6) TAG(d##7)
TEN(1) TEN(2) TEN(3) TEN(4) TEN(5) TEN(6) TEN(7) TEN(10) TEN(11) TEN(12) TEN(13)

enum T137 object = LOW137;
struct holder { enum T136 first; enum T110 second; };

static int below(enum T135 x) { return x / 2 < 0; }

int main(void) {
    enum T10 a = LOW10;
    enum T77 b = LOW77;
    enum T100 c = LOW100;
    enum T101 d = LOW101;
    enum T134 e = LOW134;
    struct holder h = { LOW136, LOW110 };
    printf("%d %d %d %d %d\n", a / 3, b / 3, c / 3, d / 3, e / 3);
    printf("%d %d %d %d\n", object / 3, h.first / 3, h.second / 3, below(LOW135));
    printf("%d %d %d\n", a < 0, d < 0, e < 0);
    return 0;
}
