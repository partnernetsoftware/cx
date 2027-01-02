/* Check both overlap directions, exact adjacency and the first overlapping byte. */
#include <stdio.h>
#include <string.h>

static unsigned char data[16384], before[16384];

/* Each arm presents a literal length to the compiler, including the first long copy. */
static int sources, targets;
static void *copy(unsigned char *d, unsigned char *s, int n) {
#define COPY(N) case N: return memcpy((targets++, d), (sources++, s), N)
    switch (n) {
        COPY(0);  COPY(1);  COPY(2);  COPY(3);  COPY(4);  COPY(5);  COPY(6);  COPY(7);
        COPY(8);  COPY(9);  COPY(10); COPY(11); COPY(12); COPY(13); COPY(14); COPY(15);
        COPY(16); COPY(17); COPY(18); COPY(19); COPY(20); COPY(21); COPY(22); COPY(23);
        COPY(24); COPY(25); COPY(26); COPY(27); COPY(28); COPY(29); COPY(30); COPY(31);
        COPY(32); COPY(33); COPY(34); COPY(35); COPY(36); COPY(37); COPY(38); COPY(39);
        COPY(40); COPY(41); COPY(42); COPY(43); COPY(44); COPY(45); COPY(46); COPY(47);
        COPY(48); COPY(49); COPY(50); COPY(51); COPY(52); COPY(53); COPY(54); COPY(55);
        COPY(56); COPY(57); COPY(58); COPY(59); COPY(60); COPY(61); COPY(62); COPY(63);
        COPY(64); COPY(65);
    }
#undef COPY
    return NULL;
}

static int short_copies(void) {
    unsigned char src[112], dst[112];
    for (int i = 0; i < 112; i++) src[i] = (unsigned char)(i + 1);
    for (int n = 0; n <= 65; n++) {
        for (int a = 16; a < 32; a++) for (int b = 16; b < 32; b++) {
            memset(dst, 255, sizeof dst);
            sources = targets = 0;
            if (copy(dst+b, src+a, n) != dst+b || targets != 1 || sources != 1) return 3;
            for (int i = 0; i < 112; i++) {
                int want = i >= b && i < b+n ? a+i-b+1 : 255;
                if (dst[i] != want || src[i] != i+1) return 4;
            }
        }
        for (int gap = -n; gap <= n; gap++) {
            int to = 80 + gap;
            for (int i = 0; i < 224; i++) data[i] = (unsigned char)i;
            if (memmove(data+to, data+80, n) != data+to) return 5;
            for (int i = 0; i < 224; i++) {
                int want = i >= to && i < to+n ? i-gap : i;
                if (data[i] != want) return 6;
            }
        }
    }
    return 0;
}

int main(void) {
    int rc = short_copies();
    if (rc) return rc;
    static const int gap[] = {1, 7, 255, 256, 257, 4096};
    for (int i = 0; i < (int)sizeof data; i++) before[i] = (unsigned char)(i * 37 + i / 251);
    for (int k = 0; k < 6; k++) {
        int n = gap[k];
        unsigned sum = 0;
        for (int dir = -1; dir <= 1; dir += 2) {
            int from = 4101, to = from + dir * n;
            for (int j = 0; j < 4; j++) {
                int len = j == 3 ? 8003 : n + j - 1;
                memcpy(data, before, sizeof data);
                if (memmove(data + to, data + from, len) != data + to) return 1;
                for (int i = 0; i < (int)sizeof data; i++) {
                    int at = i >= to && i < to + len ? from + i - to : i;
                    if (data[i] != before[at]) return 2;
                    sum = sum * 31u + data[i];
                }
            }
        }
        printf("%d %u\n", n, sum);
    }
    return 0;
}
