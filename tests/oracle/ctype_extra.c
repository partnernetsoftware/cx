#include <ctype.h>
#include <stdio.h>

int main(void) {
    int (*fns[7])(int) = { isblank, iscntrl, isgraph, islower, isprint, ispunct, isupper };
    unsigned long h_dir = 2166136261UL;
    unsigned long h_fp = 2166136261UL;
    int counts[7] = { 0, 0, 0, 0, 0, 0, 0 };
    for (int c = -1; c <= 255; c++) {
        int d[7];
        d[0] = isblank(c) != 0;
        d[1] = iscntrl(c) != 0;
        d[2] = isgraph(c) != 0;
        d[3] = islower(c) != 0;
        d[4] = isprint(c) != 0;
        d[5] = ispunct(c) != 0;
        d[6] = isupper(c) != 0;
        for (int k = 0; k < 7; k++) {
            int p = fns[k](c) != 0;
            if (d[k] != p) {
                printf("MISMATCH k=%d c=%d d=%d p=%d\n", k, c, d[k], p);
                return 1;
            }
            counts[k] += d[k];
            h_dir = (h_dir ^ (unsigned long)(d[k] + k * 2)) * 16777619UL;
            h_fp = (h_fp ^ (unsigned long)(p + k * 2)) * 16777619UL;
        }
    }
    printf("counts=%d,%d,%d,%d,%d,%d,%d dir=%lu fp=%lu\n",
           counts[0], counts[1], counts[2], counts[3], counts[4], counts[5], counts[6],
           h_dir & 0xffffffffUL, h_fp & 0xffffffffUL);
    return 0;
}
