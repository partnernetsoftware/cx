#include <stdio.h>

typedef struct { long id; int state; char name[8]; long amount; } Order;

int main(void) {
    Order source = {11, 23, "spot", 4500};
    const Order *o = &source;
    Order ours[3];
    int ours_count = 1;
    ours[0].id = 61;
    ours[2].id = 67;
    ours[ours_count++] = *o;
    if (ours_count != 2 || ours[0].id != 61 || ours[2].id != 67) return 1;
    if (ours[1].id != 11 || ours[1].state != 23 || ours[1].amount != 4500) return 2;
    if (ours[1].name[0] != 's' || ours[1].name[3] != 't' || ours[1].name[4] != 0) return 3;
    ours[1].amount = 9;
    if (source.amount != 4500) return 4;
    printf("ORDER_COPY MATCH\n");
    return 0;
}
