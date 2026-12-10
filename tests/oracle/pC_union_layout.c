#include <stdio.h>

union Word { unsigned word; unsigned char bytes[4]; };
union Round { unsigned char bytes[9]; long align; };
union Nested { struct { int a; int b; } pair; long raw; };
struct Box { int tag; union { int iv; long lv; }; union Word word; };
static union Word global = {0x01020304u};
static union { int i; unsigned u; } mixed = {.i = -1};
static union Word rows[2];

static unsigned first(union Word *word) { return word->bytes[0]; }

int main(void) {
    union Round align;
    union Nested nested;
    union Word small = {.word = 0x11223344u};
    union Word copy = small;
    union Local { char text[5]; int n; } local = {.text = "test"};
    union { int i; unsigned u; } anon;
    struct Box box;
    box.tag = 7;
    box.lv = 0;
    box.iv = 41;
    box.word.word = 0xaabbccdd;
    anon.i = -1;
    nested.raw = 0;
    nested.pair.a = 3;
    nested.pair.b = 5;
    rows[1].word = 0x7f;
    printf("%zu %zu %zu %zu %zu %zu\n", sizeof(union Word), sizeof(small), sizeof(global),
           sizeof(union Round), sizeof(align), sizeof(rows));
    printf("%u %u %u %u %d %ld %u %d %u\n", first(&global), first(&small), mixed.u, anon.u,
           box.tag, box.lv, first(&box.word), nested.pair.a + nested.pair.b, first(&rows[1]));
    printf("%u %s\n", first(&copy), local.text);
    return 0;
}
