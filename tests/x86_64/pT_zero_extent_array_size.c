/* `T a[0];` (a GNU extension) is complete: its size is 0. An array with no extent has no size. */
int printf(const char *, ...);

int none[0];
static short few[0];
char *names[0];
extern double outside[0];

static int in_block(void) {
    extern double outside[];
    extern int none[];
    {
        extern double outside[];
        return (int)sizeof outside * 100 + (int)sizeof none * 10 + (int)sizeof *outside;
    }
}

int main(void) {
    printf("%d %d %d %d\n", (int)sizeof none, (int)sizeof(few), (int)sizeof names, (int)sizeof(outside));
    printf("%d %d\n", (int)sizeof none[0], (int)sizeof *few);
    printf("%d\n", in_block());
    return 0;
}
