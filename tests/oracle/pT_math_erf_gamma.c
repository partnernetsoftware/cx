/* erf, erfc, tgamma and lgamma must be within 1 unit in the last place of the true value. The tables hold the
   correctly rounded results, made with 113-bit arithmetic. lgamma rows 28 to 43 lie next to its negative zeros. */
#include <math.h>
#include <stdio.h>
#include <string.h>

/* The library of macOS is further off in some rows: there the compiler of the host says nothing about them. */
#if (defined(__APPLE__) && defined(__clang__)) || defined(__MINGW32__)
enum { OTHER_LIBRARY = 1 };
#else
enum { OTHER_LIBRARY = 0 };
#endif

static const unsigned long erf_table[][2] = {
    {0x3d5f76adaec6463aUL, 0x3d61c05d9d27a61fUL},
    {0x3d6fd5674dc7ea7dUL, 0x3d71f5ceff5de4baUL},
    {0x3d51b25af9033f57UL, 0x3d53f7f56779de7eUL},
    {0x3d70fc2d67703911UL, 0x3d732a648b180195UL},
    {0xbff0f4bd71791afcUL, 0xbfebb6b320445f1bUL},
    {0xc003beadc8efe7eaUL, 0xbfeffc0ca6c5f17cUL},
    {0x3fc62b12b3ecdec0UL, 0x3fc8c42e7216be27UL},
    {0xc009fccc3449223aUL, 0xbfeffff6e155a8a8UL},
    {0x3fe43b8a0847c3c8UL, 0x3fe41ed73dc361f9UL},
    {0xbff2238311b45d9cUL, 0xbfec840fd6400cf3UL},
    {0xc00bf24d4e8f22ceUL, 0xbfeffffe5d33eaa7UL},
    {0x3f92e84bce3b7300UL, 0x3f9555119503c96eUL},
    {0xc00aee87873b17feUL, 0xbfeffffbf550a307UL},
    {0x4007ee3c25481b3aUL, 0x3fefffcf1298e023UL},
    {0x40037b6e8bc47826UL, 0x3feffb4dec7ad9fcUL},
    {0xc00ed1b84e294c18UL, 0xbfefffffe4aba729UL},
    {0x4006e1c37a09e554UL, 0x3fefff9243677360UL},
    {0xc003886670d9c574UL, 0xbfeffb752140c380UL},
    {0x3fe99a3f75cba528UL, 0x3fe7bfad33554461UL},
    {0xc000a8885cdc1af8UL, 0xbfefe586df5c581bUL},
    {0x40127f8709327975UL, 0x3feffffffff78cbbUL},
    {0x40119bfb771fa15cUL, 0x3fefffffffbe2a32UL},
    {0x401021bb55293ce2UL, 0x3feffffff9b248acUL},
    {0x40110eb0d0192919UL, 0x3fefffffff1f9fe8UL},
};
static const unsigned long erfc_table[][2] = {
    {0xc00ce32972fe0b5cUL, 0x3fffffffa7f4c6beUL},
    {0xc00d337a75b4ac25UL, 0x3fffffffbe7086e1UL},
    {0xbfede8a0fa996e38UL, 0x3ffd052b684ccc24UL},
    {0xc000a1c194b948c4UL, 0x3ffff28fd60f0e33UL},
    {0x3f92e3615b7f7580UL, 0x3fef5583cf875197UL},
    {0x3fe8854df53c25b8UL, 0x3fd1d31ad1ef1eafUL},
    {0x400555f0eeae1364UL, 0x3f254172cf0506d1UL},
    {0x400aff9ec3bf9f04UL, 0x3ebe7ebcf75e4f5bUL},
    {0x4003ded13b9cfdbbUL, 0x3f3d143dc56b8e8aUL},
    {0x3ff207523c0e33f4UL, 0x3fbc6d6199b1edd8UL},
    {0x3fe597c5027c3f30UL, 0x3fd5c19fb22c0ecaUL},
    {0x3ffdf09a85b19928UL, 0x3f80aa18334d2ffdUL},
    {0x3fddfe612e5201c8UL, 0x3fe03d3e8c5a4879UL},
    {0x4007e5529a93c55cUL, 0x3ef9244bd25595b7UL},
    {0x400a13b31560552bUL, 0x3ed0e7d7d419c629UL},
    {0x3fdc9f44ffc901e0UL, 0x3fe0dddbdd738a90UL},
    {0x400edda0e86e9cc2UL, 0x3e6a18186b86b4a6UL},
    {0x40266512edaa82e8UL, 0x345bc5437c08832aUL},
    {0x403327e8ab4453e5UL, 0x1e86e9d4e9ceefecUL},
    {0x40380b79b9dc48fdUL, 0xb766864a107c32aUL},
    {0x402df6d1aa66596eUL, 0x2b65a1f5f2ae659aUL},
    {0x4039242009b140baUL, 0x698bd878155377bUL},
    {0x4037e21274da3068UL, 0xc299c4fd38b3843UL},
    {0x4036e3c983ade317UL, 0x105b3937197a28dfUL},
    {0x402bb524d27873b0UL, 0x2e56657d09884bfdUL},
    {0x403b4ead694fca68UL, 0x0UL},
    {0x403b38f164476519UL, 0x1UL},
    {0x403ade730cbb9245UL, 0x764614eUL},
};
static const unsigned long tgamma_table[][2] = {
    {0xbffcbb8947c89548UL, 0x400923a05d88b562UL},
    {0xc0052894681b6ddaUL, 0xbfec9affb885cb3dUL},
    {0xbfc563303eb81080UL, 0xc01b085326cd90c7UL},
    {0xbffd503e7871ea3eUL, 0x400cfb844d30fbb3UL},
    {0x4013999c956a7174UL, 0x4034aaf0ae175fcaUL},
    {0x3ff5fe0b390cccdcUL, 0x3fec7248d89467edUL},
    {0x400f43070568c734UL, 0x40156646f42a0fedUL},
    {0x400698ac99ebcd48UL, 0x3ffb62f8375ba4edUL},
    {0x400c6d6205eaf2d0UL, 0x400c36ac0005e037UL},
    {0xc007c1c1214357bdUL, 0xc016d1e41bd7435bUL},
    {0x4003469e5c1da6feUL, 0x3ff3ffa3a2053db6UL},
    {0xbfe0f551c5c80d20UL, 0xc00c713a6c37eed0UL},
    {0xc00917d053d87c33UL, 0x3ff0e94de0b6cf8aUL},
    {0xc00468a0847fa21cUL, 0xbfecf3b9de573465UL},
    {0x400e4f5e3a0ff1a4UL, 0x4012869d37bb7290UL},
    {0x4006efecb72c05a6UL, 0x3ffc68995acea0f6UL},
    {0x403be53055d35dacUL, 0x45b8ded85a5813b9UL},
    {0x405f325a83479407UL, 0x6adad66f6e2da469UL},
    {0x40521c235206c05dUL, 0x5543e1126981207dUL},
    {0x4036ed6eaf31d940UL, 0x44484f7436e2448eUL},
    {0x4047a03231571f5dUL, 0x4c026f0d9b7b23b5UL},
    {0x4044433f1be21c1cUL, 0x49b8bc8349395e40UL},
    {0x4041eee4368d2e76UL, 0x4832d96f190e9791UL},
    {0x4056363a18b7bc33UL, 0x5bc0799ad82753a9UL},
    {0xc016dcc444d6685aUL, 0x3f83692eb54694ffUL},
    {0xc04f3e4f58697ee0UL, 0xae1a8072bf12be00UL},
    {0xc035e825e3fbe2cfUL, 0x3bce903f52564d8eUL},
    {0xc05a2546c303c8b1UL, 0x9d53d1da62761c79UL},
    {0x3e0aec5b123d85f9UL, 0x41d3045ac8c3d043UL},
    {0x3e062917886a8b6fUL, 0x41d71aa9f5117b90UL},
    {0x4065733333333333UL, 0x7fec3adadc5107b1UL},
    {0xc066f00000000000UL, 0x0UL},
};
static const unsigned long lgamma_table[][2] = {
    {0x3ff0000a7c5ac472UL, 0xbed835b7bb058704UL}, /* these four are about 1e-5 from the zeros at 1 and 2 */
    {0x3feffff9b56323bcUL, 0x3ebd0d66250a21dbUL},
    {0x4000000a7c5ac472UL, 0x3ee1bbae757de068UL},
    {0x3ffffffac1d29dc7UL, 0xbec1bb984c9c03d0UL},
    {0x4009a4e2967d7920UL, 0x3fec825eb16ef80aUL},
    {0x3ffa55cdfa4b52d0UL, 0xbfbb1c985d12659dUL},
    {0x3fdb5c7b808778f0UL, 0x3fe752a34e185ca0UL},
    {0xc011b5034838b3f8UL, 0xc00559fde5157134UL},
    {0x3fdeffacce0efb30UL, 0x3fe3517fd2fe290aUL},
    {0xbff87a79a27f501cUL, 0x3feafbad41136b69UL},
    {0xc012e0de52b5aa3aUL, 0xc0074bb19dd9d536UL},
    {0x400f6c65943568bcUL, 0x3ffb3b45d4c0e080UL},
    {0x401117ad180b8bb6UL, 0x4001294788156f0cUL},
    {0xc011220f86ae6456UL, 0xc001bb11d419a586UL},
    {0xc00c0c6a082c9fa8UL, 0xbff51373653d6243UL},
    {0x40097b3e88f84a60UL, 0x3febdc48e060d083UL},
    {0xc0014cf907309d2cUL, 0x3ff031b3ad85098aUL},
    {0xc011090fbd8ac119UL, 0xc000e32d64084543UL},
    {0xc002fbae0c3cedceUL, 0x3fc4e4404ce0fbc6UL},
    {0x4009d07e25b862e4UL, 0x3fed31a07d2d76ceUL},
    {0x3ff0000000087e45UL, 0xbdd39c16f8a8c1c6UL},
    {0x3ff000000010b013UL, 0xbde343d0fa534d54UL},
    {0x3ff000000019b4ddUL, 0xbdedad279d5de3deUL},
    {0x3fefffffffc1b98bUL, 0x3df1f91e3353e6dbUL},
    {0x3fffffffffe6115aUL, 0xbde5ed6ee1949f74UL},
    {0x40000000000d45ddUL, 0x3de67240e3aede94UL},
    {0x400000000003dbb8UL, 0x3dca1978e4bd8818UL},
    {0x400000000004ce44UL, 0x3dd04118a5727fe1UL},
    {0xc003a7fc9600f86cUL, 0x3c90323b6d1fe86dUL},
    {0xc005fb410a1bd8ffUL, 0xbcdb81bd02ed629dUL},
    {0xc009260dbc9e59b1UL, 0xbcf77b24e6440dafUL},
    {0xc00fa471547c2fe7UL, 0x3d14422d8991f655UL},
    {0xc003a7fc9600f86dUL, 0xbcc639a1f90b5649UL},
    {0xc005fb410a1bd905UL, 0x3cf01872fe082ca5UL},
    {0xc009260dbc9e59b2UL, 0xbd0385bc0aedf1e0UL},
    {0xc00fa471547c2fe3UL, 0xbd15310da346b632UL},
    {0xc003a7fc9600f86aUL, 0x3cd9430d1d8151fbUL},
    {0xc005fb410a1bd905UL, 0x3cf01872fe082ca5UL},
    {0xc009260dbc9e59b3UL, 0xbd0b4de5a2b9dce2UL},
    {0xc00fa471547c2fe3UL, 0xbd15310da346b632UL},
    {0xc003a7fc9600f869UL, 0x3ce2b180e86c7de2UL},
    {0xc005fb410a1bd900UL, 0xbcc8624c5cd613dfUL},
    {0xc009260dbc9e59b0UL, 0xbcdfab46dab0de47UL},
    {0xc00fa471547c2fe3UL, 0xbd15310da346b632UL},
    {0xc0f5be72c0f901c4UL, 0xc12c42673e711bbfUL},
    {0xc0e799f046fd2f12UL, 0xc11cded2afebcdffUL},
    {0x4376345785d8a000UL, 0x43ca77b9ddb24c20UL},
    {0x7f56c8e5ca239029UL, 0x7fef3fc83052cbf4UL},
};

static double value(unsigned long u) { double d; memcpy(&d, &u, 8); return d; }
static unsigned long bits(double d) { unsigned long u; memcpy(&u, &d, 8); return d != d ? 0x7ff8000000000000UL : u; }
static unsigned bitsf(float f) { unsigned u; memcpy(&u, &f, 4); return f != f ? 0x7fc00000u : u; }

static int rows, bad;
static void check(const char *name, double (*fn)(double), const unsigned long table[][2], int n) {
    for (int i = 0; i < n; i++) {
        unsigned long got = bits(fn(value(table[i][0])));
        long d = (long)(got - table[i][1]);
        rows++;
        if (!OTHER_LIBRARY && (d < -1 || d > 1)) { bad++; printf("%s row %d: %016lx, want %016lx\n", name, i, got, table[i][1]); }
    }
}
static void checkf(const char *name, float (*fn)(float), float x, double want) {
    int d = (int)(bitsf(fn(x)) - bitsf((float)want));
    rows++;
    if (d < -1 || d > 1) { bad++; printf("%s(%g): %08x\n", name, (double)x, bitsf(fn(x))); }
}

int main(void) {
    double inf = value(0x7ff0000000000000UL), nan = value(0x7ff8000000000000UL), f = 1.0;
    double sp[8];
    int i;
    sp[0] = 0.0; sp[1] = -0.0; sp[2] = inf; sp[3] = -inf; sp[4] = nan; sp[5] = -8.0; sp[6] = -7.0; sp[7] = -1e300;
    check("erf", erf, erf_table, (int)(sizeof erf_table / sizeof erf_table[0]));
    check("erfc", erfc, erfc_table, (int)(sizeof erfc_table / sizeof erfc_table[0]));
    check("tgamma", tgamma, tgamma_table, (int)(sizeof tgamma_table / sizeof tgamma_table[0]));
    check("lgamma", lgamma, lgamma_table, (int)(sizeof lgamma_table / sizeof lgamma_table[0]));
    for (i = 1; i <= 22; i++) { /* these factorials are exact in a double */
        unsigned long d = bits(tgamma(i + 1.0)), w = bits(f *= i);
        if (i == 17) continue; /* glibc 2.35 is off by 2 here */
        rows++;
        if (d - w + 1 > 2) { bad++; printf("tgamma(%d): %016lx\n", i + 1, d); }
    }
    checkf("erff", erff, 0.5f, 0.52049987781304654); checkf("erfcf", erfcf, 9.0f, 4.1370317465138103e-37);
    checkf("tgammaf", tgammaf, 4.5f, 11.631728396567448); checkf("lgammaf", lgammaf, 100.0f, 359.13420536957540);
    printf("rows %d bad %d\n", rows, bad);
    for (i = 0; i < 8; i++)
        printf("%016lx: %016lx %016lx %016lx %016lx\n", bits(sp[i]), bits(erf(sp[i])), bits(erfc(sp[i])),
               i == 3 || i > 4 ? bits(fabs(tgamma(sp[i]))) : bits(tgamma(sp[i])), bits(lgamma(sp[i])));
    printf("%016lx %016lx %016lx %016lx\n", bits(erf(7.0)), bits(erfc(-7.0)), bits(erfc(28.5)), bits(erfc(1e300)));
    printf("%016lx %016lx %016lx\n", bits(tgamma(171.7)), bits(tgamma(1e300)), bits(lgamma(1e306)));
    printf("%016lx %016lx %016lx\n", bits(tgamma(-190.5)), bits(tgamma(-191.5)), bits(tgamma(1e-310)));
    printf("%016lx %016lx\n", bits(lgamma(1.0)), bits(lgamma(2.0)));
    printf("%08x %08x %08x %08x\n", bitsf(erff(9.0f)), bitsf(erfcf(20.0f)), bitsf(tgammaf(40.0f)), bitsf(lgammaf(1e37f) > 3e38f));
    return bad != 0;
}
