#include <stdio.h>
#include <stddef.h>
#ifdef _MSC_VER
#pragma pack(push, 1)
struct Pk { char a; int b; char c; };
#pragma pack(pop)
#define BP_ALIGN16 __declspec(align(16))
#else
struct __attribute__((packed)) Pk { char a; int b; char c; };
#define BP_ALIGN16 _Alignas(16)
#endif
int main(void) {
    BP_ALIGN16 int x = 77;
    int aligned = (((size_t)&x) % 16 == 0);
    size_t sz = sizeof(struct Pk);
    size_t ob = offsetof(struct Pk, b);
    printf("%d %zu %zu\n", aligned, sz, ob);
    return (aligned && sz == 6 && ob == 1) ? 0 : 1;
}
