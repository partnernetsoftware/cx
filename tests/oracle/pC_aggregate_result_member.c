#include <stdio.h>

struct inner { unsigned int bits : 3; double weight; };
struct result { struct inner item; const int *ptr; };
static const int value = 41;
static int calls;

static struct result make(int n) {
    struct result result = {{0, 0.0}, 0};
    ++calls;
    result.item.bits = n;
    result.item.weight = n + 0.5;
    result.ptr = &value;
    return result;
}

int main(void) {
    unsigned int bits = make(6).item.bits;
    double weight = make(2).item.weight;
    int pointed = *make(3).ptr;
    printf("%u %.1f %d %d\n", bits, weight, pointed, calls);
    return bits != 6 || weight != 2.5 || pointed != 41 || calls != 3;
}
