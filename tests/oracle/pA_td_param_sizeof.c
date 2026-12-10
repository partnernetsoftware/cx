#include <stdio.h>
typedef unsigned int u32;
typedef long i64;
typedef unsigned char u8;
typedef u32 W;
static u32 g = 7;
static W add(W a, i64 b) { u8 c = (u8)(a + b); return c + g; }
int main(void){ W r = add(300u, 5); printf("%u %zu %zu %zu\n", r, sizeof(W), sizeof(u8), sizeof(i64)); return 0; }
