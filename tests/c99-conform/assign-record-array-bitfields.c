// covers: C99-6.5.16
#include <stdio.h>

struct Flags { unsigned a:3; signed b:5; };
struct Record { int cells[3]; struct Flags f; };
int main(void) {
    struct Record src = {{1, 3, 5}, {6, -7}}, dst;
    dst = src;
    dst.cells[1] = 40;
    dst.f.a = 2;
    printf("%d %d %d %d %u %d\n", src.cells[1], dst.cells[1], dst.cells[0],
           dst.cells[2], (unsigned)dst.f.a + 10u * (unsigned)src.f.a, (int)dst.f.b);
    return 0;
}
