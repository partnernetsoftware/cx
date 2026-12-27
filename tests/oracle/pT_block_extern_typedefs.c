/* A block may declare an extern object with a typedef of an array, a record or a pointer to one, and with const first.
 * The declaration was skipped, so the use saw no type or an earlier one. */
int printf(const char *, ...);
struct s { int a; long long b; }; typedef struct s S; typedef S *SP;
typedef int R[3]; typedef R *RP; typedef int C[2][3]; typedef double Dv[2];
typedef union { int a; char b[12]; } U;
void setup(void); int fn(int);
int main(void) {
    extern R grid[4]; extern R unsized[]; extern R line; extern C cube[]; extern C plane; extern Dv dv;
    extern S one, many[]; extern S *at; extern SP sp, spv[2]; extern const struct s *csp[]; extern S const *q;
    extern U u, *up; extern RP rp;
    RP by_row(int);
    int i = 1;
    setup();
    printf("%d %d %d %d\n", grid[1][2], unsized[i][1], line[2], (int)sizeof grid);
    printf("%d %d %d %d\n", (int)sizeof *unsized, (int)sizeof *(i ? unsized : 0), (int)sizeof line,
           (int)((char *)(unsized + 1) - (char *)unsized));
    printf("%d %d %d %.1f %d\n", cube[1][1][2], plane[1][0], (int)sizeof *cube, dv[1], (int)sizeof dv);
    printf("%d %d %d %d\n", one.a, many[1].a, (int)sizeof *many, (int)sizeof one);
    printf("%d %d %d %d\n", at->a, sp->a, spv[1]->a, csp[i]->a);
    printf("%d %d %d %d\n", (int)((char *)(at + 1) - (char *)at), (int)sizeof *csp[0], q[1].a, u.b[0]);
    printf("%d %d %d %d\n", up->a, (*rp)[1], (int)((char *)(rp + 1) - (char *)rp), fn(3));
    printf("%d %d\n", (int)sizeof *by_row(0), (*by_row(2))[1]);

    return 0;
}
R grid[4] = { { 1, 2, 3 }, { 4, 5, 6 } }; R unsized[2] = { { 7, 8, 9 }, { 10, 11, 12 } }; R line = { 13, 14, 15 };
C cube[2] = { { { 0 } }, { { 1, 2, 3 }, { 4, 5, 6 } } }; C plane = { { 1 }, { 2 } }; Dv dv = { 1.5, 2.5 };
S one = { 21, 1 }, many[2] = { { 22, 1 }, { 23, 2 } }; S *at; SP sp, spv[2];
const struct s *csp[2]; S const *q; U u, *up; RP rp; int fn(int n) { return n + 1; }
void setup(void) {
    at = &many[1]; sp = &one; spv[1] = &one; csp[1] = &many[0];
    q = many; u.a = 65; up = &u; rp = &grid[1];
}
RP by_row(int n) { return grid + n - 1; }
