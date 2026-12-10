#include <stdio.h>

int main(void) {
    typedef long int Wide;
    struct Mixed {
        signed char a;
        unsigned short b;
        Wide bit : 11;
        char data[5];
    } obj = {0};
    struct Mixed *s = &obj;
    int side = 0;
    enum { ARITH_SIZE = sizeof(s->a + 0), BIT_SIZE = sizeof(s->bit + 0) };
    printf("%zu %zu %zu %zu %zu %zu %zu %d %d %d %zu %zu\n",
           sizeof(s->a), sizeof(s->b), sizeof(s->a + 0), sizeof(s->b + 0),
           sizeof(s->bit + 0), sizeof(s->bit + 0ULL), sizeof(s->a + side++),
           ARITH_SIZE, BIT_SIZE, side, sizeof(s->data), sizeof(s->data + 0));
    return side != 0;
}
