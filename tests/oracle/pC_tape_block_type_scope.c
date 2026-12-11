#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define LIMIT 9

typedef long Width;
enum Level { START = 3, LAST = START * 2 };

static int probe(void) {
    int sum = 0;
    Width wide = 4294967296L;
    {
        typedef unsigned short Width, *WidthPtr;
        Width value = 65535;
        WidthPtr p = &value;
        enum Level { LAST = LIMIT, NEXT };
        enum Level cursor = NEXT;
        sum += (int)sizeof(Width) + (int)*p - 65530 + cursor;
        {
            enum { NEXT = sizeof(enum { INNER = 4 }) + INNER };
            sum += NEXT;
        }
        sum += NEXT;
    }
    for (int i = 0; i < sizeof(enum { SCORE = LAST + 1 }) / 2; i++) {
        sum += SCORE;
    }
    return sum + (int)sizeof(Width) + LAST + (int)(wide >> 32);
}

int main(void) {
    printf("%d %zu\n", probe(), sizeof(uint32_t));
    return 0;
}
