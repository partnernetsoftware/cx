/* An enumerator and a variable of one name: the innermost declaration names it, also in the length of an array. */
#include <stdio.h>

enum { N = 5, M = 4 };
int fixed[N];

static int parameter(int N) { int a[N]; return (int)sizeof a / (int)sizeof *a; }
static int local(void) { int N = 3; int a[N]; return (int)sizeof a / (int)sizeof *a; }
static int larger(int M) { char a[M]; for (int i = 0; i < M; i++) a[i] = (char)i; return a[M - 1] + (int)sizeof a; }
static int inner_block(void) { int n = 0; { int N = 7; int a[N]; n = (int)sizeof a / (int)sizeof *a; } int b[N]; return n * 10 + (int)sizeof b / (int)sizeof *b; }
static int enum_hides_enum(void) { enum { N = 9 }; int a[N]; return (int)sizeof a / (int)sizeof *a; }
static int enum_hides_parameter(int N) { int k = N; { enum { N = 6 }; int a[N]; k = k * 10 + (int)sizeof a / (int)sizeof *a; } return k; }
static int enum_ends(void) { { enum { N = 8 }; if (N != 8) return -1; } int a[N]; return (int)sizeof a / (int)sizeof *a; }

int main(void) {
    printf("%d %d %d %d\n", parameter(2), local(), larger(64), inner_block());
    printf("%d %d %d %d\n", enum_hides_enum(), enum_hides_parameter(2), enum_ends(), (int)sizeof fixed / (int)sizeof *fixed);
    return 0;
}
