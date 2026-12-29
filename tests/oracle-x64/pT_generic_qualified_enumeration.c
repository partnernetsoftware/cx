/* A pointer to an enumeration fits one to its integer type, but not where what they point to is qualified. */
#include <stdio.h>
#define IS(e, T) _Generic((e), T: 1, default: 0)
enum e { A, B }; typedef enum e E;
const enum e *qualified; enum e *open; const E *named; const unsigned *number; const enum e *const *deep; volatile enum e *changing;
int main(void) {
    printf("%d %d %d\n", IS(qualified, const enum e *), IS(qualified, const unsigned *), IS(qualified, enum e *));
    printf("%d %d %d\n", IS(open, enum e *), IS(open, unsigned *), IS(number, const enum e *));
    printf("%d %d %d\n", IS(named, const enum e *), IS(named, const E *), IS(named, const unsigned *));
    printf("%d %d %d\n", IS(deep, const enum e *const *), IS(deep, const unsigned *const *), IS(number, const unsigned *));
    printf("%d %d %d\n", IS(changing, volatile enum e *), IS(changing, volatile unsigned *), IS(changing, enum e *));
    printf("%d %d %d\n", IS((const enum e *)0, const unsigned *), IS((const unsigned *)0, const enum e *), IS((enum e *)0, unsigned *));
    return 0;
}
