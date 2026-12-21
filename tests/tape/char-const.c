/* C99 6.4.4.4p10: a one-byte character constant is an int with the value of that byte in a plain char.
 * Plain char is unsigned on lnx/arm64 and signed on the other five targets, so the expected sign is
 * spelled out here instead of being derived from the compiler under test. A wrong constant expression
 * fails to compile (negative array bound); main returns the number of the first wrong emitted value. */
#if defined(__linux__) && defined(__aarch64__)
#define V(b) (b)
#else
#define V(b) ((b) - 256)
#endif
#define IS(name, cond) extern char name[(cond) ? 1 : -1]

IS(octal, '\351' == V(233));
IS(hex, '\xe9' == V(233));
IS(lowest, '\200' == V(128) && '\x80' == V(128));
IS(highest, '\377' == V(255) && '\xff' == V(255));
IS(negative, ('\351' < 0) == (V(233) < 0));
IS(shifted, '\351' >> 1 == V(233) >> 1);
IS(ascii, '\177' == 127 && '\x7f' == 127 && '\0' == 0 && 'a' == 97 && '\'' == 39);
IS(escape, '\e' == 27 && '\E' == 27);
IS(wide, L'\351' == 233 && L'\xe9' == 233 && L'\377' == 255);
#if '\351' == V(233) && '\xff' == V(255) && '\e' == 27
IS(preprocessor, 1);
#else
IS(preprocessor, 0);
#endif

enum { E = '\351' };
static const int octal_all[] = {
    '\200', '\201', '\202', '\203', '\204', '\205', '\206', '\207',
    '\210', '\211', '\212', '\213', '\214', '\215', '\216', '\217',
    '\220', '\221', '\222', '\223', '\224', '\225', '\226', '\227',
    '\230', '\231', '\232', '\233', '\234', '\235', '\236', '\237',
    '\240', '\241', '\242', '\243', '\244', '\245', '\246', '\247',
    '\250', '\251', '\252', '\253', '\254', '\255', '\256', '\257',
    '\260', '\261', '\262', '\263', '\264', '\265', '\266', '\267',
    '\270', '\271', '\272', '\273', '\274', '\275', '\276', '\277',
    '\300', '\301', '\302', '\303', '\304', '\305', '\306', '\307',
    '\310', '\311', '\312', '\313', '\314', '\315', '\316', '\317',
    '\320', '\321', '\322', '\323', '\324', '\325', '\326', '\327',
    '\330', '\331', '\332', '\333', '\334', '\335', '\336', '\337',
    '\340', '\341', '\342', '\343', '\344', '\345', '\346', '\347',
    '\350', '\351', '\352', '\353', '\354', '\355', '\356', '\357',
    '\360', '\361', '\362', '\363', '\364', '\365', '\366', '\367',
    '\370', '\371', '\372', '\373', '\374', '\375', '\376', '\377',
};
static const int hex_all[] = {
    '\x80', '\x81', '\x82', '\x83', '\x84', '\x85', '\x86', '\x87',
    '\x88', '\x89', '\x8a', '\x8b', '\x8c', '\x8d', '\x8e', '\x8f',
    '\x90', '\x91', '\x92', '\x93', '\x94', '\x95', '\x96', '\x97',
    '\x98', '\x99', '\x9a', '\x9b', '\x9c', '\x9d', '\x9e', '\x9f',
    '\xa0', '\xa1', '\xa2', '\xa3', '\xa4', '\xa5', '\xa6', '\xa7',
    '\xa8', '\xa9', '\xaa', '\xab', '\xac', '\xad', '\xae', '\xaf',
    '\xb0', '\xb1', '\xb2', '\xb3', '\xb4', '\xb5', '\xb6', '\xb7',
    '\xb8', '\xb9', '\xba', '\xbb', '\xbc', '\xbd', '\xbe', '\xbf',
    '\xc0', '\xc1', '\xc2', '\xc3', '\xc4', '\xc5', '\xc6', '\xc7',
    '\xc8', '\xc9', '\xca', '\xcb', '\xcc', '\xcd', '\xce', '\xcf',
    '\xd0', '\xd1', '\xd2', '\xd3', '\xd4', '\xd5', '\xd6', '\xd7',
    '\xd8', '\xd9', '\xda', '\xdb', '\xdc', '\xdd', '\xde', '\xdf',
    '\xe0', '\xe1', '\xe2', '\xe3', '\xe4', '\xe5', '\xe6', '\xe7',
    '\xe8', '\xe9', '\xea', '\xeb', '\xec', '\xed', '\xee', '\xef',
    '\xf0', '\xf1', '\xf2', '\xf3', '\xf4', '\xf5', '\xf6', '\xf7',
    '\xf8', '\xf9', '\xfa', '\xfb', '\xfc', '\xfd', '\xfe', '\xff',
};
static int global = '\351';
static long global_long = '\377';
static double global_double = '\351';
static short global_short = '\200';
static char global_chars[] = {'\200', '\xe9', '\377'};
static struct { int a, b; } record = {'\351', '\x80'};

static int pick(char c) {
    switch (c) {
        case '\200': return 1;
        case '\xe9': return 2;
        case '\377': return 3;
        case '\177': return 4;
    }
    return 0;
}
static int same(int x) { return x; }

int main(void) {
    for (int i = 0; i < 128; i++) {
        if (octal_all[i] != V(128 + i)) return 1;
        if (hex_all[i] != V(128 + i)) return 2;
    }
    if (global != V(233) || E != V(233)) return 3;
    if (global_long != V(255) || global_double != V(233) || global_short != V(128)) return 4;
    if (record.a != V(233) || record.b != V(128)) return 5;
    if (global_chars[0] != '\200' || global_chars[1] != '\351' || global_chars[2] != '\xff') return 6;
    if (pick('\200') != 1 || pick((char)0xe9) != 2 || pick((char)255) != 3 || pick(127) != 4) return 7;
    char c = '\351';
    int i = '\351', a[2] = {'\351', '\x80'};
    long l = '\xe9';
    unsigned u = '\351';
    static int kept = '\377';
    if (c != '\351' || c != V(233) || "\351"[0] != '\351') return 8;
    if (i != V(233) || l != V(233) || u != (unsigned)V(233) || kept != V(255)) return 9;
    if (a[0] != V(233) || a[1] != V(128) || same('\351') != V(233)) return 10;
    if ('\351' + i != 2 * V(233) || -'\351' != -V(233) || '\351' * 2 != 2 * V(233)) return 11;
    if (~'\377' != ~V(255) || '\200' / 2 != V(128) / 2 || !'\377') return 12;
    if (('\351' < 0 ? 1 : 0) != (V(233) < 0) || (c = '\377') != V(255)) return 13;
    if ((unsigned char)'\351' != 233 || "\e"[0] != 27 || same('\e') != 27) return 14;
    return 0;
}
