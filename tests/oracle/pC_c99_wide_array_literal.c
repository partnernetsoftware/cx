#include <stddef.h>
#include <stdio.h>

typedef wchar_t row[3];
typedef wchar_t open_row[];

static row exact = {L"\101" L"\u03a9\x42",};
static open_row inferred = "x" /* mixed prefixes */ L"\U0001f642";

static int check(int seed) {
    wchar_t old[6];
    for (int i = 0; i < 6; i++) old[i] = seed + i;
    if (!old[5]) return 1;
    return 0;
}

static int local_storage(void) {
    static open_row saved = {L"\x41\0" L"Z"};
    static wchar_t padded[6] = L"hi";
    row exact_local = L"123";
    wchar_t local[6] = {L"q" L"\n"};
    wchar_t empty[] = L"";
    return sizeof saved / sizeof *saved != 4 || saved[1] != 0 || saved[2] != L'Z' || saved[3] != 0 ||
           padded[0] != L'h' || padded[5] != 0 || exact_local[2] != L'3' ||
           local[0] != L'q' || local[1] != L'\n' || local[2] != 0 || local[5] != 0 ||
           sizeof empty != sizeof(wchar_t) || empty[0] != 0;
}

int main(void) {
    if (check(23) || local_storage() || exact[0] != L'A' || exact[1] != L'\u03a9' || exact[2] != L'B' ||
        sizeof inferred / sizeof *inferred != 3 || inferred[0] != L'x' || inferred[1] != 0x1f642 || inferred[2] != 0)
        return 1;
    puts("wide array initializer ok");
    return 0;
}
