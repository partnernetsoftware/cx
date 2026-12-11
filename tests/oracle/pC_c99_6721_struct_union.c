// covers: C99-6.7.2.1
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

struct Record {
    char lead;
    union Payload {
        struct Pair { short left, right; } pair;
        unsigned word;
    } payload;
    char tail;
};

/* Anonymous members exercise the C11 extension, not a C99 requirement. */
struct Promoted {
    short lead;
    union {
        struct { short x, y; };
        unsigned word;
    };
    char tail;
};

struct Packet {
    unsigned count;
    unsigned char tag;
    short data[];
};

static const size_t packet_offset = offsetof(struct Packet, data);

/* Keep all bitfield allocation units the same width, including on Windows. */
struct Bits {
    signed int sign : 5;
    unsigned int : 0;
    unsigned int narrow : 5;
    unsigned int full : 32;
};

struct Gap { unsigned int a : 5; unsigned int : 26; unsigned int b : 5; };

union BitChoice { signed int sign : 5; unsigned int narrow : 6; };
struct BitWrapper { char lead; union BitChoice bits; };

int main(void) {
    struct Record records[2] = {
        { .lead = 1, .payload = { .pair = { -7, 12 } }, .tail = 3 },
        { .lead = 4, .payload = { .word = 123u }, .tail = 5 }
    };
    struct Promoted p = { 0 };
    p.lead = 6;
    p.x = -9;
    p.y = 17;
    p.tail = 8;
    printf("record %d %d %d %d %d %u %d\n", records[0].lead,
           records[0].payload.pair.left, records[0].payload.pair.right,
           records[0].tail, records[1].lead, records[1].payload.word,
           records[1].tail);
    printf("anonymous %d %d %d %d\n", p.lead, p.x, p.y, p.tail);
    p.word = 456u;
    printf("reselected %u %d\n", p.word, p.tail);
    printf("layout %zu %zu %zu %zu %zu %zu %zu %zu %zu\n", sizeof records[0],
           sizeof(union Payload), offsetof(struct Record, lead),
           offsetof(struct Record, payload), offsetof(struct Record, tail),
           sizeof p, offsetof(struct Promoted, x), offsetof(struct Promoted, tail),
           offsetof(struct Record, payload.pair.right));

    struct Packet header = { 2, 13 };
    printf("header %u %u\n", header.count, (unsigned)header.tag);

    unsigned count = 3;
    struct Packet *pkt = malloc(sizeof *pkt + count * sizeof pkt->data[0]);
    if (!pkt) return 1;
    pkt->count = count;
    pkt->tag = 19;
    pkt->data[0] = -13;
    pkt->data[1] = 27;
    pkt->data[2] = -31;
    printf("flex %zu %zu %zu %zu %u %u %d %d %d\n", sizeof *pkt,
           offsetof(struct Packet, tag), packet_offset,
           offsetof(struct Packet, data[2]),
           pkt->count, (unsigned)pkt->tag, pkt->data[0], pkt->data[1],
           pkt->data[2]);
    free(pkt);

    struct Bits b = { -13, 3, 2147483650u };
    unsigned masked = 39;
    b.narrow = masked;
    printf("bits %zu %d %u %u %d %d %u\n", sizeof b, b.sign,
           (unsigned)b.narrow, b.full, b.sign / 2, b.narrow - 9 < 0,
           b.full / -2);
    struct Gap gap = { 3, 29 };
    printf("unnamed %zu %u %u\n", sizeof gap, (unsigned)gap.a, (unsigned)gap.b);
    struct BitWrapper wrapped = { 0 };
    wrapped.bits.sign = -3;
    printf("union bits %zu %zu %d", sizeof wrapped.bits,
           offsetof(struct BitWrapper, bits), wrapped.bits.sign);
    wrapped.bits.narrow = 41;
    printf(" %u\n", (unsigned)wrapped.bits.narrow);
    return 0;
}
