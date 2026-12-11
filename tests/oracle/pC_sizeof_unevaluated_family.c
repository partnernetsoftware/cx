#include <stdio.h>
static int visits;
static unsigned short data = 19;
static unsigned short *pointer(void) { ++visits; return &data; }
static double bump(void) { ++visits; return 2.0; }
struct Pair { int i; double f; };
static struct Pair pair(void) { struct Pair p = {1, 2.0}; ++visits; return p; }
enum { compile_size = sizeof(bump()) };
int main(void) {
    unsigned short *p = &data;
    int i = 0;
    size_t a = sizeof bump();
    size_t b = sizeof(i++ ? bump() : 2);
    size_t c = sizeof(i += 2, bump(), (unsigned short)1);
    size_t d = sizeof *pointer();
    size_t e = sizeof(*p);
    size_t f = sizeof(pair());
    printf("%d %d %d %d %d %d %d / %d %d %u\n", a == sizeof(double), b == sizeof(double),
           c == sizeof(unsigned short), d == sizeof(unsigned short), e == sizeof(unsigned short),
           f == sizeof(struct Pair), compile_size == sizeof(double), i, visits, (unsigned)data);
    return 0;
}
