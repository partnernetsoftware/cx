// covers: C99-6.2.2 C99-6.9.2
/* GNU C: the alignment of an object can stand in a later declaration than the first use of the object. All uses mean one
 * object, in the function before that declaration, behind it, and through an asm label. */
#include <stdio.h>
#if defined(__clang__) && defined(__APPLE__)
#define LABEL(name) __asm__("_" name) /* the name of a C object in a Mach-O file */
#else
#define LABEL(name) __asm__(name)
#endif

struct pair { char a; long b; };
struct wide;

extern int number, late, typed, target, twice;
extern int row[3];
extern struct pair both;
extern int *pointer;
extern struct wide open;
extern int renamed LABEL("target");
static int own;
static char odd = 3;

static struct wide *place(void) { return &open; }
static int before(void) {
    return number + late * 2 + typed * 3 + twice * 5 + row[0] + row[2] * 7 + both.a + (int)both.b * 11 + (pointer == &number) * 13 +
           renamed * 17 + own * 19;
}
static void change(void) {
    number++;
    row[1] = 40;
    both.b++;
    own++;
    renamed++;
}

__attribute__((aligned(64))) int number = 1;
int late = 2;
extern int late __attribute__((aligned(64)));
int typed = 3;
extern __attribute__((aligned(32))) int typed;
int twice __attribute__((aligned(64))) = 4;
int row[3] __attribute__((aligned(64))) = {5, 6, 7};
__attribute__((aligned(64))) struct pair both = {8, 9};
__attribute__((aligned(64))) int *pointer = &number;
struct wide { double d; __attribute__((aligned(32))) int n; };
struct wide open = {1.5, 10};
int __attribute__((aligned(64))) target = 11;
static int own __attribute__((aligned(64))) = 12;

/* Each of these takes 8 bytes more than a multiple of 64 with the room to align it, so at most one of them stands at such a
 * multiple by chance. An address that is not rounded shows in the others: the room holds zeros. */
extern int first, second, third;
extern char byte;
extern long word;
extern int first_again LABEL("first"), second_again LABEL("second"), third_again LABEL("third");
extern char byte_again LABEL("byte");
extern long word_again LABEL("word");
static int labels(void) {
    return first_again + second_again * 10 + third_again * 100 + byte_again * 1000 + (int)word_again * 10000;
}
int first __attribute__((aligned(64))) = 1;
int second __attribute__((aligned(64))) = 2;
char byte __attribute__((aligned(64))) = 4;
int third __attribute__((aligned(64))) = 3;
long word __attribute__((aligned(64))) = 5;
static int low_bits(void) {
    return (int)(((unsigned long)&first | (unsigned long)&second | (unsigned long)&third | (unsigned long)&byte |
                  (unsigned long)&word) % 64);
}

static int after(void) {
    return number + late * 2 + typed * 3 + twice * 5 + row[0] + row[2] * 7 + both.a + (int)both.b * 11 + (pointer == &number) * 13 +
           target * 17 + own * 19;
}

int main(void) {
    printf("%d %d %d\n", before(), after(), odd);
    change();
    printf("%d %d %d %d\n", before(), after(), row[1], renamed == target);
    printf("%g %d %d\n", place()->d, place()->n, place() == &open);
    printf("%d %d\n", labels(), low_bits());
    return 0;
}
