// covers: C99-7.15 C99-6.5.2.2
/* Records of 1 to 48 bytes as variadic arguments, each followed by an int, a double and a second record: the member
 * types decide which registers a platform uses, the size how many words the record takes.  Only members are
 * compared, padding has no value. */
#include <stdarg.h>
#include <stdio.h>

#define PLAIN
#define PACKED __attribute__((packed))

static void fill(void *to, unsigned long n, int s) {
    unsigned char *p = to;
    for (unsigned long i = 0; i < n; i++) p[i] = (unsigned char)((s * 7 + i * 13 + 1) & 63);
}

static unsigned hash(unsigned h, const void *from, unsigned long n) {
    const unsigned char *p = from;
    for (unsigned long i = 0; i < n; i++) h = h * 31 + p[i];
    return h;
}

#define FUNCTIONS(n) \
    static void f##n(int k, ...) { \
        va_list v; \
        va_start(v, k); \
        struct R##n r = va_arg(v, struct R##n); \
        int i = va_arg(v, int); \
        double d = va_arg(v, double); \
        struct R##n s = va_arg(v, struct R##n); \
        long long l = va_arg(v, long long); \
        va_end(v); \
        printf("%d %u %d %g %u %lld\n", n, h##n(&r), i, d, h##n(&s), l); \
    } \
    static void e##n(int k, ...) { \
        va_list v; \
        va_start(v, k); \
        struct R##n r = va_arg(v, struct R##n); \
        int i = va_arg(v, int); \
        va_end(v); \
        printf("%d %u %d\n", n, h##n(&r), i); \
    } \
    static void d##n(int k, ...) { \
        va_list v; \
        va_start(v, k); \
        struct R##n r = va_arg(v, struct R##n); \
        va_end(v); \
        printf("%d %u\n", n, h##n(&r)); \
    } \
    static void g##n(int k, double x, ...) { \
        va_list v; \
        va_start(v, x); \
        int i = va_arg(v, int); \
        struct R##n r = va_arg(v, struct R##n); \
        double d = va_arg(v, double); \
        va_end(v); \
        printf("%d %g %d %u %g\n", n, x, i, h##n(&r), d); \
    }
#define ONE(n, a_) \
    struct R##n { a_; }; \
    static unsigned h##n(struct R##n *r) { return hash(0, &r->a, sizeof r->a); } \
    FUNCTIONS(n)
#define TWO(n, attribute, a_, b_) \
    struct attribute R##n { a_; b_; }; \
    static unsigned h##n(struct R##n *r) { return hash(hash(0, &r->a, sizeof r->a), &r->b, sizeof r->b); } \
    FUNCTIONS(n)
#define RUN(n) { \
        static struct R##n r, s; \
        fill(&r, sizeof r, n); \
        fill(&s, sizeof s, n + 40); \
        f##n(1, r, -7, 2.5, s, -123456LL); \
        g##n(1, 0.5, 9, s, 7.25); \
        e##n(1, r, 1000 + n); \
        d##n(1, s); \
    }

ONE(1, unsigned char a[1])
ONE(2, unsigned char a[2])
ONE(3, unsigned char a[3])
ONE(4, unsigned char a[4])
ONE(5, unsigned char a[5])
ONE(6, unsigned char a[6])
ONE(7, unsigned char a[7])
ONE(8, unsigned char a[8])
ONE(9, unsigned char a[9])
ONE(10, unsigned char a[10])
ONE(11, unsigned char a[11])
ONE(12, unsigned char a[12])
ONE(13, unsigned char a[13])
ONE(14, unsigned char a[14])
ONE(15, unsigned char a[15])
ONE(16, unsigned char a[16])
ONE(17, unsigned char a[17])
ONE(18, unsigned char a[18])
ONE(19, unsigned char a[19])
ONE(20, unsigned char a[20])
ONE(21, unsigned char a[21])
ONE(22, unsigned char a[22])
ONE(23, unsigned char a[23])
ONE(24, unsigned char a[24])
ONE(25, unsigned char a[25])
ONE(26, unsigned char a[26])
ONE(27, unsigned char a[27])
ONE(28, unsigned char a[28])
ONE(29, unsigned char a[29])
ONE(30, unsigned char a[30])
ONE(31, unsigned char a[31])
ONE(32, unsigned char a[32])
ONE(33, unsigned char a[33])
ONE(34, short a[1])
ONE(35, int a[1])
ONE(36, float a[1])
ONE(37, long long a[1])
ONE(38, double a[1])
ONE(39, short a[2])
ONE(40, int a[2])
ONE(41, float a[2])
ONE(42, long long a[2])
ONE(43, double a[2])
ONE(44, short a[3])
ONE(45, int a[3])
ONE(46, float a[3])
ONE(47, long long a[3])
ONE(48, double a[3])
ONE(49, short a[4])
ONE(50, int a[4])
ONE(51, float a[4])
ONE(52, long long a[4])
ONE(53, double a[4])
ONE(54, short a[5])
ONE(55, int a[5])
ONE(56, float a[5])
ONE(57, long long a[5])
ONE(58, double a[5])
ONE(59, short a[6])
ONE(60, int a[6])
ONE(61, float a[6])
ONE(62, short a[7])
ONE(63, int a[7])
ONE(64, float a[7])
ONE(65, short a[8])
ONE(66, int a[8])
ONE(67, float a[8])
ONE(68, short a[9])
ONE(69, int a[9])
ONE(70, float a[9])
TWO(71, PLAIN, char a, char b)
TWO(72, PACKED, char a, char b)
TWO(73, PLAIN, char a[2], char b)
TWO(74, PLAIN, char a, short b)
TWO(75, PACKED, char a, short b)
TWO(76, PLAIN, char a[2], short b)
TWO(77, PLAIN, char a, int b)
TWO(78, PACKED, char a, int b)
TWO(79, PLAIN, char a[2], int b)
TWO(80, PLAIN, char a, float b)
TWO(81, PACKED, char a, float b)
TWO(82, PLAIN, char a[2], float b)
TWO(83, PLAIN, char a, double b)
TWO(84, PACKED, char a, double b)
TWO(85, PLAIN, char a[2], double b)
TWO(86, PLAIN, char a, long long b)
TWO(87, PACKED, char a, long long b)
TWO(88, PLAIN, char a[2], long long b)
TWO(89, PLAIN, short a, char b)
TWO(90, PACKED, short a, char b)
TWO(91, PLAIN, short a[2], char b)
TWO(92, PLAIN, short a, short b)
TWO(93, PACKED, short a, short b)
TWO(94, PLAIN, short a[2], short b)
TWO(95, PLAIN, short a, int b)
TWO(96, PACKED, short a, int b)
TWO(97, PLAIN, short a[2], int b)
TWO(98, PLAIN, short a, float b)
TWO(99, PACKED, short a, float b)
TWO(100, PLAIN, short a[2], float b)
TWO(101, PLAIN, short a, double b)
TWO(102, PACKED, short a, double b)
TWO(103, PLAIN, short a[2], double b)
TWO(104, PLAIN, short a, long long b)
TWO(105, PACKED, short a, long long b)
TWO(106, PLAIN, short a[2], long long b)
TWO(107, PLAIN, int a, char b)
TWO(108, PACKED, int a, char b)
TWO(109, PLAIN, int a[2], char b)
TWO(110, PLAIN, int a, short b)
TWO(111, PACKED, int a, short b)
TWO(112, PLAIN, int a[2], short b)
TWO(113, PLAIN, int a, int b)
TWO(114, PACKED, int a, int b)
TWO(115, PLAIN, int a[2], int b)
TWO(116, PLAIN, int a, float b)
TWO(117, PACKED, int a, float b)
TWO(118, PLAIN, int a[2], float b)
TWO(119, PLAIN, int a, double b)
TWO(120, PACKED, int a, double b)
TWO(121, PLAIN, int a[2], double b)
TWO(122, PLAIN, int a, long long b)
TWO(123, PACKED, int a, long long b)
TWO(124, PLAIN, int a[2], long long b)
TWO(125, PLAIN, float a, char b)
TWO(126, PACKED, float a, char b)
TWO(127, PLAIN, float a[2], char b)
TWO(128, PLAIN, float a, short b)
TWO(129, PACKED, float a, short b)
TWO(130, PLAIN, float a[2], short b)
TWO(131, PLAIN, float a, int b)
TWO(132, PACKED, float a, int b)
TWO(133, PLAIN, float a[2], int b)
TWO(134, PLAIN, float a, float b)
TWO(135, PACKED, float a, float b)
TWO(136, PLAIN, float a[2], float b)
TWO(137, PLAIN, float a, double b)
TWO(138, PACKED, float a, double b)
TWO(139, PLAIN, float a[2], double b)
TWO(140, PLAIN, float a, long long b)
TWO(141, PACKED, float a, long long b)
TWO(142, PLAIN, float a[2], long long b)
TWO(143, PLAIN, double a, char b)
TWO(144, PACKED, double a, char b)
TWO(145, PLAIN, double a[2], char b)
TWO(146, PLAIN, double a, short b)
TWO(147, PACKED, double a, short b)
TWO(148, PLAIN, double a[2], short b)
TWO(149, PLAIN, double a, int b)
TWO(150, PACKED, double a, int b)
TWO(151, PLAIN, double a[2], int b)
TWO(152, PLAIN, double a, float b)
TWO(153, PACKED, double a, float b)
TWO(154, PLAIN, double a[2], float b)
TWO(155, PLAIN, double a, double b)
TWO(156, PACKED, double a, double b)
TWO(157, PLAIN, double a[2], double b)
TWO(158, PLAIN, double a, long long b)
TWO(159, PACKED, double a, long long b)
TWO(160, PLAIN, double a[2], long long b)
TWO(161, PLAIN, long long a, char b)
TWO(162, PACKED, long long a, char b)
TWO(163, PLAIN, long long a[2], char b)
TWO(164, PLAIN, long long a, short b)
TWO(165, PACKED, long long a, short b)
TWO(166, PLAIN, long long a[2], short b)
TWO(167, PLAIN, long long a, int b)
TWO(168, PACKED, long long a, int b)
TWO(169, PLAIN, long long a[2], int b)
TWO(170, PLAIN, long long a, float b)
TWO(171, PACKED, long long a, float b)
TWO(172, PLAIN, long long a[2], float b)
TWO(173, PLAIN, long long a, double b)
TWO(174, PACKED, long long a, double b)
TWO(175, PLAIN, long long a[2], double b)
TWO(176, PLAIN, long long a, long long b)
TWO(177, PACKED, long long a, long long b)
TWO(178, PLAIN, long long a[2], long long b)
TWO(179, PLAIN, struct { float x[2]; } a, float b)
TWO(180, PLAIN, union { double d; long long l; } a, float b)
TWO(181, PLAIN, char *a, double b)
TWO(182, PLAIN, struct { double x; long long y; } a[2], char b)

static void run1(void) {
    RUN(1)    RUN(2)    RUN(3)    RUN(4)    RUN(5)    RUN(6)    RUN(7)    RUN(8)
    RUN(9)    RUN(10)    RUN(11)    RUN(12)    RUN(13)    RUN(14)    RUN(15)    RUN(16)
    RUN(17)    RUN(18)    RUN(19)    RUN(20)    RUN(21)    RUN(22)    RUN(23)    RUN(24)
    RUN(25)    RUN(26)    RUN(27)    RUN(28)    RUN(29)    RUN(30)    RUN(31)    RUN(32)
    RUN(33)    RUN(34)    RUN(35)    RUN(36)    RUN(37)    RUN(38)    RUN(39)    RUN(40)
    RUN(41)    RUN(42)    RUN(43)    RUN(44)    RUN(45)    RUN(46)    RUN(47)    RUN(48)
    RUN(49)    RUN(50)    RUN(51)    RUN(52)    RUN(53)    RUN(54)    RUN(55)    RUN(56)
    RUN(57)    RUN(58)    RUN(59)    RUN(60)    RUN(61)    RUN(62)    RUN(63)    RUN(64)
}

static void run2(void) {
    RUN(65)    RUN(66)    RUN(67)    RUN(68)    RUN(69)    RUN(70)    RUN(71)    RUN(72)
    RUN(73)    RUN(74)    RUN(75)    RUN(76)    RUN(77)    RUN(78)    RUN(79)    RUN(80)
    RUN(81)    RUN(82)    RUN(83)    RUN(84)    RUN(85)    RUN(86)    RUN(87)    RUN(88)
    RUN(89)    RUN(90)    RUN(91)    RUN(92)    RUN(93)    RUN(94)    RUN(95)    RUN(96)
    RUN(97)    RUN(98)    RUN(99)    RUN(100)    RUN(101)    RUN(102)    RUN(103)    RUN(104)
    RUN(105)    RUN(106)    RUN(107)    RUN(108)    RUN(109)    RUN(110)    RUN(111)    RUN(112)
    RUN(113)    RUN(114)    RUN(115)    RUN(116)    RUN(117)    RUN(118)    RUN(119)    RUN(120)
    RUN(121)    RUN(122)    RUN(123)    RUN(124)    RUN(125)    RUN(126)    RUN(127)    RUN(128)
}

static void run3(void) {
    RUN(129)    RUN(130)    RUN(131)    RUN(132)    RUN(133)    RUN(134)    RUN(135)    RUN(136)
    RUN(137)    RUN(138)    RUN(139)    RUN(140)    RUN(141)    RUN(142)    RUN(143)    RUN(144)
    RUN(145)    RUN(146)    RUN(147)    RUN(148)    RUN(149)    RUN(150)    RUN(151)    RUN(152)
    RUN(153)    RUN(154)    RUN(155)    RUN(156)    RUN(157)    RUN(158)    RUN(159)    RUN(160)
    RUN(161)    RUN(162)    RUN(163)    RUN(164)    RUN(165)    RUN(166)    RUN(167)    RUN(168)
    RUN(169)    RUN(170)    RUN(171)    RUN(172)    RUN(173)    RUN(174)    RUN(175)    RUN(176)
    RUN(177)    RUN(178)    RUN(179)    RUN(180)    RUN(181)    RUN(182)
}

int main(void) {
    run1();
    run2();
    run3();
    return 0;
}
