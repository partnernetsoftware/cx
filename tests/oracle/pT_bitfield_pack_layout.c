#include <stdio.h>
#include <string.h>

struct AlignedField { unsigned int first:12; __attribute__((aligned(16))) unsigned char bits:4; char tail; };
#pragma pack(push, 1)
struct PackedField { unsigned int first:12; unsigned char bits:4; char tail; int end; };
struct PackedAligned { unsigned int first:12; __attribute__((aligned(16))) unsigned char bits:4; char tail; };
struct PackedBarrier { unsigned int a:4; unsigned int :0; unsigned int b:4; char tail; };
struct Wide { unsigned int lead:3; unsigned long long value:63; unsigned char tail:6; };
static struct Wide initial = {3, 0x7123456789abcdefULL, 37};
struct __attribute__((ms_struct)) MsPacked { unsigned int a:12; unsigned char b:4; char tail; };
#pragma pack(push, 2)
struct PackedTwo { char lead; int value; char tail; };
#pragma pack(pop)
struct PackedBack { char lead; int value; char tail; };
#pragma pack(pop)
struct Unpacked { char lead; int value; char tail; };
struct __attribute__((ms_struct)) MsAligned { unsigned int a:12; unsigned char b:4; char tail; };

int main(void) {
    struct AlignedField a;
    struct PackedField b;
    struct PackedAligned c;
    struct PackedBarrier d;
    struct PackedTwo e;
    struct PackedBack f;
    struct Unpacked g;
    struct MsPacked mp;
    struct MsAligned ma;
    memset(&a, 0, sizeof(a)); memset(&b, 0, sizeof(b));
    memset(&c, 0, sizeof(c)); memset(&d, 0, sizeof(d));
    a.first = 0xabc; a.bits = 13;
    b.first = 0xabc; b.bits = 13;
    c.first = 0xabc; c.bits = 13;
    d.a = 10; d.b = 11;
    printf("%zu %ld %02x %02x\n", sizeof(a), (long)((char *)&a.tail - (char *)&a),
           (unsigned int)((unsigned char *)&a)[1], (unsigned int)((unsigned char *)&a)[16]);
    printf("%zu %ld %ld %02x\n", sizeof(b), (long)((char *)&b.tail - (char *)&b),
           (long)((char *)&b.end - (char *)&b), (unsigned int)((unsigned char *)&b)[1]);
    printf("%zu %ld %02x\n", sizeof(c), (long)((char *)&c.tail - (char *)&c),
           (unsigned int)((unsigned char *)&c)[2]);
    printf("%zu %ld %02x\n", sizeof(d), (long)((char *)&d.tail - (char *)&d),
           (unsigned int)((unsigned char *)&d)[4]);
    printf("%zu %ld %zu %ld %zu %ld\n", sizeof(e), (long)((char *)&e.value - (char *)&e),
           sizeof(f), (long)((char *)&f.value - (char *)&f), sizeof(g), (long)((char *)&g.value - (char *)&g));
    printf("%zu %lld %u\n", sizeof(initial), initial.value, initial.tail);
    initial.value = 0x23456789abcdefffULL;
    printf("%u %lld %u\n", initial.lead, initial.value, initial.tail);
    printf("%zu %ld %zu %ld\n", sizeof(mp), (long)((char *)&mp.tail - (char *)&mp),
           sizeof(ma), (long)((char *)&ma.tail - (char *)&ma));
    return 0;
}
