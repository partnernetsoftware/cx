#include <stdio.h>

int main(void) {
    char s1[32], s2[32], s3[32], s4[32], s5[32], s6[32], ex[4];
    int n = 0;
    int r = sscanf("suite\trepo\toid\tpath\tsha\t-\t12\n",
                   "%31s\t%31s\t%31s\t%31s\t%31s\t%31s\t%d %3s",
                   s1, s2, s3, s4, s5, s6, &n, ex);
    printf("lock:%d:%d:%s:%s\n", r, n, s1, s6);

    int a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, g = 0, h = 0, k = 0, pos = 0;
    unsigned int u = 0, x = 0;
    long lv = 0;
    char ch = '?';
    int r12 = sscanf("1 2 3 4 5 6 7 8 9 10 2f 1234567890 Z",
                     "%d %d %d %d %d %d %d %d %d %u %x %ld %c%n",
                     &a, &b, &c, &d, &e, &f, &g, &h, &k, &u, &x, &lv, &ch, &pos);
    printf("many:%d:%d:%d:%d:%u:%x:%ld:%c:%d\n", r12, g, h, k, u, x, lv, ch, pos);

    const char input[] = "0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17";
    int out[17] = {0};
    int used = -1;
    int r17 = sscanf(input, "%*d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d%n",
                     &out[0], &out[1], &out[2], &out[3], &out[4], &out[5], &out[6],
                     &out[7], &out[8], &out[9], &out[10], &out[11], &out[12], &out[13],
                     &out[14], &out[15], &out[16], &used);
    if (r17 != 17 || used != (int)sizeof(input) - 1) return 1;
    for (int i = 0; i < 17; i++) if (out[i] != i + 1) return 1;
    printf("many17:%d:%d:%d\n", r17, out[16], used);
    return 0;
}
