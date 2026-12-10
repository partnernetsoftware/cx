#include <stdio.h>

typedef int Width;

static int other(void) {
    typedef unsigned char Width;
    Width result = 250;
    return result + sizeof(Width);
}

int main(void) {
    Width outside = 90000;
    int first = sizeof(Width);
    int middle = 0, nested = 0, after = 0;
    int record_result = 0, union_result = 0, tag_width = 0, switch_width = 0;
    {
        typedef long int Width, *WidthPtr;
        struct Width { char c; };
        tag_width = sizeof(struct Width);
        typedef Width Again;
        Again big = 4294967297L;
        WidthPtr p = &big;
        struct Named { Width x : 16; };
        typedef struct Named Named;
        Named bits;
        bits.x = -7;
        middle = sizeof(Width) + *p / 4294967296L + bits.x;
        {
            typedef unsigned short Width;
            Width u = 65530;
            nested = sizeof(Width) + u;
        }
        after = sizeof(Width);
        typedef struct { Width x; } Local;
        typedef Local LocalAlias;
        Local a = {17};
        LocalAlias b = a;
        record_result = b.x + sizeof(LocalAlias);
        typedef union { int i; long l; } LocalUnion;
        LocalUnion c;
        c.l = 21;
        union_result = c.l + sizeof(LocalUnion);
    }
    switch (1) {
    case 1:;
        typedef short Width;
        switch_width = sizeof(Width);
        break;
    }
    printf("%d %d %d %d %zu %d %d %d %d %d %d\n", first, middle, nested, after,
           sizeof(Width), outside, record_result, union_result, other(),
           tag_width, switch_width);
    return 0;
}
