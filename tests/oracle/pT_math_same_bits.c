// covers: C99-7.12
/* One implementation for both back ends and every target. Each of these arguments
 * gave another last bit than the correctly rounded value with the default x86_64
 * back end or with Tape and arm64; the host's value is the correctly rounded one. */
#include <math.h>
#include <stdio.h>
#include <string.h>

static const struct { int f; double x, y; } arg[] = {
    {0, 0x1.43cffbbc4ea93p+6, 0x0p+0},
    {0, -0x1.c577ccba9d244p+4, 0x0p+0},
    {0, 0x1.cdedba2f11e0ap+559, 0x0p+0},
    {0, 0x1.3d5dde8c8f942p+25, 0x0p+0},
    {0, 0x1.94ad3a0caa91ep+25, 0x0p+0},
    {0, -0x1.61eeac07b9f68p+6, 0x0p+0},
    {0, 0x1.76f9aaad7a969p+258, 0x0p+0},
    {0, -0x1.ff728f5d52b61p+5, 0x0p+0},
    {1, 0x1.f72a4eef06328p+9, 0x0p+0},
    {1, 0x1.02fa1a039696dp-3, 0x0p+0},
    {1, 0x1.24e35fb3b1dddp-1, 0x0p+0},
    {1, 0x1.4da4a732adb2p-3, 0x0p+0},
    {1, 0x1.d41d30efc6444p+5, 0x0p+0},
    {1, 0x1.8977662b0c0cap+766, 0x0p+0},
    {1, -0x1.410f935e8d6abp+6, 0x0p+0},
    {1, -0x1.d42df2824c3edp+5, 0x0p+0},
    {2, -0x1.5a8669ba7ca9ap-4, 0x0p+0},
    {2, 0x1.43cffbbc4ea93p+6, 0x0p+0},
    {2, 0x1.f72a4eef06328p+9, 0x0p+0},
    {2, 0x1.858ac4acfb37bp+489, 0x0p+0},
    {2, 0x1.02fa1a039696dp-3, 0x0p+0},
    {2, 0x1.3d5dde8c8f942p+25, 0x0p+0},
    {3, 0x1.858ac4acfb37bp-23, 0x0p+0},
    {3, -0x1.2238311b45d9cp-2, 0x0p+0},
    {3, 0x1.04376aa5279c5p-6, 0x0p+0},
    {3, 0x1.bbd37c918eb7p-3, 0x0p+0},
    {3, -0x1.aaaf8775709b2p-14, 0x0p+0},
    {3, -0x1.773652d27ee98p-2, 0x0p+0},
    {3, 0x1.1259363ba3e44p-2, 0x0p+0},
    {3, 0x1.ee32cd7af3ec8p-15, 0x0p+0},
    {4, 0x1.ffe11ab6221f4p-1, 0x0p+0},
    {4, 0x1.43b8a0847c3c8p-3, 0x0p+0},
    {4, 0x1.ffffffdfda2f7p-1, 0x0p+0},
    {4, 0x1.ffffffffffd4dp-1, 0x0p+0},
    {4, -0x1.b9f2420a5e628p-3, 0x0p+0},
    {4, -0x1.5f48aaa5cc2c4p-2, 0x0p+0},
    {4, 0x1.4dbcc46fa2204p-2, 0x0p+0},
    {5, -0x1.ec03e0057f53ap+1, 0x0p+0},
    {5, -0x1.0f37c77d99b4cp+0, 0x0p+0},
    {5, -0x1.bae5b3eb42eacp+0, 0x0p+0},
    {5, 0x1.5d3ccd7c7427cp+0, 0x0p+0},
    {5, 0x1.4886f438641b2p+33, 0x0p+0},
    {5, 0x1.1afff2041a6p-3, 0x0p+0},
    {5, -0x1.bd94b6dc0cdep-3, 0x0p+0},
    {5, 0x1.2d627efcf0444p+38, 0x0p+0},
    {6, -0x1.b12804291bd4p-3, 0x0p+0},
    {6, 0x1.62b12b3ecdecp-4, 0x0p+0},
    {6, 0x1.db870de827955p+1, 0x0p+0},
    {6, -0x1.2612f80ede1a8p-1, 0x0p+0},
    {6, 0x1.3f45ce6f91f6p-1, 0x0p+0},
    {6, -0x1.6d4613a09ca11p+0, 0x0p+0},
    {6, 0x1.a3e1fdf28f0d4p-19, 0x0p+0},
    {6, -0x1.353f1a1e5080dp+9, 0x0p+0},
    {7, 0x1.7587384ac351ep+0, 0x0p+0},
    {7, -0x1.dd926c04c326ap+0, 0x0p+0},
    {7, -0x1.2e60d7645ee38p+9, 0x0p+0},
    {7, 0x1.162714dff9932p+0, 0x0p+0},
    {7, -0x1.353f1a1e5080dp+9, 0x0p+0},
    {7, 0x1.805859e1e6034p-12, 0x0p+0},
    {7, 0x1.1a2be25a303e9p+9, 0x0p+0},
    {7, -0x1.d4c5581de8404p+0, 0x0p+0},
    {8, 0x1.a10dd0ff591e8p-2, 0x0p+0},
    {8, -0x1.07b2bd27336cp-3, 0x0p+0},
    {8, -0x1.a33011f4e147cp-18, 0x0p+0},
    {8, 0x1.b2d60a53d4292p-8, 0x0p+0},
    {8, -0x1.b2a2472831ab2p+1, 0x0p+0},
    {8, -0x1.a0a8188cae34cp-1, 0x0p+0},
    {8, 0x1.0c08633d3085cp-1, 0x0p+0},
    {8, -0x1.9ae6726eb7c1p-16, 0x0p+0},
    {9, -0x1.2238311b45d9cp-1, 0x0p+0},
    {9, 0x1.7587384ac351ep+0, 0x0p+0},
    {9, -0x1.768175ff7f187p+8, 0x0p+0},
    {9, 0x1.8543c6a4fc2a1p+7, 0x0p+0},
    {9, 0x1.1bdb6dcc62089p+9, 0x0p+0},
    {9, -0x1.0286b9c2ae686p+7, 0x0p+0},
    {9, 0x1.767733f9d7738p-1, 0x0p+0},
    {9, -0x1.9b85144714a9ep+0, 0x0p+0},
    {10, 0x1.2bb21fce12b21p+0, 0x0p+0},
    {10, 0x1.959b32b5cabe9p-1, 0x0p+0},
    {10, 0x1.55ddceff5b05ap-1, 0x0p+0},
    {10, 0x1.cc12b51c093ebp+0, 0x0p+0},
    {10, 0x1.679c06f0bb42ep+1009, 0x0p+0},
    {10, 0x1.3823d73c5934cp+0, 0x0p+0},
    {10, 0x1.be98199207af3p+976, 0x0p+0},
    {10, 0x1.cb360c48599f4p+0, 0x0p+0},
    {11, 0x1.858ac4acfb37bp+629, 0x0p+0},
    {11, 0x1.959b32b5cabe9p-1, 0x0p+0},
    {11, 0x1.2b2f8a04f87e6p-395, 0x0p+0},
    {11, 0x1.bf2a94d49e2aep-824, 0x0p+0},
    {11, 0x1.79e0679aa8972p+0, 0x0p+0},
    {11, 0x1.0e364c4390808p+0, 0x0p+0},
    {11, 0x1.bb057ea41917ep-429, 0x0p+0},
    {11, 0x1.834b8f42eca97p+0, 0x0p+0},
    {12, 0x1.310548dc40606p+104, -0x1.5cfbc25689643p+2},
    {12, 0x1.ff8b85edf777ep-276, 0x1.014b4cef38a33p+1},
    {12, 0x1.1363cf28bf6dep+3, 0x1.2e0d336fe821dp+4},
    {12, 0x1.12a6f9226c6eap-25, -0x1.a11024c5e1727p+3},
    {12, 0x1.e966b1a32ef28p+63, -0x1.773ad9c49d5b9p+2},
    {12, 0x1.7925a6ada2c5ap+131, 0x1.2a0b3c135121dp+2},
    {12, 0x1.0130b634862fcp+0, 0x1.5d9114dbcdbf7p+14},
    {13, 0x1.d09d98ab02a96p+13, -0x1.5b3da0fe243cbp+16},
    {13, 0x1.0bc9309182272p+15, -0x1.803fd5f72b05bp+3},
    {13, -0x1.13df33eaf33eap+6, -0x1.6d632d11d595ep+5},
    {13, -0x1.885e15442801ep+13, -0x1.0ca216e2c9f4fp-10},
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
        printf("%d %016llx\n", arg[i].f, bits);
    }
    return 0;
}
