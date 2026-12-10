#include <stdio.h>

typedef int Count;
typedef struct {
    double long_usdt;
    double short_usdt;
    double short_brake_net_ratio;
    long shortfall;
    int ptr_count;
    Count items[16];
    unsigned count;
    int *unsigned_gain;
    int *ptr_data;
} Positions;
int main(void) {
    Positions p;
    int value = -7;
    p.short_usdt = 7.5;
    p.short_brake_net_ratio = 0.25;
    p.unsigned_gain = &value;
    p.ptr_data = &value;
    printf("float %d %d %d %d\n", (int)sizeof p.short_usdt,
           (int)sizeof p.short_brake_net_ratio, p.short_usdt == 7.5, p.short_brake_net_ratio == 0.25);
    printf("layout %d %d %d %d\n", (int)sizeof p.shortfall, (int)sizeof p.ptr_count,
           (int)sizeof p.items, (int)sizeof p.count);
    printf("pointee %d %d %d\n", (int)sizeof *p.unsigned_gain, (int)sizeof *p.ptr_data,
           p.unsigned_gain[0] < 0);
    return 0;
}
