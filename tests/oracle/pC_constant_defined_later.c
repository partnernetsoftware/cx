// covers: C99-6.2.1, C99-6.10.3
/* A #define or an enumeration constant further down the file has no effect on the text before it. */
#include <stdio.h>

int N = 3;
static char text[] = "object";
typedef short Kind;

static int extent(void) { int a[N]; return (int)(sizeof a / sizeof *a); }
static int product(void) { return N * 10 + 1; }
static int parameter(int M) { int a[M + 1]; return (int)(sizeof a / sizeof *a) + M; }
static int local(void) { int LIMIT = 2, a[LIMIT]; return (int)(sizeof a / sizeof *a) + LIMIT; }
static int address(void) { int *p = &N; *p += 1; return N; }
static int type(void) { return (int)sizeof(Kind) + (Kind)70000; }
static int tag(void) { enum { LATE = 4 }; int a[LATE]; return (int)(sizeof a / sizeof *a) + LATE; }
static int scope(void) {
    enum { DEEP = 1 };
    { enum { DEEP = 2 }; if (DEEP != 2) return 0; }
    return DEEP;
}
static int library(void) { return SEEK_END * 10 + SEEK_CUR; }
static void words(void) { printf("%s %d\n", text, (int)sizeof text); }

#define N 7
#define M 50
#define LIMIT 60
#define DEEP 70
#define Kind long long
#define text "macro"
#undef SEEK_END
#define SEEK_END 9
enum { FIRST = N, LATE = FIRST + 1 };

static int after(void) { int a[N]; return (int)(sizeof a / sizeof *a) + LATE + M + LIMIT + DEEP; }

int main(void) {
    printf("%d %d %d %d\n", extent(), product(), parameter(4), local());
    printf("%d %d %d %d %d\n", address(), type(), tag(), scope(), library());
    words();
    printf("%d %s %d %d\n", after(), text, SEEK_END, (int)sizeof(Kind));
    return 0;
}
