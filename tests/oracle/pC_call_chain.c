#include <stdio.h>

struct Bucket { int *row; };
static struct Bucket *select_bucket(struct Bucket *b, int *calls) {
    *calls += 1;
    return b;
}

int main(void) {
    int row[3] = {12, 23, 34};
    struct Bucket b;
    b.row = row;
    int i = 0;
    int calls = 0;
    select_bucket(&b, &calls)->row[i++] = 65;
    int second = select_bucket(&b, &calls)->row[i++];
    if (row[0] != 65 || row[1] != 23 || second != 23 || i != 2 || calls != 2) return 1;
    printf("CALL_CHAIN MATCH\n");
    return 0;
}
