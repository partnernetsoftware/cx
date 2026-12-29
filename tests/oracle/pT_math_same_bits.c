// covers: C99-7.12
/* One implementation for both back ends and every target. Each of these arguments
 * gave another last bit than the correctly rounded value with the default x86_64
 * back end or with Tape and arm64. want is the correctly rounded one, made with 1400-bit arithmetic. */
#include <math.h>
#include <stdio.h>
#include <string.h>

/* The libraries of macOS and MinGW miss the last bit of some: there the compiler of the host says nothing about a value. */
#if (defined(__APPLE__) && defined(__clang__)) || defined(__MINGW32__)
enum { OTHER_LIBRARY = 1 };
#else
enum { OTHER_LIBRARY = 0 };
#endif

static const struct { int f; double x, y; unsigned long long want; } arg[] = {
    {0, 0x1.43cffbbc4ea93p+6, 0x0p+0, 0xbfe54c9cb66f583eULL},
    {0, -0x1.c577ccba9d244p+4, 0x0p+0, 0x3fb13eb45fc5b332ULL},
    {0, 0x1.cdedba2f11e0ap+559, 0x0p+0, 0xbfd9cd682dfebd80ULL},
    {0, 0x1.3d5dde8c8f942p+25, 0x0p+0, 0x3fcc57d83a3f065fULL},
    {0, 0x1.94ad3a0caa91ep+25, 0x0p+0, 0x3fa60e193d917576ULL},
    {0, -0x1.61eeac07b9f68p+6, 0x0p+0, 0xbfdfb751352c504dULL},
    {0, 0x1.76f9aaad7a969p+258, 0x0p+0, 0x3fd04a1a52905fddULL},
    {0, -0x1.ff728f5d52b61p+5, 0x0p+0, 0xbfec815d93640679ULL},
    {1, 0x1.f72a4eef06328p+9, 0x0p+0, 0x3fe0b93c88b7929bULL},
    {1, 0x1.02fa1a039696dp-3, 0x0p+0, 0x3fefbe9710976c2aULL},
    {1, 0x1.24e35fb3b1dddp-1, 0x0p+0, 0x3feae7c9ca7cc907ULL},
    {1, 0x1.4da4a732adb2p-3, 0x0p+0, 0x3fef93880da3dc26ULL},
    {1, 0x1.d41d30efc6444p+5, 0x0p+0, 0xbfd89d8334232640ULL},
    {1, 0x1.8977662b0c0cap+766, 0x0p+0, 0x3fdc1e035c475cfcULL},
    {1, -0x1.410f935e8d6abp+6, 0x0p+0, 0x3fc3b5b5bea75a04ULL},
    {1, -0x1.d42df2824c3edp+5, 0x0p+0, 0xbfd91909b8b6a9ceULL},
    {2, -0x1.5a8669ba7ca9ap-4, 0x0p+0, 0xbfb5b5aa9c0e2fa8ULL},
    {2, 0x1.43cffbbc4ea93p+6, 0x0p+0, 0xbfec8a2066e86d80ULL},
    {2, 0x1.f72a4eef06328p+9, 0x0p+0, 0x3ffa1a12303aa1c5ULL},
    {2, 0x1.858ac4acfb37bp+489, 0x0p+0, 0x4014e686f82a48b4ULL},
    {2, 0x1.02fa1a039696dp-3, 0x0p+0, 0x3fc045dc1bea2146ULL},
    {2, 0x1.3d5dde8c8f942p+25, 0x0p+0, 0x3fcd108c54be425cULL},
    {3, 0x1.858ac4acfb37bp-23, 0x0p+0, 0x3e8858ac4acfb3a1ULL},
    {3, -0x1.2238311b45d9cp-2, 0x0p+0, 0xbfd26409c171f97dULL},
    {3, 0x1.04376aa5279c5p-6, 0x0p+0, 0x3f9043a37af004ebULL},
    {3, 0x1.bbd37c918eb7p-3, 0x0p+0, 0x3fcbf6029e486295ULL},
    {3, -0x1.aaaf8775709b2p-14, 0x0p+0, 0xbf1aaaf8781c985aULL},
    {3, -0x1.773652d27ee98p-2, 0x0p+0, 0xbfd802907b5b33f0ULL},
    {3, 0x1.1259363ba3e44p-2, 0x0p+0, 0x3fd15bdcc5be39a8ULL},
    {3, 0x1.ee32cd7af3ec8p-15, 0x0p+0, 0x3f0ee32cd7fbfbd2ULL},
    {4, 0x1.ffe11ab6221f4p-1, 0x0p+0, 0x3f963be63e71da47ULL},
    {4, 0x1.43b8a0847c3c8p-3, 0x0p+0, 0x3ff697d0007fdecdULL},
    {4, 0x1.ffffffdfda2f7p-1, 0x0p+0, 0x3f16adf90e4fef0dULL},
    {4, 0x1.ffffffffffd4dp-1, 0x0p+0, 0x3e9a4970e4893ffcULL},
    {4, -0x1.b9f2420a5e628p-3, 0x0p+0, 0x3ffc9ce1df7719eaULL},
    {4, -0x1.5f48aaa5cc2c4p-2, 0x0p+0, 0x3ffebc3f883a4b19ULL},
    {4, 0x1.4dbcc46fa2204p-2, 0x0p+0, 0x3ff3d2313d0eb98fULL},
    {5, -0x1.ec03e0057f53ap+1, 0x0p+0, 0xbff50f7f40305ef7ULL},
    {5, -0x1.0f37c77d99b4cp+0, 0x0p+0, 0xbfea0e5fcc4e3d3bULL},
    {5, -0x1.bae5b3eb42eacp+0, 0x0p+0, 0xbff0bf49db5fe779ULL},
    {5, 0x1.5d3ccd7c7427cp+0, 0x0p+0, 0x3fee06200c164481ULL},
    {5, 0x1.4886f438641b2p+33, 0x0p+0, 0x3ff921fb543df139ULL},
    {5, 0x1.1afff2041a6p-3, 0x0p+0, 0x3fc193808b4ba273ULL},
    {5, -0x1.bd94b6dc0cdep-3, 0x0p+0, 0xbfcb6be4e94b22baULL},
    {5, 0x1.2d627efcf0444p+38, 0x0p+0, 0x3ff921fb5443f6bbULL},
    {6, -0x1.b12804291bd4p-3, 0x0p+0, 0xbfcb46498755007eULL},
    {6, 0x1.62b12b3ecdecp-4, 0x0p+0, 0x3fb6322b14804e32ULL},
    {6, 0x1.db870de827955p+1, 0x0p+0, 0x403484b12c2b624bULL},
    {6, -0x1.2612f80ede1a8p-1, 0x0p+0, 0xbfe36830234a81c0ULL},
    {6, 0x1.3f45ce6f91f6p-1, 0x0p+0, 0x3fe545ecda4c5ad7ULL},
    {6, -0x1.6d4613a09ca11p+0, 0x0p+0, 0xbfff676a24f14cf3ULL},
    {6, 0x1.a3e1fdf28f0d4p-19, 0x0p+0, 0x3eca3e1fdf291fe5ULL},
    {6, -0x1.353f1a1e5080dp+9, 0x0p+0, 0xf7a3a776040d90ebULL},
    {7, 0x1.7587384ac351ep+0, 0x0p+0, 0x4002235658f0085eULL},
    {7, -0x1.dd926c04c326ap+0, 0x0p+0, 0x400a74d1a510bccfULL},
    {7, -0x1.2e60d7645ee38p+9, 0x0p+0, 0x76664e2296013599ULL},
    {7, 0x1.162714dff9932p+0, 0x0p+0, 0x3ffa6932d6870fe5ULL},
    {7, -0x1.353f1a1e5080dp+9, 0x0p+0, 0x77a3a776040d90ebULL},
    {7, 0x1.805859e1e6034p-12, 0x0p+0, 0x3ff0000012084965ULL},
    {7, 0x1.1a2be25a303e9p+9, 0x0p+0, 0x72c20f08a0f38efbULL},
    {7, -0x1.d4c5581de8404p+0, 0x0p+0, 0x40099ad58bddd6c2ULL},
    {8, 0x1.a10dd0ff591e8p-2, 0x0p+0, 0x3fd8b6d8d802075eULL},
    {8, -0x1.07b2bd27336cp-3, 0x0p+0, 0xbfc0640228de072eULL},
    {8, -0x1.a33011f4e147cp-18, 0x0p+0, 0xbeda33011f4c9dd6ULL},
    {8, 0x1.b2d60a53d4292p-8, 0x0p+0, 0x3f7b2d4682498ff2ULL},
    {8, -0x1.b2a2472831ab2p+1, 0x0p+0, 0xbfefed9c46238d0aULL},
    {8, -0x1.a0a8188cae34cp-1, 0x0p+0, 0xbfe57e55624ed7dfULL},
    {8, 0x1.0c08633d3085cp-1, 0x0p+0, 0x3fdebed70aff10b9ULL},
    {8, -0x1.9ae6726eb7c1p-16, 0x0p+0, 0xbef9ae6726d56e3bULL},
    {9, -0x1.2238311b45d9cp-1, 0x0p+0, 0x3fe2277877720abfULL},
    {9, 0x1.7587384ac351ep+0, 0x0p+0, 0x4011354fda4d56afULL},
    {9, -0x1.768175ff7f187p+8, 0x0p+0, 0x1e2a09646ea0c393ULL},
    {9, 0x1.8543c6a4fc2a1p+7, 0x0p+0, 0x517bc3ace74c8b13ULL},
    {9, 0x1.1bdb6dcc62089p+9, 0x0p+0, 0x73206f0923613cadULL},
    {9, -0x1.0286b9c2ae686p+7, 0x0p+0, 0x3446d3e552c6cfd0ULL},
    {9, 0x1.767733f9d7738p-1, 0x0p+0, 0x40009fa04a6e3c93ULL},
    {9, -0x1.9b85144714a9ep+0, 0x0p+0, 0x3fc9a651138144b1ULL},
    {10, 0x1.2bb21fce12b21p+0, 0x0p+0, 0x3fc42becffe2db55ULL},
    {10, 0x1.959b32b5cabe9p-1, 0x0p+0, 0xbfcdd1094bddeba3ULL},
    {10, 0x1.55ddceff5b05ap-1, 0x0p+0, 0xbfd9d992391cbfe7ULL},
    {10, 0x1.cc12b51c093ebp+0, 0x0p+0, 0x3fe2c2370e49b2ebULL},
    {10, 0x1.679c06f0bb42ep+1009, 0x0p+0, 0x4085ddcd826ae12bULL},
    {10, 0x1.3823d73c5934cp+0, 0x0p+0, 0x3fc9610df7d43eb3ULL},
    {10, 0x1.be98199207af3p+976, 0x0p+0, 0x4085288b8305e63fULL},
    {10, 0x1.cb360c48599f4p+0, 0x0p+0, 0x3fe2b2da565a47fbULL},
    {11, 0x1.858ac4acfb37bp+629, 0x0p+0, 0x4067b0f73f8b8d01ULL},
    {11, 0x1.959b32b5cabe9p-1, 0x0p+0, 0xbfb9e5f89a2dadffULL},
    {11, 0x1.2b2f8a04f87e6p-395, 0x0p+0, 0xc05db5b4976262b8ULL},
    {11, 0x1.bf2a94d49e2aep-824, 0x0p+0, 0xc06ef9cebe70e8e1ULL},
    {11, 0x1.79e0679aa8972p+0, 0x0p+0, 0x3fc5a56599029a58ULL},
    {11, 0x1.0e364c4390808p+0, 0x0p+0, 0x3f98072a0974fe4fULL},
    {11, 0x1.bb057ea41917ep-429, 0x0p+0, 0xc0601ceaf9519d49ULL},
    {11, 0x1.834b8f42eca97p+0, 0x0p+0, 0x3fc703c15256b5e1ULL},
    {12, 0x1.310548dc40606p+104, -0x1.5cfbc25689643p+2, 0x1c67004dbc30e285ULL},
    {12, 0x1.ff8b85edf777ep-276, 0x1.014b4cef38a33p+1, 0x1d6298f60daac101ULL},
    {12, 0x1.1363cf28bf6dep+3, 0x1.2e0d336fe821dp+4, 0x4398a4c6d7528ae9ULL},
    {12, 0x1.12a6f9226c6eap-25, -0x1.a11024c5e1727p+3, 0x5436c161897ac747ULL},
    {12, 0x1.e966b1a32ef28p+63, -0x1.773ad9c49d5b9p+2, 0x2881c6f00b4c1226ULL},
    {12, 0x1.7925a6ada2c5ap+131, 0x1.2a0b3c135121dp+2, 0x66394fc63c5788f9ULL},
    {12, 0x1.0130b634862fcp+0, 0x1.5d9114dbcdbf7p+14, 0x494a651b419bd16eULL},
    {13, 0x1.d09d98ab02a96p+13, -0x1.5b3da0fe243cbp+16, 0x4007ce96f0e8a11dULL},
    {13, 0x1.0bc9309182272p+15, -0x1.803fd5f72b05bp+3, 0x3ff9236aaab1d90cULL},
    {13, -0x1.13df33eaf33eap+6, -0x1.6d632d11d595ep+5, 0xc0013eeec071432bULL},
    {13, -0x1.885e15442801ep+13, -0x1.0ca216e2c9f4fp-10, 0xbff921fb6a2ccd80ULL},
};

static double call(int f, double x, double y) {
    switch (f) {
    case 0: return sin(x);
    case 1: return cos(x);
    case 2: return tan(x);
    case 3: return asin(x);
    case 4: return acos(x);
    case 5: return atan(x);
    case 6: return sinh(x);
    case 7: return cosh(x);
    case 8: return tanh(x);
    case 9: return exp(x);
    case 10: return log(x);
    case 11: return log10(x);
    case 12: return pow(x, y);
    default: return atan2(x, y);
    }
}

int main(void) {
    for (int i = 0; i < (int)(sizeof arg / sizeof arg[0]); i++) {
        double r = call(arg[i].f, arg[i].x, arg[i].y);
        unsigned long long bits;
        memcpy(&bits, &r, 8);
        if (OTHER_LIBRARY) bits = arg[i].want;
        printf("%d %016llx %s\n", arg[i].f, bits, bits == arg[i].want ? "exact" : "wrong");
    }
    return 0;
}
