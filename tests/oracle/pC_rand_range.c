// covers: C99-7.20
/* rand reaches the whole range 0 to RAND_MAX, every bit changes, and a seed fixes the sequence. The numbers
 * themselves are the library's choice, so only properties are printed. */
#include <stdio.h>
#include <stdlib.h>

enum { N = 20000, BINS = 16 };

int main(void) {
    int bin[BINS] = {0}, first[8], same = 1, outside = 0, ones = 0, zeros = 0, repeats = 0, last = -1;
    int unseeded = rand();
    srand(1);
    printf("unseeded is seed 1: %d\n", rand() == unseeded);
    srand(2024);
    for (int i = 0; i < 8; i++) first[i] = rand();
    srand(2024);
    for (int i = 0; i < N; i++) {
        int r = rand();
        if (i < 8 && r != first[i]) same = 0;
        if (r < 0 || r > RAND_MAX) { outside++; continue; }
        ones |= r;
        zeros |= RAND_MAX - r;
        repeats += (r & 1) == last;
        last = r & 1;
        bin[r / (RAND_MAX / BINS + 1)]++;
    }
    int even = 1;
    for (int i = 0; i < BINS; i++) if (bin[i] < N / BINS / 2 || bin[i] > N / BINS * 2) even = 0;
    printf("same=%d outside=%d every bit=%d %d even=%d\n", same, outside, ones == RAND_MAX, zeros == RAND_MAX, even);
    printf("low bit moves freely=%d\n", repeats > N / 4 && repeats < N / 4 * 3);
    srand(2025);
    printf("another seed=%d\n", rand() != first[0]);
    return 0;
}
