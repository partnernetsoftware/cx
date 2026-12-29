/* Check both overlap directions, exact adjacency and the first overlapping byte. */
#include <stdio.h>
#include <string.h>

static unsigned char data[16384], before[16384];

int main(void) {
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
