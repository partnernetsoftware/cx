// covers: C99-6.10.3.1 C99-6.10.3.2 C99-6.10.3.3 C99-6.10.3.4
#include <stdio.h>

#define Raw(...) #__VA_ARGS__
#define Text(...) Raw(__VA_ARGS__)
#define ID(x) x
#define WRAP(x) (x)
#define ONE 17
#define LEFT(x) RIGHT(x)
#define RIGHT(x) LEFT(x)
#define NEG() -
#define GLUE_(a,b) a##b
#define GLUE(a,b) GLUE_(a,b)

int main(void) {
    puts(Text(LEFT(ONE),RIGHT(ONE)));
    puts(Text(WRAP(WRAP(ONE))));
    puts(Text(ID(f)oo,GLUE(he,llo)));
    puts(Raw( a/* comment */+ b,  "x\t" , 'z' ));
    puts(Text(ONE,ONE));
    puts(Text(ONE, ONE));
    puts(Raw(alpha,,  beta));
    printf("%d\n", 1-NEG()3);
    return 0;
}
