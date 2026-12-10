#include <stdio.h>

_Alignas(32) int first;
int _Alignas(16) second;
_Alignas(0) int unchanged;

struct __attribute__((aligned(16))) Packet { char tag; int payload; };
struct Tail { char c; } __attribute__((aligned(32)));
struct Field { char prefix; _Alignas(16) int value; };
struct Packet packets[2];
struct Tail tail;

int main(void) {
    char _Alignas(16) local[3];
    _Alignas(double) int by_type;
    struct Field field;
    printf("%zu %zu %zu %zu\n", __alignof__(first), __alignof__(second),
           __alignof__(unchanged), __alignof__(by_type));
    printf("%zu %zu %zu %zu %zu\n", sizeof(struct Packet), _Alignof(struct Packet),
           sizeof(struct Tail), sizeof(struct Field), _Alignof(struct Field));
    printf("%d %d %d %d %d %ld\n", (int)((unsigned long)&first % 32),
           (int)((unsigned long)&second % 16), (int)((unsigned long)&packets[1] % 16),
           (int)((unsigned long)&tail % 32), (int)((unsigned long)&local[0] % 16),
           (long)((char *)&field.value - (char *)&field));
    return 0;
}
