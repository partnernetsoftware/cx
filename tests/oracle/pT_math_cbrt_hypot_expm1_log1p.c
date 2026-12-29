/* cbrt, hypot, expm1 and log1p must be within 1 unit in the last place of the true value. The tables hold the
   correctly rounded results, made with 113-bit arithmetic. In the first 8 hypot rows, x * sqrt(1 + (y/x)^2) is off
   by 2 or more. */
#include <math.h>
#include <stdio.h>
#include <string.h>

static const unsigned long hypot_table[][3] = {
    {0xbfab76b048126a93UL, 0xbf96f5a7d9f2b95aUL, 0x3fadc43090e2c60aUL},
    {0xc06911452c95ac6aUL, 0xc05bf9ac6e2c27d7UL, 0x406cb4b96c723599UL},
    {0xc0531758d5f68eebUL, 0xc0593d129ffaafa0UL, 0x405fa555a702044fUL},
    {0xc03b9a3b4bdc1a35UL, 0xc0499d7683d67eb9UL, 0x404d18b4d9787349UL},
    {0xc02e765039a06adfUL, 0xc03967cb19885922UL, 0x403d9f0e8ca23803UL},
    {0x403744d5e7864300UL, 0x40499e79d8409f45UL, 0x404c231859f99412UL},
    {0x3f59ade1ebe7b214UL, 0x3f6c6d49b60afba9UL, 0x3f6f312aeb6c2ab6UL},
    {0x405d984d64cec2b8UL, 0x4047ad0ab70bcefaUL, 0x405fdfed65177495UL},
    {0xc0048f29d7f0bf64UL, 0xc00770019f21cff1UL, 0x400f2d49d8b3c98eUL},
    {0xc01ba13f488e5743UL, 0xc028890b23c1fb92UL, 0x402c28462524b9c0UL},
    {0x3fec6f8a5bedf397UL, 0x3ff2aea8784d3aebUL, 0x3ff77a230cb78c25UL},
    {0x40713d269f6d6f9cUL, 0x406ee45dc9b9de87UL, 0x4077257e29ca8a3bUL},
    {0xd8c71b09d985ed90UL, 0xd8cac19d53719dd9UL, 0x58d1ad10f85f5586UL},
    {0xc5ed52f28e8d3342UL, 0xc5f1200ead5cb370UL, 0x45f68b5a8ddb5556UL},
    {0xabff429f075d2a22UL, 0xabf221853259e01fUL, 0x2c0211a035a80860UL},
    {0xdfca742826be74f3UL, 0xdfdcb3ca48c1d87dUL, 0x5fdf9a75d4b51eb0UL},
    {0x6c6a47a0ac3a7fa2UL, 0x6c640673c6d276c3UL, 0x6c70851c2a2e3b34UL},
    {0x2717c6071a8ca57dUL, 0x271012279e3c42d0UL, 0x271cb227da04e11dUL},
    {0x1142a6511cc0225dUL, 0x1152125022425ebdUL, 0x115455e4020215efUL},
    {0x627ce2a727e7c30aUL, 0x62671bb8ecb968d5UL, 0x627f1c48f3af20ccUL},
    {0x2e0c6b09335c6e0bUL, 0x2e1d19a3057d5e41UL, 0x2e203122efccc9e6UL},
    {0xc6e4d3c587747ac7UL, 0xc6e673a6582a1be8UL, 0x46ee9fd9e6699b62UL},
    {0x617c615818ea8c7aUL, 0x61837806acbd928bUL, 0x6188176663983308UL},
    {0xe826e89358de391UL, 0xe7fa101fa9e7d4bUL, 0xe88494fce3a4d74UL},
};
static const unsigned long cbrt_table[][2] = {
    {0x3f8f2319dde3c1b5UL, 0x3fcfb5b1f06683aaUL},
    {0xc0145840de0a5b65UL, 0xbffb84134eeb1caaUL},
    {0x3f7ac204ac241e1eUL, 0x3fc7ed9472391397UL},
    {0xc0841680dbbcf3ecUL, 0xc02142bcb0495678UL},
    {0xc07237c559dc3c8fUL, 0xc01a8584f5b1ab2fUL},
    {0x3f98664bec7788aaUL, 0x3fd26aa0f4d98ccaUL},
    {0x3f60096f00a8756eUL, 0x3fc0032462363f48UL},
    {0xc03e505f63880c10UL, 0xc008f1bbe5927d21UL},
    {0xbf7f0658c2d84a81UL, 0xbfc923431d9c0d64UL},
    {0x3f5e1b4d405a9b21UL, 0x3fbf5b236d3d81fcUL},
    {0x3f92578aeb87f195UL, 0x3fd0bed1dee653fbUL},
    {0xbfe5d06965fb8d68UL, 0xbfec29bb53085892UL},
    {0xbaa8656f2d7bf416UL, 0xbe2d3ba986f0cb59UL},
    {0xe7de1de3870b4251UL, 0xcd3f5c09521b333dUL},
    {0xf6ad302aa958dfedUL, 0xd22f08a9b9179bcdUL},
    {0xcb71aeeddfd41899UL, 0xc3c4d79d95fb106bUL},
    {0x1f958d2927626309UL, 0x3526434de4a14b93UL},
    {0xf606cf5ef0aef315UL, 0xd1f6b0293a798f21UL},
    {0x4dac50c926b65c59UL, 0x44835a720a905397UL},
    {0x752d50ace409068aUL, 0x51af142af2e455fcUL},
    {0xed5c15ffb1bc5100UL, 0xcf134d04080d1c5cUL},
    {0x72ad576505e894abUL, 0x50d8acb2d9111177UL},
    {0x4a73232752d13c1aUL, 0x4370fbe85ff6686dUL},
    {0x4d104c6e167becc2UL, 0x44501951e0da2cb6UL},
};
static const unsigned long expm1_table[][2] = {
    {0xbf3946fbb8d3efb9UL, 0xbf3945bc4aeb182bUL},
    {0x3f307160737a6f33UL, 0x3f3071e7a581c830UL},
    {0xbecc388a0f4faee7UL, 0xbecc3886f2e53964UL},
    {0xbec4415f9aac7592UL, 0xbec4415e0064e95bUL},
    {0xbdecd644b12edefbUL, 0xbdecd644b121e0b2UL},
    {0xbf16717cd45b341cUL, 0xbf16713dde587773UL},
    {0x3faf975ddad273c6UL, 0x3fb04b0a4e364976UL},
    {0xbf96b17fc41815d3UL, 0xbf9671993413f953UL},
    {0x3f9fd63bc2333df5UL, 0x3fa02b209f7b1ab9UL},
    {0x400bddf97589f015UL, 0x403f91df71ae5190UL},
    {0x404c87d374eeecf7UL, 0x4513ffa203699e70UL},
    {0x3fa04ec35bc16d15UL, 0x3fa091f5ac1b5bbeUL},
    {0x3fbacd892d0fb0f8UL, 0x3fbc419a93ec9461UL},
    {0x40301c84d994113cUL, 0x4162f23ce978ef4dUL},
    {0xbfc01854a564b608UL, 0xbfbe3f9c498e599aUL},
    {0x3fc26612ea7339f4UL, 0x3fc3c968045f17ddUL},
    {0xbf959abb616dbe9fUL, 0xbf9560cbd60f33b7UL},
    {0xbf9420aa4b24d27dUL, 0xbf93ee5af820595eUL},
    {0x3f961199da6b2343UL, 0x3f964eeb6024cf20UL},
    {0xc020bfc906b097f7UL, 0xbfeffe1c472fd739UL},
    {0x4043edb6db6db6dbUL, 0x4386a7753af285a0UL},
    {0x4044000000000000UL, 0x438a220d397972ebUL},
    {0x40862c6666666666UL, 0x7fe95b2f7ae71382UL},
    {0x40862c999999999aUL, 0x7fe9ff82b770fb6eUL},
};
static const unsigned long log1p_table[][2] = {
    {0x3fdc4c3b30798edeUL, 0x3fd76ec9d3122e4eUL}, /* these two need the rounding error of 1 + x */
    {0x3fe43b9bc6e65909UL, 0x3fdf5bc2b6a29916UL},
    {0xbdc7a6495825a0f0UL, 0xbdc7a6495827d03dUL},
    {0x3eb5ca9f55203be3UL, 0x3eb5ca9e67b10776UL},
    {0x3eed898c965aabfcUL, 0x3eed897ef4940819UL},
    {0xbdcf7a74467c0e41UL, 0xbdcf7a74467fed24UL},
    {0xbfa4faf6aa2622b9UL, 0xbfa56c1bd804cbdeUL},
    {0x3ee7d1bf24866e05UL, 0x3ee7d1b6471a0b4eUL},
    {0xbfe48142fbaf1631UL, 0xbff0618e781eaf94UL},
    {0xbfda7e70399ed50cUL, 0xbfe119a306b798c3UL},
    {0xbfe50e225dfda290UL, 0xbff12a7c6381723cUL},
    {0x3ff090aebd6ac68bUL, 0x3fe6bdae75363878UL},
    {0x401a12005b6cb199UL, 0x40002350ee9d8a30UL},
    {0x3fdbe51d3d28e91aUL, 0x3fd72721389be3c2UL},
    {0x3ffc2c08695e3e00UL, 0x3ff03f7f8154432fUL},
    {0x3fda86619d9ea9ffUL, 0x3fd631060d9fbc06UL},
    {0x3fc81c2c069aeac3UL, 0x3fc616e7870a1eb0UL},
    {0x400021bb9dd1d70fUL, 0x3ff1aa57cf69926dUL},
    {0xbfb1a17994abc00cUL, 0xbfb2446c427b08a5UL},
    {0xbfe0e8abe778cc97UL, 0xbfe80d58285879e6UL},
    {0xbfeffffffffe0000UL, 0xc038f40b5ed9812dUL},
    {0xbfefffffffff8000UL, 0xc03a56ef8ec924ccUL},
    {0xbfefffffffffe000UL, 0xc03bb9d3beb8c86bUL},
    {0x1537a02aa26ba64bUL, 0x1537a02aa26ba64bUL},
    {0x45bfb0e9b0654e0dUL, 0x40501cfdbbe7f912UL},
    {0x4dc2bbae3cedd79bUL, 0x40632afbc0f4ecf4UL},
};

static double value(unsigned long u) { double d; memcpy(&d, &u, 8); return d; }
static unsigned long bits(double d) { unsigned long u; memcpy(&u, &d, 8); return d != d ? 0x7ff8000000000000UL : u; }
static unsigned bitsf(float f) { unsigned u; memcpy(&u, &f, 4); return f != f ? 0x7fc00000u : u; }

static int rows, bad;
static void check(const char *name, int row, double got, unsigned long want) {
    long d = (long)(bits(got) - want);
    rows++;
    if (d < -1 || d > 1) { bad++; printf("%s row %d: %016lx, want %016lx\n", name, row, bits(got), want); }
}
static void special(const char *name, double x) {
    printf("%s %016lx: %016lx %016lx %016lx\n", name, bits(x), bits(cbrt(x)), bits(expm1(x)), bits(log1p(x)));
    printf("  %08x %08x %08x\n", bitsf(cbrtf((float)x)), bitsf(expm1f((float)x)), bitsf(log1pf((float)x)));
}

int main(void) {
    int i;
    for (i = 0; i < (int)(sizeof hypot_table / sizeof hypot_table[0]); i++) {
        const unsigned long *r = hypot_table[i];
        check("hypot", i, hypot(value(r[0]), value(r[1])), r[2]);
        check("hypot swapped", i, hypot(-value(r[1]), value(r[0])), r[2]);
    }
    for (i = 0; i < (int)(sizeof cbrt_table / sizeof cbrt_table[0]); i++) check("cbrt", i, cbrt(value(cbrt_table[i][0])), cbrt_table[i][1]);
    for (i = 0; i < (int)(sizeof expm1_table / sizeof expm1_table[0]); i++) check("expm1", i, expm1(value(expm1_table[i][0])), expm1_table[i][1]);
    for (i = 0; i < (int)(sizeof log1p_table / sizeof log1p_table[0]); i++) check("log1p", i, log1p(value(log1p_table[i][0])), log1p_table[i][1]);
    check("cbrt 27", 0, cbrt(27.0), bits(3.0));
    check("cbrt -8", 0, cbrt(-8.0), bits(-2.0));
    check("cbrt 0.125", 0, cbrt(0.125), bits(0.5));
    printf("rows %d bad %d\n", rows, bad);

    double inf = value(0x7ff0000000000000UL), nan = value(0x7ff8000000000000UL), tiny = value(1);
    special("zero", 0.0); special("minus zero", -0.0); special("inf", inf); special("minus inf", -inf);
    special("nan", nan); special("minus one", -1.0);
    printf("tiny %016lx %016lx %016lx\n", bits(expm1(tiny)), bits(log1p(-tiny)), bits(expm1(710.0)));
    printf("overflow %016lx %016lx %016lx %016lx\n", bits(expm1(1.1e308)), bits(expm1(value(0x7fefffffffffffffUL))),
           bits(expm1(value(0x40862e42fefa39efUL))), bits(expm1(value(0x40862e42fefa39f0UL))));
    printf("domain %016lx %016lx\n", bits(log1p(-2.0)), bits(expm1(-100.0)));
    printf("%016lx %016lx %016lx %016lx\n", bits(hypot(3, 4)), bits(hypot(inf, nan)), bits(hypot(nan, -inf)), bits(hypot(nan, 1)));
    printf("%016lx %016lx %016lx %016lx\n", bits(hypot(0.0, -0.0)), bits(hypot(tiny, 0.0)), bits(hypot(3 * tiny, 4 * tiny)), bits(hypot(1.7e308, 1.7e308)));
    printf("%08x %08x\n", bitsf(hypotf(3, 4)), bitsf(hypotf(3e38f, 3e38f)));
    double (*one)(double) = cbrt;
    double (*two)(double, double) = hypot;
    printf("pointers %g %g\n", one(64.0), two(5.0, 12.0));
    return bad != 0;
}
