/* #pragma pack bounds the alignment of every member, also one that _Alignas or an attribute asks for. */
#include <stdio.h>
#include <stddef.h>
#include <string.h>

#pragma pack(push, 2)
struct keyword { char tag; _Alignas(8) short value; char end; };
struct attribute { char tag; __attribute__((aligned(8))) short value; char end; };
struct both { char tag; _Alignas(8) int value; char end; };
struct list { char tag; _Alignas(16) char value[3], more; };
union either { char tag; _Alignas(8) char value[5]; };
#pragma pack(pop)
#pragma pack(push, 4)
struct wide { char tag; _Alignas(8) long long value; char end; };
struct within { char tag; _Alignas(4) short value; char end; };
#pragma pack(pop)
struct outside { char tag; _Alignas(8) short value; char end; };
static struct keyword table[3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};

#define SHOW(t) printf("%d %d %d\n", (int)offsetof(t, value), (int)sizeof(t), (int)_Alignof(t))

int main(void) {
    unsigned char bytes[sizeof table];
    SHOW(struct keyword); SHOW(struct attribute); SHOW(struct both); SHOW(struct list); SHOW(union either);
    SHOW(struct wide); SHOW(struct within); SHOW(struct outside);
    printf("%d\n", (int)offsetof(struct list, more));
    for (int i = 0; i < 3; i++) table[i].value += i;
    memcpy(bytes, table, sizeof bytes);
    for (int i = 0; i < 3; i++) printf("%d %d %d\n", bytes[i * 6], bytes[i * 6 + 2], bytes[i * 6 + 4]);
    return 0;
}
