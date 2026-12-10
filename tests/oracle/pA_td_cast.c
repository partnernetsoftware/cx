#include <stdio.h>
typedef unsigned int u32;
typedef long i64;
typedef unsigned char u8;
typedef u32 W;
static u32 g = 7;
static W add(W a, i64 b) { u8 c = (u8)(a + b); return (u32)c + g; }
int main(void){ i64 x = -1; W r = add(300u, 5); u32 m = (u32)x; printf("%u %u %zu %zu %ld\n", r, m, sizeof(W), sizeof(u8), (i64)m); return 0; }
