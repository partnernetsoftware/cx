#include <float.h>

#if FLT_RADIX != 2 || FLT_EVAL_METHOD != 0
#error unexpected floating-point radix or evaluation method
#endif
#if FLT_MANT_DIG != 24 || FLT_DIG != 6 || FLT_MIN_EXP != -125 || FLT_MAX_EXP != 128 || FLT_MIN_10_EXP != -37 || FLT_MAX_10_EXP != 38
#error unexpected binary32 precision or exponent range
#endif
#if DBL_MANT_DIG != 53 || DBL_DIG != 15 || DBL_MIN_EXP != -1021 || DBL_MAX_EXP != 1024 || DBL_MIN_10_EXP != -307 || DBL_MAX_10_EXP != 308
#error unexpected binary64 precision or exponent range
#endif

#if defined(__x86_64__)
#if LDBL_MANT_DIG != 64 || LDBL_DIG != 18 || LDBL_MIN_EXP != -16381 || LDBL_MAX_EXP != 16384 || LDBL_MIN_10_EXP != -4931 || LDBL_MAX_10_EXP != 4932 || DECIMAL_DIG != 21
#error unexpected x87 extended precision or exponent range
#endif
#define EXPECT_LDBL_MAX 0xf.fffffffffffffffp+16380L
#define EXPECT_LDBL_MIN 0x8p-16385L
#define EXPECT_LDBL_EPSILON 0x8p-66L
#define EXPECT_LDBL_SIZE 16
#elif defined(__aarch64__) && defined(__linux__)
#if LDBL_MANT_DIG != 113 || LDBL_DIG != 33 || LDBL_MIN_EXP != -16381 || LDBL_MAX_EXP != 16384 || LDBL_MIN_10_EXP != -4931 || LDBL_MAX_10_EXP != 4932 || DECIMAL_DIG != 36
#error unexpected binary128 precision or exponent range
#endif
#define EXPECT_LDBL_MAX 0x1.ffffffffffffffffffffffffffffp+16383L
#define EXPECT_LDBL_MIN 0x8p-16385L
#define EXPECT_LDBL_EPSILON 0x8p-115L
#define EXPECT_LDBL_SIZE 16
#elif defined(__aarch64__) || defined(_M_ARM64)
#if LDBL_MANT_DIG != 53 || LDBL_DIG != 15 || LDBL_MIN_EXP != -1021 || LDBL_MAX_EXP != 1024 || LDBL_MIN_10_EXP != -307 || LDBL_MAX_10_EXP != 308 || DECIMAL_DIG != 17
#error unexpected binary64 long double precision or exponent range
#endif
#define EXPECT_LDBL_MAX 0x1.fffffffffffffp+1023L
#define EXPECT_LDBL_MIN 0x8p-1025L
#define EXPECT_LDBL_EPSILON 0x8p-55L
#define EXPECT_LDBL_SIZE 8
#else
#error unsupported oracle target
#endif

int main(void) {
    if (FLT_ROUNDS != 1) return 1;
    if (sizeof(FLT_MIN) != sizeof(float) || sizeof(FLT_MAX) != sizeof(float) ||
        sizeof(FLT_EPSILON) != sizeof(float)) return 2;
    if (FLT_MIN != 0x8p-129F || FLT_MAX != 0xf.fffffp+124F || FLT_EPSILON != 0x8p-26F)
        return 3;
    if (sizeof(DBL_MIN) != sizeof(double) || sizeof(DBL_MAX) != sizeof(double) ||
        sizeof(DBL_EPSILON) != sizeof(double)) return 4;
    if (DBL_MIN != 0x8p-1025 || DBL_MAX != 0xf.ffffffffffff8p+1020 || DBL_EPSILON != 0x8p-55)
        return 5;
    if (sizeof(long double) != EXPECT_LDBL_SIZE || sizeof(LDBL_MIN) != EXPECT_LDBL_SIZE ||
        sizeof(LDBL_MAX) != EXPECT_LDBL_SIZE || sizeof(LDBL_EPSILON) != EXPECT_LDBL_SIZE)
        return 6;
    if (LDBL_MIN != EXPECT_LDBL_MIN || LDBL_MAX != EXPECT_LDBL_MAX ||
        LDBL_EPSILON != EXPECT_LDBL_EPSILON || LDBL_MIN <= 0.0L) return 7;
#if defined(__aarch64__) && defined(__linux__)
    if (!(0x1.0000000000000000000000000001p0L > 1.0L) ||
        1.0000000000000000000000000000000002L != 0x1.0000000000000000000000000001p0L ||
        0x1.00000000000000000000000000008p0L != 1.0L) return 8;
    if ((-0.0L) != +0.0L ||
        !((-0x1p-16494L) < 0.0L) ||
        0x1.8p-16494L != 0x1p-16493L ||
        6.47517511943802511092443895822764655e-4966L != 0x1p-16494L) return 9;
#endif
    return 0;
}
