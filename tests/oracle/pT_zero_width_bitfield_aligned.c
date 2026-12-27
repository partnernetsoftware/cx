/* A zero-width bit-field with an alignment written on it moves the next member to that alignment, which #pragma pack
 * does not bound. gcc_struct selects the same layout on Windows. */
#ifdef __clang__
#pragma clang diagnostic ignored "-Wunknown-attributes"
#endif
#include <stdio.h>
#include <string.h>
#include <stddef.h>

#define SV __attribute__((gcc_struct))
#define AL(n) __attribute__((aligned(n)))

struct SV A { char a; AL(8) int : 0; char b; };
struct SV B { int a : 3; AL(16) char : 0; int b : 5; };
struct SV C { char a; AL(2) int : 0; char b; };
#pragma pack(2)
struct SV D { char a; AL(8) int : 0; char b; };
#pragma pack()

int main(void) {
    static struct B b = {-1, -2};
    const unsigned char *p = (const unsigned char *)&b;
    printf("%d %d %d\n", (int)offsetof(struct A, b), (int)offsetof(struct C, b), (int)offsetof(struct D, b));
    printf("%d", b.b);
    for (int i = 0; i < (int)sizeof b; i++) if (p[i]) printf(" %d:%02x", i, p[i]);
    printf("\n");
    return 0;
}
