#include <stdint.h>
#include <stdio.h>
#include <string.h>

static void show_d(const char *tag, double d) {
    uint64_t b = 0;
    memcpy(&b, &d, 8);
    printf("%s:%016llx\n", tag, (unsigned long long)b);
}

static void show_f(const char *tag, float f) {
    uint32_t b = 0;
    memcpy(&b, &f, 4);
    printf("%s:%08x\n", tag, b);
}

int main(void) {
    static const uint64_t vals[] = {
        0ULL,
        1ULL,
        0x7fffffffffffffffULL,
        0x8000000000000000ULL,
        0x8000000000000001ULL,
        0x8000000000000400ULL,
        0x8000000000000401ULL,
        0x8000000000000c00ULL,
        0x8000008000000000ULL,
        0x8000008000000001ULL,
        0x8000018000000000ULL,
        0xfffffffffffff800ULL,
        0xfffffffffffffbffULL,
        0xfffffffffffffc00ULL,
        0xffffffffffffffffULL
    };
    size_t n = sizeof(vals) / sizeof(vals[0]);
    for (size_t i = 0; i < n; i++) {
        volatile uint64_t vu = vals[i];
        uint64_t u = vu;
        double d1 = (double)u;
        double d2 = u + 0.0;
        double d3 = 0.0 + u;
        float f1 = (float)u;
        float f2 = u + 0.0f;
        float f3 = 0.0f + u;
        char tag[32];
        snprintf(tag, sizeof tag, "d%zu", i); show_d(tag, d1);
        snprintf(tag, sizeof tag, "dl%zu", i); show_d(tag, d2);
        snprintf(tag, sizeof tag, "dr%zu", i); show_d(tag, d3);
        snprintf(tag, sizeof tag, "f%zu", i); show_f(tag, f1);
        snprintf(tag, sizeof tag, "fl%zu", i); show_f(tag, f2);
        snprintf(tag, sizeof tag, "fr%zu", i); show_f(tag, f3);
    }
    return 0;
}
