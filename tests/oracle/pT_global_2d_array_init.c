#include <stdio.h>

static const unsigned char sy_cap_tab[4][3] = {
    { 1, 1, 0 },
    { 1, 0, 1 },
    { 0, 1 },
    { 1 },
};

static const unsigned char inf_tab[][3] = {
    { 10, 20, 30 },
    { 40, 50 },
};

const int i_tab[2][3] = {
    { 100, -200, 300 },
    { -400 },
};

long long l_tab[2][2] = {
    { 1000000000000LL, -2000000000000LL },
    { 3000000000000LL, 4000000000000LL },
};

static const unsigned char flat_tab[2][3] = { 1, 2, 3, 4, 5, 6 };

int main(void) {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            printf("%u ", (unsigned)sy_cap_tab[i][j]);
        }
        printf("\n");
    }
    printf("inf_sz=%zu\n", sizeof(inf_tab));
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            printf("%u ", (unsigned)inf_tab[i][j]);
        }
        printf("\n");
    }
    for (i = 0; i < 2; i++) {
        printf("%d %d %d\n", i_tab[i][0], i_tab[i][1], i_tab[i][2]);
    }
    printf("%lld %lld %lld %lld\n", l_tab[0][0], l_tab[0][1], l_tab[1][0], l_tab[1][1]);
    printf("%u %u %u %u %u %u\n",
           (unsigned)flat_tab[0][0], (unsigned)flat_tab[0][1], (unsigned)flat_tab[0][2],
           (unsigned)flat_tab[1][0], (unsigned)flat_tab[1][1], (unsigned)flat_tab[1][2]);
    return 0;
}
