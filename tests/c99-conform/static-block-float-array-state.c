// covers: C99-6.7.8
#include <stdio.h>

static int tick(unsigned i, float amount) {
    static float cells[3] = { 0x1.8p+1F, -0x1p+1f };
    cells[i] += amount;
    return (int)(cells[i] * 4.0f);
}

int main(void) {
    int a = tick(0, 0.25f);
    int b = tick(1, 0.5f);
    int c = tick(2, -0.25f);
    int d = tick(0, 0.5f);
    printf("%d %d %d %d\n", a, b, c, d);
    return 0;
}
