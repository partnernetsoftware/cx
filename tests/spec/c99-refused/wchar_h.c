/* covers: C99-7.24 (expected refusal) */
#include <wchar.h>
int main(void) { return (int)wcslen(L"a"); }
