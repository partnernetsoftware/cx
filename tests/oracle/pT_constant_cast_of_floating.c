/* C99 6.6p6: a floating constant that a cast turns into an integer is part of an integer constant expression. */
int printf(const char *, ...);
struct record { signed char small; unsigned short middle; long long wide; };

static signed char s8 = (signed char)-128.9;
static unsigned char u8 = (unsigned char)255.9;
static short s16 = (short)-32768.5;
static unsigned short u16 = (unsigned short)65535.99f;
static int s32 = (int)-2147483648.5, half = (int)-0.99, single = (int)-2.9f;
static unsigned u32 = (unsigned)4294967295.5;
static long long s64 = (long long)-9223372036854775808.0;
static unsigned long long u64 = (unsigned long long)9e18, top = (unsigned long long)0x1p63,
    last = (unsigned long long)0x1.fffffffffffffp63, below = (unsigned long long)0x1.fffffffffffffp62, wide = (unsigned long long)0x1.8p63f;
static struct record record = {(signed char)1.5, (unsigned short)60000.5, (long long)1e15};
static int list[(int)4.5] = {(int)1.25, (int)0x1.8p1, (int)3e0};
enum { THREE = (int)3.75, SUM = (int)1.5 + (int)2.5 };

static int pick(int x) {
    switch (x) {
    case (int)1.5: return 10;
    case (int)2.5 * 2: return 40;
    default: return 0;
    }
}

int main(void) {
    static long long kept = (long long)4503599627370497.5;
    printf("%d %d %d %d\n", s8, u8, s16, u16);
    printf("%d %d %d %u\n", s32, half, single, u32);
    printf("%lld %llu %lld\n", s64, u64, kept);
    printf("%llu %llu %llu %llu\n", top, last, below, wide);
    printf("%d %d %lld\n", record.small, record.middle, record.wide);
    printf("%d %d %d %d %d\n", (int)(sizeof list / sizeof *list), list[0], list[1], list[2], list[3]);
    printf("%d %d %d %d %d\n", THREE, SUM, pick(1), pick(4), pick(2));
    return 0;
}
