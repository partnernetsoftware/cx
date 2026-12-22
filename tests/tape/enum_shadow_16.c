#include <stdio.h>
enum { N = 5, M = 7 };
static int gg[N];
static int a1(int N){ int a[N]; return (int)sizeof a; }
static int a2(int N){ return N + 1; }
static int a3(void){ int N = 3; int a[N]; return (int)sizeof a; }
static int a4(int N){ switch (2) { case 2: return N; } return 0; }
static int a5(int N){ int a[N + 1]; return (int)sizeof a; }
static int a6(int N){ int a[2][N]; return (int)sizeof a; }
static int a7(void){ static int N = 4; int a[N]; return (int)sizeof a; }
static int a8(void){ { int N = 2; int a[N]; if (sizeof a != 8) return -1; } int b[N]; return (int)sizeof b; }
static int a9(int N){ return (int)sizeof(int[N]); }
static int b1(int N, int a[N]){ return a[N-1]; }
static int b2(void){ enum { N = 9 }; int a[N]; return (int)sizeof a; }
static int b3(int N){ int a[M]; return (int)sizeof a + N; }
static int b4(int N){ int s = 0; for (int M = 0; M < N; M++) { int a[M + 1]; s += (int)sizeof a; } return s; }
static int b5(long N){ int a[N * 2]; return (int)sizeof a; }
static int b6(int N){ typedef int T[N]; return (int)sizeof(T); }
int main(void){ int z[3] = {4,5,6};
 printf("%d %d %d %d %d %d %d %d %d ", a1(2),a2(2),a3(),a4(2),a5(2),a6(2),a7(),a8(),a9(2)); printf("%d %d %d %d %d %d %d\n", b1(3,z),b2(),b3(1),b4(3),b5(2),b6(2),(int)sizeof gg); return 0; }
