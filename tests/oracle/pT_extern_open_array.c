/* `extern T a[];` is an array: a use of it is the address of its first element. In a block, and completed by a later
 * declaration, it was one object of type T. */
int printf(const char *, ...);

extern int *links[];
extern int *links[4];
extern double scale[];
extern double scale[3];

static int whole(void) {
    return (int)sizeof links * 100 + (int)sizeof scale;
}

int main(void) {
    extern short small[];
    extern double real[];
    extern int *links[];
    extern unsigned char bytes[];
    int one = 1;
    short *walk = small;
    double *next = real + 1;
    int **third = links + 2;
    links[0] = links[1] = links[3] = 0;
    links[2] = &one;
    printf("%d %d %d\n", *small, small[one], walk[2]);
    printf("%.1f %.1f %.1f\n", *real, *next, real[2]);
    printf("%d %d\n", **third, *links[2]);
    printf("%d %d %d\n", (int)((char *)(small + 1) - (char *)small), (int)((char *)(one ? real + 1 : 0) - (char *)real),
           (int)sizeof *small + (int)sizeof real[0]);
    printf("%d %d %d\n", *bytes, *(bytes + 1), bytes[2]);
    printf("%d %.1f\n", whole(), scale[2] + *scale);
    return 0;
}

short small[3] = { 1, -3, 5 };
double real[3] = { 1.5, -2.5, 3.5 };
int *links[4];
unsigned char bytes[3] = { 200, 100, 50 };
double scale[3] = { 0.5, 1, 2 };
