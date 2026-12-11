// covers: C99-6.5.16 C99-6.5.2.3
#include <stdio.h>

union Payload { int numbers[2]; long scalar; };
struct Box { int tag; union Payload payload; };
int main(void) {
    struct Box x = { 4, { .numbers = { 7, 12 } } };
    struct Box y = { 9, { .numbers = { 0, 0 } } };
    y.payload = x.payload;
    x.payload.numbers[1] = -3;
    printf("%d %d %d %d %d\n", x.tag, y.tag, y.payload.numbers[0], y.payload.numbers[1], x.payload.numbers[1]);
    return 0;
}
