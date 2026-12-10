#define TEXT_IMPL(x) #x
#define TEXT(x) TEXT_IMPL(x)
#define HEADER TEXT(pD_pp_macro_include/value.h)
#define SYSTEM(name) <name.h>
#include SYSTEM(stdio)

#if 0
#include INVALID_HEADER
#endif
#define NUMBER 11
#include HEADER
#undef NUMBER
#define NUMBER 31
#define AGAIN "pD_pp_macro_include/value.h"
#include AGAIN

int main(void) {
    printf("%d %d\n", first, second);
    return 0;
}
