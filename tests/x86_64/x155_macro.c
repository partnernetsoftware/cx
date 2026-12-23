#define N 4
#define K (1 << 3)
static int a[N];
int macro_value(void) { return N * 100 + K * 10 + (int)(sizeof a / sizeof a[0]); }
