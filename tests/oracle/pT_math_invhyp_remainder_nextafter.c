/* asinh, acosh and atanh must be within 1 unit in the last place of the true value; the tables hold the correctly
   rounded results, made with 113-bit arithmetic. remainder, remquo and nextafter are exact and compared bit for bit
   with the host libm. */
#include <math.h>
#include <stdio.h>
#include <string.h>

/* The library of macOS is further off in some rows: there the compiler of the host says nothing about them. */
#if (defined(__APPLE__) && defined(__clang__)) || defined(__MINGW32__)
enum { OTHER_LIBRARY = 1 };
#else
enum { OTHER_LIBRARY = 0 };
#endif

static const unsigned long asinh_table[][2] = {
    {0x4026bfdeb72164f0UL, 0x400903026c2be25eUL},
    {0x3fc1563843c11990UL, 0x3fc148c2bfe3c955UL},
    {0x3fc6851d0dca092aUL, 0x3fc667c7348486afUL},
    {0xbfeac4acfb37b0cdUL, 0xbfe8597bc94ca68cUL},
    {0xc00b8a0847c3c916UL, 0xbfff3246d4b5fc82UL},
    {0x3ff6cac5c374c811UL, 0x3ff26f2dbc29ad4cUL},
    {0x4025e1e313a00a97UL, 0x4008b3bd33e94282UL},
    {0xbfcdba2f11e09ce6UL, 0xbfcd77616fa61472UL},
    {0xbfe70de827955607UL, 0xbfe56b365b1bd0a1UL},
    {0xc02a3f75cba5283fUL, 0xc00a26fb4980225dUL},
    {0x3fd0e1264f2e9e35UL, 0x3fd0b08f30076c1eUL},
    {0x3fd76aa5279c560dUL, 0x3fd6ec5cb3d15046UL},
    {0xc070dd0ff591ef95UL, 0xc01929dfadb744eaUL},
    {0x4020d6a3773da3b6UL, 0x40069e0c8227aebdUL},
    {0x40fe3615b7f75f4bUL, 0x4028d697fd8883b1UL},
    {0xc00f8775709b21efUL, 0xc000a4880f133f8bUL},
    {0xc0d689dce7edd9bbUL, 0xc0257accfb8a33bcUL},
    {0x40c62e8ad3ad2babUL, 0x40240fbdb446633eUL},
    {0x3f726a16c664a66fUL, 0x3f726a12b5b5f206UL},
    {0xbf0a94d49e2ae5efUL, 0xbf0a94d49df9fce2UL},
    {0x41cd34ce80000000UL, 0x4035656e09f4995dUL},
    {0x41cd8119c0000000UL, 0x40356807627c038dUL},
    {0x41cdcd6500000000UL, 0x40356a9a0b23d188UL},
    {0x41ce19b040000000UL, 0x40356d2625fd6aceUL},
    {0x111f44ffc901e385UL, 0x111f44ffc901e385UL},
    {0x148da0fe243cb737UL, 0x148da0fe243cb737UL},
    {0xcc6cf1d1ece9a1b5UL, 0xc061671c84f8c66dUL},
    {0xd490b2822434a19cUL, 0xc06caf2e146b53afUL},
};
static const unsigned long acosh_table[][2] = {
    {0x4002d70a3d70a3d7UL, 0x3ff804facb262d0fUL},
    {0x3ff392f1a9fbe76cUL, 0x3fe5025cd05d962eUL},
    {0x3ff051ba5e353f7dUL, 0x3fc987146c94f0ebUL},
    {0x3ff008c6a7ef9db2UL, 0x3fb0c14b195339aaUL},
    {0x3ff00143126e978dUL, 0x3f996b30959f4d06UL},
    {0x3ff0002926e978d5UL, 0x3f8224eda33e9c12UL},
    {0x3ff0000675c28f5cUL, 0x3f6cc168ded56b94UL},
    {0x3ff00000e5c28f5cUL, 0x3f556fb8f6de70e5UL},
    {0x40109ad2d8116984UL, 0x4000d04d1d407bf2UL},
    {0x400008fa70a3e7b8UL, 0x3ff51c9c9572cabfUL},
    {0x40217a8fdfaedbbdUL, 0x4006dc902d13f0aeUL},
    {0x40053164610d3b64UL, 0x3ffa132b6eee4407UL},
    {0x403078e41661285cUL, 0x400bf3821901c579UL},
    {0x400098c59a2fd45cUL, 0x3ff5be6f7a66ee3bUL},
    {0x3ff58a2c2337b853UL, 0x3fe9ea293e0a0871UL},
    {0x40280a53d4292fecUL, 0x40096c8a7d4f2563UL},
    {0x400783ff50158ee2UL, 0x3ffbdb8483361fd7UL},
    {0x3ff2f5613aed46fcUL, 0x3fe32c0380dec4baUL},
    {0x3ff7f5ecbeb1d761UL, 0x3feeba1ff1eaa226UL},
    {0x3ff1b64fecf3658bUL, 0x3fdd5998296516aeUL},
    {0x41cd34ce80000000UL, 0x4035656e09f4995dUL},
    {0x41cd8119c0000000UL, 0x40356807627c038dUL},
    {0x41cdcd6500000000UL, 0x40356a9a0b23d188UL},
    {0x41ce19b040000000UL, 0x40356d2625fd6aceUL},
    {0x47e2e32a121e18ceUL, 0x405638e12bc0ca68UL},
    {0x6415a3c8cde63f5eUL, 0x40791a25874d8a87UL},
    {0x493e11da44825d98UL, 0x4059fa3b2736c88fUL},
    {0x4eb934dc87f8fcb0UL, 0x4064975f64708a25UL},
};
static const unsigned long atanh_table[][2] = {
    {0x3fbd23f4ff0cb52bUL, 0x3fbd446e15eaee18UL}, /* these two need the rounding error of the quotient */
    {0x3fdd3375eaadaa33UL, 0x3fdf86844f01a01aUL},
    {0xbfd96a2c09e3ac48UL, 0xbfdae4ae00c58bb7UL},
    {0xbfbab8a42371c9fbUL, 0xbfbad1a5ecd92b50UL},
    {0x3fcb82f7083a6b60UL, 0x3fcbf2872922bfa8UL},
    {0xbfb40f0ec0c4237eUL, 0xbfb4199af85f6c9aUL},
    {0xbfde3347970aca0dUL, 0xbfe06648ebd8cdeeUL},
    {0x3fe331bd49825d68UL, 0x3fe62bfadad3e4b2UL},
    {0xbfd28acaa5a73d44UL, 0xbfd316b8e2eaa584UL},
    {0x3fb9309182272c00UL, 0x3fb945807c32a936UL},
    {0x3fd38799547433e0UL, 0x3fd42c12f55fc2aaUL},
    {0xbfba2b54e905dbe4UL, 0xbfba42d07b9ab4c3UL},
    {0xbfb43bbfda2c5806UL, 0xbfb446935dcbbcf0UL},
    {0xbfe92f92508e7848UL, 0xbff104b687595b29UL},
    {0x3fdd87fdfb7c57a7UL, 0x3fdff197ab04010aUL},
    {0xbfc2c977941a0515UL, 0xbfc2ec74cffa4151UL},
    {0x3fdcfbd1fdb7f730UL, 0x3fdf4062856f82f2UL},
    {0xbfc83ee30f2a6afaUL, 0xbfc88ac2c0101678UL},
    {0xbfecdd682b7681c8UL, 0xbff7ba56bfced5b6UL},
    {0xbfd2cd7af3ec7d4dUL, 0xbfd35f9daa7cdd44UL},
    {0x3fd32d11d595ed17UL, 0x3fd3c86ef2ec88d5UL},
    {0x3fb709803dcc780cUL, 0x3fb7197f7d2dce0dUL},
    {0x3fef000000000000UL, 0x40009291e8e3181bUL},
    {0x3feff80000000000UL, 0x400e7f1c169764eeUL},
    {0x3fefffc000000000UL, 0x40162e40fef939efUL},
    {0x3feffffe00000000UL, 0x401d1cb7dea86bcaUL},
    {0xbef5917ca94bd222UL, 0xbef5917ca958e29aUL},
    {0x3e0994e23de6f561UL, 0x3e0994e23de6f561UL},
    {0xbe2a68b4a89a12b4UL, 0xbe2a68b4a89a12b4UL},
    {0xbed2cc3e665d2a3cUL, 0xbed2cc3e665db49eUL},
};

static unsigned long state = 88172645463325252UL;
static unsigned long next(void) {
    state ^= state << 13; state ^= state >> 7; state ^= state << 17;
    return state * 2685821657736338717UL;
}
static double value(unsigned long u) { double d; memcpy(&d, &u, 8); return d; }
static unsigned long bits(double d) { unsigned long u; memcpy(&u, &d, 8); return d != d ? 0x7ff8000000000000UL : u; }
static float valuef(unsigned u) { float f; memcpy(&f, &u, 4); return f; }
static unsigned bitsf(float f) { unsigned u; memcpy(&u, &f, 4); return f != f ? 0x7fc00000u : u; }

static int rows, bad;
static void check(const char *name, double (*fn)(double), const unsigned long table[][2], int n) {
    for (int i = 0; i < n; i++) {
        unsigned long got = bits(fn(value(table[i][0])));
        long d = (long)(got - table[i][1]);
        rows++;
        if (!OTHER_LIBRARY && (d < -1 || d > 1)) { bad++; printf("%s row %d: %016lx, want %016lx\n", name, i, got, table[i][1]); }
        if (fn(-value(table[i][0])) != -fn(value(table[i][0])) && fn != acosh) { bad++; printf("%s row %d: not odd\n", name, i); }
    }
}
/* the bits of the quotient that C defines, with the sign */
static int low(int q) { return q < 0 ? -(-q & 7) : q & 7; }

int main(void) {
    static const double sp[] = {0.0, -0.0, 1.0, -1.0, 1.5, 2.0, 2.5, -3.0, 5.0, 7.0, 1e-310, -1e-310, 1.79e308, -1.7e308, 9e307,
                                2.1e307, 4.2e307, 8.5e307};
    double inf = value(0x7ff0000000000000UL), nan = value(0x7ff8000000000000UL), v[21];
    int i, j, q;
    for (i = 0; i < 18; i++) v[i] = sp[i];
    v[18] = inf; v[19] = -inf; v[20] = nan;
    check("asinh", asinh, asinh_table, (int)(sizeof asinh_table / sizeof asinh_table[0]));
    check("acosh", acosh, acosh_table, (int)(sizeof acosh_table / sizeof acosh_table[0]));
    check("atanh", atanh, atanh_table, (int)(sizeof atanh_table / sizeof atanh_table[0]));
    printf("rows %d bad %d\n", rows, bad);
    for (i = 0; i < 21; i++) if (v[i] == 0.0 || v[i] != v[i] || v[i] - v[i] != 0.0 || v[i] == 1.0 || v[i] == -1.0)
        printf("special %016lx: %016lx %016lx %016lx %08x %08x %08x\n", bits(v[i]),
               v[i] == 1.0 || v[i] == -1.0 ? 0UL : bits(asinh(v[i])), bits(acosh(v[i])), bits(atanh(v[i])),
               bitsf(asinhf((float)v[i])), bitsf(acoshf((float)v[i])), bitsf(atanhf((float)v[i])));
    for (i = 0; i < 21; i++) for (j = 0; j < 21; j++) {
        double r = remquo(v[i], v[j], &q);
        printf("%d %d: %016lx %d %016lx %016lx %08x\n", i, j, bits(r), r != r || v[j] - v[j] != 0.0 ? 0 : low(q),
               bits(remainder(v[i], v[j])), bits(nextafter(v[i], v[j])), bitsf(nextafterf((float)v[i], (float)v[j])));
    }
    unsigned long sum = 0;
    for (i = 0; i < 100000; i++) {
        double x = value((next() & 0x800fffffffffffffUL) | (1023 - 30 + next() % 60) << 52);
        double y = i % 4 ? value((next() & 0x800fffffffffffffUL) | (1023 - 10 + next() % 20) << 52) : x / (double)(1 + next() % 9);
        float f = valuef(((unsigned)next() & 0x807fffffu) | (unsigned)(107 + next() % 40) << 23), g = (float)y;
        double r = remquo(x, y, &q);
        sum = (sum + bits(r)) * 1099511628211UL + (unsigned long)(low(q) + 8);
        sum = (sum + bits(remainder(x, y))) * 1099511628211UL + bits(nextafter(x, y));
        float s = remquof(f, g, &q);
        sum = (sum + bitsf(s)) * 1099511628211UL + (unsigned long)(low(q) + 8);
        sum = (sum + bitsf(remainderf(f, g))) * 1099511628211UL + bitsf(nextafterf(f, g));
        if (i % 20000 == 19999) printf("%d %016lx\n", i + 1, sum);
    }
    return bad != 0;
}
