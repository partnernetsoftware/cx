/* C99 6.4.2.1 and annex D: UTF-8 characters and universal character names in identifiers of every kind.
   Both spellings of a character name the same identifier. */
#include <stdio.h>
#include <string.h>

#define größe 6
#define ADD_é(α, β) ((α) + (β))
#define TEXT(x) #x
#define GLUE(a, b) a##b
#define abs_é 1

int hé = 1;
static long long \u03c0_scaled = 314159;
static char 名前[] = "name";
struct Größe { int breite; int h\u00f6he; } maß = { 3, 4 };
union 𝒰 { int i; unsigned char b[4]; };
enum Couleur { ROUGE_É = 10, BLEU_É };
typedef struct Größe Tàille;
int e = 20, é = 30, ée = 40, eé = 50, e\u0301 = 60;

static int fonction_é(int \u00e0, int b) { return à * 10 + b; }
static int été(void) { return (int)strlen(__func__); }
static int éabs(int n) { return n < 0 ? 100 : 200; }
static int \U0001d4b3x(void) { return 7; }
int (*zeiger_ü)(int, int) = fonction_é;

int main(void) {
    int été_local = 5, r = 0;
    static int compt\u00e9 = 8;
    Tàille t = { 1, 2 };
    union 𝒰 u = { 0x01020304 };
    printf("%d %d %d\n", h\u00e9, größe, ADD_é(2, 3));
    printf("%lld %s %d\n", π_scaled, 名前, (int)sizeof 名前);
    printf("%d %d %d %d\n", maß.breite, maß.höhe, t.höhe, u.b[0]);
    printf("%d %d %d %d %d %d\n", e, é, ée, eé, \u00e9, abs_é);
    printf("%d %d %d %d %d\n", fonction_é(1, 2), été(), éabs(-5), 𝒳x(), zeiger_ü(3, 4));
    printf("%d %d %d\n", ROUGE_É, BLEU_É, compté);
    printf("%s %s %d\n", TEXT(é), "\u00e9", GLUE(h, é));
    for (int é = 0; é < 3; é++) r += é;
    goto fin_é;
    r = 0;
fin_é:
    printf("%d %d %d\n", r, é, été_local);
    return 0;
}
