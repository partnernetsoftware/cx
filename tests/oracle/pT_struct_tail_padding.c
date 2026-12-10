#include <stdio.h>

struct Align1 { char bytes[3]; };
struct Align2 { unsigned short word; char tail; };
typedef struct { int word; char tail; } Align4;
struct Align8 { long long word; char tail; };
struct Scratch { unsigned short cwdw[2048]; unsigned short guard; };
struct Nest { char head; struct Align2 middle; char tail; };
static struct Scratch global_scratch;

int main(void) {
    struct Align1 one;
    struct Align2 two;
    Align4 four;
    struct Align8 eight;
    struct Scratch scratch;
    struct Nest nested;
    struct Align2 pair[2];
    unsigned char *first = (unsigned char *)&pair[0];
    unsigned char *second = (unsigned char *)&pair[1];
    printf("type %d %d %d %d %d\n", (int)sizeof(struct Align1), (int)sizeof(struct Align2),
           (int)sizeof(Align4), (int)sizeof(struct Align8), (int)sizeof(struct Scratch));
    printf("local %d %d %d %d %d\n", (int)sizeof one, (int)sizeof(two),
           (int)sizeof four, (int)sizeof(eight), (int)sizeof scratch);
    printf("compound %d %d %d %d %d %d\n", (int)sizeof global_scratch, (int)sizeof nested,
           (int)sizeof nested.middle, (int)sizeof pair, (int)sizeof pair[0], (int)(second - first));
    return 0;
}
