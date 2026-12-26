// covers: C99-6.2.1
// covers: C99-6.7.2.2
/* An enumerator of an inner scope hides an object of an outer one, an object hides an outer
   enumerator, and the enumerators of a parameter list end with that list. */
#include <stdio.h>
#ifdef __clang__
#pragma clang diagnostic ignored "-Wvisibility"
#endif

enum { N = 3, Q = 70 };
int file_object = 9;
int hits;

static int twice(int a) { return a * 2; }
static int with_callback(int (*cb)(enum Mode { Q = 5, R }), int x) { return cb ? x : Q; }
static int with_local_callback(void) {
    int (*cb)(enum Mode { Q = 6 }) = 0;
    int (*log)(enum Mode { Q = 7 }, ...) = 0;
    return cb || log ? 0 : Q;
}

enum Sign { NEG = -1 };
static int with_tag(int (*cb)(enum Sign { BIG = 2 })) { enum Sign e = NEG; return (e < 0) * 10 + (cb == 0); }

static void over_locals(void) {
    int A = 1, S = 2;
    {
        enum { A = 6, B = A + 1, S = 4 };
        int sum = A + B, arr[A];
        char text[S];
        printf("%d %d %d %d ", sum, -A, A == 6 ? A : 0, twice(A));
        printf("%d %d %d ", (int)sizeof arr, (int)sizeof text, S * S);
        {
            long A = sum;
            A++;
            printf("%d %d ", (int)A, (int)sizeof A);
        }
        switch (6) { case A: printf("%d ", A | 1); }
    }
    A += 2;
    printf("%d %d\n", A, S);
}

static int over_params(int size, int count) {
    int r = 0;
    for (int i = 0; i < count; i++) {
        enum { count = 3, size = 4 };
        int b[count][size];
        b[count - 1][size - 1] = i;
        r += b[2][3] + (int)sizeof b;
    }
    return r + size + count;
}

static void over_other_types(void) {
    double D = 2;
    int R[3] = {1, 2, 3}, *P = R + 1;
    {
        enum { D = 3, R = 1, P = 8 };
        printf("%d %d %d ", D / 2, R + 1, P >> 1);
    }
    printf("%.1f %d %d\n", D / 4, R[1], *P);
}

static void over_file_object(void) {
    int K = 5;
    {
        enum { file_object = 4, K = 7 };
        printf("%d %d ", file_object, K);
        for (int K = 0; K < 2; K++) hits += K + 1;
        printf("%d ", K);
        { int *K = &hits; *K += 10; }
        printf("%d ", K);
    }
    printf("%d %d %d\n", file_object, K, hits);
}

/* the objects N below hide the file-scope enumerator in every bound */
static int bound_1(int N) { int b[N]; return sizeof b; }
static int bound_2(int N, int a[N][N]) { return a[1][1] * 100 + (int)sizeof a[0]; }
static int bound_3(int N, int a[][N + 1]) { return a[1][1] * 100 + (int)sizeof a[0]; }
static int bound_4(void) { int N = 7; int b[N][N]; return sizeof b + sizeof(char[N]); }

int main(void) {
    int m[5][5] = {{0, 1}, {2, 8}};
    over_locals();
    printf("%d\n", over_params(100, 5));
    over_other_types();
    over_file_object();
    printf("%d %d %d %d %d\n", bound_1(5), bound_2(5, m), bound_3(4, m), bound_4(), N);
    printf("%d %d %d %d\n", with_callback(0, 1), with_local_callback(), with_tag(0), Q);
    return 0;
}
