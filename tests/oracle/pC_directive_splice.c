/* C99 5.1.1.2 phase 2 on every back end: a backslash-newline between the tokens of a directive, right behind
   a macro name, inside a parameter list and inside a string literal. */
#include <stdio.h>
#define BARE\
 42
#define \
 LATER 7
#define FLAG\

#define PARAMS(a,\
 b) (a * 10 + b)
#define CALL(x)\
 (x + 1)
#define GONE 1
#undef \
 GONE

#ifdef BARE
static int bare = 1;
#else
static int bare = 0;
#endif
#if BARE == 42 && LATER == 7
static int value = 1;
#else
static int value = 0;
#endif
#ifdef \
 FLAG
static int flag = 1;
#else
static int flag = 0;
#endif
#ifdef GONE
static int gone = 0;
#else
static int gone = 1;
#endif
static const char *text = "ab\
cd";

int main(void) {
    static char fixed[] = "s\
t";
    char local[8] = "l\
o";
    printf("%d%d%d%d %d %d\n", bare, value, flag, gone, PARAMS(1, 2), CALL(3));
    printf("%s %s %s %d %d\n", text, fixed, local, (int)sizeof fixed, (int)sizeof("x\
y"));
    printf("%d %d\n", BARE + LATER, __LINE__);
    return 0;
}
