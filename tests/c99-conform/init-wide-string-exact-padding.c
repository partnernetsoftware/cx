// covers: C99-6.7.8 6.4.5
#include <stddef.h>
#include <stdio.h>

static wchar_t exact[2] = L"ab";
static wchar_t padded[5] = L"xy";

int main(void) {
    wchar_t inferred[] = L"m" L"n";
    printf("%d %d %d %d %d %d\n", exact[1] == L'b', padded[1] == L'y',
           padded[2] == 0, padded[4] == 0, (int)(sizeof inferred / sizeof *inferred),
           inferred[1] == L'n' && inferred[2] == 0);
    return 0;
}
