/* C99 5.1.1.2 phase 2: a backslash-newline inside literals, identifiers, numbers, operators,
   comments and directives; __LINE__ still counts source lines. */
#include <std\
io.h>
#inc\
lude <string.h>

#define JOIN\
ED 40 +\
 2
#define ADD(a, b) ((a) +\
 (b))
#define TEXT(x) #x
#define SPREAD(a, \
               b) \
    ((a) * \
     (b\
))
#define NAMED\
 30 /\
* comment */ + 3
#define CALL\
ED(a) (a -\
 1)
#if\
def NAMED
#  defi\
ne CHOSEN 1
#else
#define CHOSEN 2
#endif
#if 1 &\
& CHOSEN =\
= 1
#define PICKED 5
#else
#define PICKED 6
#endif
#de\
fine GLUED one\
two

static const char file_text[] = "ab\
cd";
static const int file_wide[] = { (int)sizeof("x\
y"), L\
'\
z' };
static const char *const table[2] = { "one\
 two", "three\\\
n" };
struct S { char c[8]; int v\
alue; };
static struct S rec = { "m\
em", 1\
2 };

/* a block comment ends *\
/
static int after_comment = 5; // a line comment \
   static int not_code = ;
/\
* opened over two lines */
static int onetwo = 77;

int main(void) {
    static char local_static[] = "s\
t";
    char local[] = "l\
\
o";
    int x = 1, y = 2, z;
    x +\
= 3;
    y <\
<= 2;
    z = x+\
+;
    z = z >\
= 4 && y =\
= 8;
    pri\
ntf("%s %d %s [%s] %d %d\n", file_text, (int)sizeof file_text, table[0], table[1], file_wide[0], file_wide[1]);
    printf("%s %d %d\n", rec.c, rec.val\
ue, after_comment);
    printf("%s %s %d %d %d %d\n", local_static, local, x, y, z, JOINED);
    printf("%d %d %d\n", ADD(3, 4), 0x1\
F, GLUED);
    printf("%d %d %d %d\n", NAMED, CALLED(x), CHOSEN, PICKED);
    printf("%s %s %s\n", TEXT(+\
 -), TEXT(+\
-), TEXT(p \
  \
  q\
r));
    printf("%.3f %.1f\n", 3.\
125, 1e\
+2);
    printf("%d %d %d\n", 'a\
', '\
\\
n', '\x4\
1');
    printf("%d\n", SPREAD(6, 7));
    printf("%s|%s\n", "tab\
\\
tend", TEXT(a \
b));
    printf("%lld %s\n", 12345678\
90123LL, strchr("a/\
/b", '/'));
    printf("%d\n", __LINE__);
    if (x == 5) printf("%d\n",
        __LINE__); // tail \
  still a comment
    printf("%d\n", __LINE__);
    return 0;
}
